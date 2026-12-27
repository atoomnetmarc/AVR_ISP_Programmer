/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * High voltage serial programming (HVSP): the transfer of a frame.
 *
 * Sources:
 * - 1187H: Atmel ATtiny15L datasheet, revision 1187H (09/07).
 * - 2586Q: Atmel ATtiny25/45/85 datasheet, revision 2586Q (08/2013).
 *
 */

#ifndef AvrIspProgrammer_Hvsp_h
#define AvrIspProgrammer_Hvsp_h

#include <stdint.h>

#include <AvrIspProgrammerImplementationSpecific.h>

/**
 * Sends the clock pulses for 1 bit.
 *
 * The ATtiny15 needs 16 pulses for each bit (1187H, page 56, "High-voltage Serial Programming Algorithm"). They have their own pin function, because the clock is on another pin than on other 8-pin devices (1187H, page 1, "Pin Configuration"; 2586Q, page 2, Figure 1-1 "Pinout ATtiny25/45/85").
 *
 * The minimum period of the clock is 220 ns (2586Q, page 155, Table 20-13 "Pin Name Mapping").
 */
static inline void AvrIspProgrammerHvspClock(uint8_t sixteenClocks) {
    if (!sixteenClocks) {
        AvrIspProgrammerHvspIoSci(1);
        AvrIspProgrammerDelayUs(1);
        AvrIspProgrammerHvspIoSci(0);
        AvrIspProgrammerDelayUs(1);
        return;
    }
    for (uint8_t i = 0; i < 16; i++) {
        AvrIspProgrammerHvspIoSci16(1);
        AvrIspProgrammerDelayUs(1);
        AvrIspProgrammerHvspIoSci16(0);
        AvrIspProgrammerDelayUs(1);
    }
}

/**
 * Sends an instruction byte on SII and a data byte on SDI, and receives a byte on SDO. A frame has 11 bits: a 0, the byte with the most significant bit first, and two times 0 (2586Q, page 157, Figure 20-5 "High-voltage Serial Programming Waveforms").
 *
 * The device sends its byte in the first 8 bits of the frame (2586Q, page 158, Table 20-16 "High-voltage Serial Programming Instruction Set").
 *
 * It is noinline because it is called many times.
 *
 * @param sixteenClocks 1: the device needs 16 clock pulses for each bit.
 * @param instruction The byte for SII.
 * @param data The byte for SDI.
 *
 * @returns The byte from SDO.
 */
static __attribute__((noinline, unused)) uint8_t AvrIspProgrammerHvspTransfer(uint8_t sixteenClocks, uint8_t instruction, uint8_t data) {
    uint16_t instructionFrame = (uint16_t)instruction << 2;
    uint16_t dataFrame = (uint16_t)data << 2;
    uint8_t answer = 0;

    for (uint8_t bit = 0; bit < 11; bit++) {
        AvrIspProgrammerHvspIoSii((instructionFrame & 0x400) != 0);
        AvrIspProgrammerHvspIoSdi((dataFrame & 0x400) != 0);
        instructionFrame <<= 1;
        dataFrame <<= 1;
        AvrIspProgrammerDelayUs(1);
        AvrIspProgrammerHvspClock(sixteenClocks);
        if (bit < 8) {
            answer = answer << 1 | (AvrIspProgrammerHvspIoSdo() != 0);
        }
    }
    return answer;
}

#endif
