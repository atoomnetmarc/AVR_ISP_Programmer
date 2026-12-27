/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * SPI transfer, instructions, programming mode and polling.
 *
 * Sources:
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 *
 */

#ifndef AvrIspProgrammer_Protocol_h
#define AvrIspProgrammer_Protocol_h

#include <stdint.h>

#include <AvrIspProgrammerImplementationSpecific.h>

/**
 * Delay for at least 2 cycles of the target CPU clock.
 *
 * SCK must be low and high for more than 2 CPU clock cycles below 12 MHz, and for 3 cycles from 12 MHz (2545T, page 298, 28.8 "Serial downloading"). 5 us is more than 2 cycles when the target clock is above 400 kHz.
 */
static inline void AvrIspProgrammerDelay2CyclesTargetCPU(void) {
    AvrIspProgrammerDelayUs(5);
}

/**
 * Transfers 1 byte over SPI, most significant bit first (2545T, page 302, Figure 28-9 "Serial programming waveforms").
 *
 * The target samples MOSI on the rising edge of SCK and changes MISO on the falling edge (2545T, page 299, 28.8.2 "Serial programming algorithm"). MISO is valid at most 15 ns after the falling edge (2545T, page 309, Table 29-6 "SPI timing parameters", SCK to out, slave).
 *
 * It is noinline because GCC with -Og otherwise copies it to every call, and the firmware becomes several times larger.
 *
 * @returns The answer of the SPI slave.
 */
static __attribute__((noinline, unused)) uint8_t AvrIspProgrammerSpiTransfer(uint8_t value) {
    for (int8_t bit = 7; bit >= 0; bit--) {
        // Send bit
        if (value & _BV(bit)) {
            AvrIspProgrammerIoMosiHigh();
        } else {
            AvrIspProgrammerIoMosiLow();
        }

        // Receive bit
        value &= ~_BV(bit);
        if (AvrIspProgrammerIoMiso()) {
            value |= _BV(bit);
        }

        // Clock out the bit.
        AvrIspProgrammerIoSckHigh();
        AvrIspProgrammerDelay2CyclesTargetCPU();
        AvrIspProgrammerIoSckLow();
        AvrIspProgrammerDelay2CyclesTargetCPU();
    }

    return value;
}

/**
 * Sends a 4 byte instruction and receives 1 byte (2545T, page 300, Table 28-17 "Serial programming instruction set").
 *
 * It is noinline for the same reason as AvrIspProgrammerSpiTransfer().
 *
 * @param byte1 The first instruction byte.
 * @param byte2 The second instruction byte.
 * @param byte3 The third instruction byte.
 * @param byte4 The fourth instruction byte.
 *
 * @returns Answer of the target at byte 4, if applicable.
 */
static __attribute__((noinline, unused)) uint8_t AvrIspProgrammerSerialProgrammingInstruction(uint8_t byte1, uint8_t byte2, uint8_t byte3, uint8_t byte4) {
    AvrIspProgrammerSpiTransfer(byte1);
    AvrIspProgrammerSpiTransfer(byte2);
    AvrIspProgrammerSpiTransfer(byte3);
    return AvrIspProgrammerSpiTransfer(byte4);
}

/**
 * Disable serial programming. RESET high starts normal operation (2545T, page 300, 28.8.2 "Serial programming algorithm", step 7).
 */
static inline void AvrIspProgrammerDisableSerialProgramming(void) {
    AvrIspProgrammerIoResetHigh();
}

/**
 * Pulses reset and sends the programming enable instruction (2545T, page 299, 28.8.2 "Serial programming algorithm", steps 1 - 3).
 *
 * @returns The echo of the target. It is 0x53 when the target is in serial programming mode.
 */
static inline uint8_t AvrIspProgrammerSendProgrammingEnable(void) {
    AvrIspProgrammerIoSckLow();

    // Pulse reset for at least 2 CPU clock cycles while SCK is low (2545T, page 299, 28.8.2, step 1), and for at least tRST = 2.5 us (2545T, page 307, Table 29-3).
    AvrIspProgrammerIoResetHigh();
    AvrIspProgrammerDelay2CyclesTargetCPU();
    AvrIspProgrammerIoResetLow();

    // Wait for at least 20ms before sending the Programming Enable serial instruction to pin MOSI (2545T, page 299, 28.8.2, step 2).
    AvrIspProgrammerDelayUs(20000);

    // Send programming enable (2545T, page 300, Table 28-17 "Serial programming instruction set"). The target echoes 0x53 during the third byte. All four bytes must be sent, also when the echo is wrong (2545T, page 299, 28.8.2, step 3).
    AvrIspProgrammerSpiTransfer(0xAC);
    AvrIspProgrammerSpiTransfer(0x53);
    uint8_t echo = AvrIspProgrammerSpiTransfer(0x00);
    AvrIspProgrammerSpiTransfer(0x00);

    return echo;
}

/**
 * Tries to enable serial programming (2545T, page 299, 28.8.2 "Serial programming algorithm", steps 1 - 3).
 *
 * @returns 1 when the target is in serial programming mode, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerEnableSerialProgramming(void) {

    AvrIspProgrammerIoInit();

    // Retry a few times to enter programming mode.
    for (int8_t retries = 16; retries > 0; retries--) {
        if (AvrIspProgrammerSendProgrammingEnable() == 0x53) {
            return 1;
        }
    }

    AvrIspProgrammerDisableSerialProgramming();
    return 0;
}

/**
 * Poll RDY/~BSY flag (2545T, page 300, Table 28-17 "Serial programming instruction set"). Bit 0 is 1 while a programming operation is pending (2545T, page 301, notes to Table 28-17).
 *
 * @returns 0 when the target is ready for a new programming command.
 */
static inline uint8_t AvrIspProgrammerPollRDY(void) {
    return AvrIspProgrammerSerialProgrammingInstruction(0xF0, 0x00, 0x00, 0x00) & 0b00000001;
}

/**
 * Waits until the RDY/~BSY flag is 0. There is no timeout.
 *
 * Polling replaces the fixed delays tWD_FLASH = 4.5 ms and tWD_ERASE = 9.0 ms (2545T, page 299, 28.8.2, step 4; page 300, Table 28-16).
 */
static inline void AvrIspProgrammingWaitReady(void) {
    while (AvrIspProgrammerPollRDY() != 0) {
        AvrIspProgrammerDelayUs(1000);
    }
}

#endif
