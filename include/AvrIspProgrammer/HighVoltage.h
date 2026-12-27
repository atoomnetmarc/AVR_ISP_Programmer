/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * High voltage programming, parallel (HVPP) and serial (HVSP): detect the target, erase it, and read and write its fuse bits and lock bits.
 *
 * Both protocols have the same commands. HVSP sends the control signals of HVPP in the instruction byte: BS2 in bit 1, ~OE in bit 2, ~WR in bit 3, BS1 in bit 4, XA0 in bit 5 and XA1 in bit 6. This follows from the bit patterns in the instruction set (2586Q, page 158, Table 20-16 "High-voltage Serial Programming Instruction Set").
 *
 * Sources:
 * - 0841G: Atmel AT90S8515 datasheet, revision 0841G (09/01).
 * - 1004D: Atmel AT90S2323/2343 datasheet, revision 1004D (09/01).
 * - 1142E: Atmel ATmega163 datasheet, revision 1142E (02/03).
 * - 2486AA: Atmel ATmega8 datasheet, revision 2486AA (02/2013).
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 * - 2549Q: Atmel ATmega640/1280/1281/2560/2561 datasheet, revision 2549Q (02/2014).
 * - 2586Q: Atmel ATtiny25/45/85 datasheet, revision 2586Q (08/2013).
 *
 */

#ifndef AvrIspProgrammer_HighVoltage_h
#define AvrIspProgrammer_HighVoltage_h

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "HighVoltageDevices.h"
#include "Hvpp.h"
#include "Hvsp.h"

static inline uint8_t AvrIspProgrammerHvIsSerial(AvrIspProgrammerHvInterface_t interface) {
    return interface == AVR_ISP_PROGRAMMER_HVSP || interface == AVR_ISP_PROGRAMMER_HVSP_16_CLOCKS;
}

/**
 * Leaves programming mode and switches the target off.
 */
static inline void AvrIspProgrammerHvExit(void) {
    AvrIspProgrammerHvIoHighVoltage(0);
    // All pins low, so that they do not power the target.
    AvrIspProgrammerHvIoInit();
    AvrIspProgrammerHvIoVcc(0);
}

/**
 * Switches the target on and enters programming mode. The target can not answer that it is in programming mode. Read the signature to find out.
 */
static inline void AvrIspProgrammerHvEnter(AvrIspProgrammerHvInterface_t interface, AvrIspProgrammerHvEntry_t entry) {
    AvrIspProgrammerHvExit();

    // Let the voltages of the target drop to 0 V. The time is an estimate, not a value from a datasheet.
    AvrIspProgrammerDelayUs(50000);

    AvrIspProgrammerHvIoVcc(1);

    if (entry == AVR_ISP_PROGRAMMER_HV_ENTER_FAST) {
        AvrIspProgrammerDelayUs(40);
    } else if (entry == AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS) {
        // At least 100 us, and at least 6 pulses for HVPP (2486AA, page 221, "Enter Programming Mode"). At least 4 pulses for HVSP (1004D, page 39, "High-voltage Serial Programming Algorithm").
        AvrIspProgrammerDelayUs(100);
        for (uint8_t i = 0; i < 6; i++) {
            if (AvrIspProgrammerHvIsSerial(interface)) {
                AvrIspProgrammerHvspIoSci(1);
                AvrIspProgrammerDelayUs(1);
                AvrIspProgrammerHvspIoSci(0);
            } else {
                AvrIspProgrammerHvppIoXtal1(1);
                AvrIspProgrammerDelayUs(1);
                AvrIspProgrammerHvppIoXtal1(0);
            }
            AvrIspProgrammerDelayUs(1);
        }
    }

    AvrIspProgrammerHvIoHighVoltage(1);

    // Keep the Prog_enable pins low for at least 10 us, and wait at least 300 us before the first command (2545T, page 291, 28.7.1, steps 4 and 5).
    AvrIspProgrammerDelayUs(10);
    if (AvrIspProgrammerHvIsSerial(interface)) {
        // SDO is a Prog_enable pin until now (2586Q, page 156, 20.7.1 "Enter High-voltage Serial Programming Mode", step 5).
        AvrIspProgrammerHvspIoSdoRelease();
    } else {
        AvrIspProgrammerHvppIoOe(1);
        AvrIspProgrammerHvppIoWr(1);
        AvrIspProgrammerHvppIoRdyRelease();
    }
    AvrIspProgrammerDelayUs(300);
}

/**
 * Loads a command, an address or a data byte.
 *
 * @param xa 0 loads an address, 1 loads data and 2 loads a command (2545T, page 291, Table 28-13 "XA1 and XA0 coding").
 * @param bs1 0 loads the low byte of an address or of flash data, 1 loads the high byte.
 */
static inline void AvrIspProgrammerHvLoad(AvrIspProgrammerHvInterface_t interface, uint8_t xa, uint8_t bs1, uint8_t value) {
    if (AvrIspProgrammerHvIsSerial(interface)) {
        AvrIspProgrammerHvspTransfer(interface == AVR_ISP_PROGRAMMER_HVSP_16_CLOCKS, xa << 5 | bs1 << 4 | 0x0C, value);
    } else {
        AvrIspProgrammerHvppLoad(interface == AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, xa, bs1, 0, value);
    }
}

static inline void AvrIspProgrammerHvLoadCommand(AvrIspProgrammerHvInterface_t interface, uint8_t command) {
    AvrIspProgrammerHvLoad(interface, 2, 0, command);
}

/**
 * Reads the byte that the loaded command selects.
 */
static inline uint8_t AvrIspProgrammerHvRead(AvrIspProgrammerHvInterface_t interface, uint8_t bs1, uint8_t bs2) {
    if (AvrIspProgrammerHvIsSerial(interface)) {
        uint8_t sixteenClocks = interface == AVR_ISP_PROGRAMMER_HVSP_16_CLOCKS;
        uint8_t instruction = 0x68 | bs1 << 4 | bs2 << 1;
        AvrIspProgrammerHvspTransfer(sixteenClocks, instruction, 0x00);
        return AvrIspProgrammerHvspTransfer(sixteenClocks, instruction | 0x04, 0x00);
    }
    return AvrIspProgrammerHvppRead(interface == AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, bs1, bs2);
}

/**
 * Waits until the target is ready: RDY/~BSY or SDO is high. The longest time is 30 ms, for a chip erase (1142E, page 153, Table 59 "Parallel Programming Characteristics").
 *
 * @returns 1 when the target is ready, 0 when it is still busy after 100 ms.
 */
static inline uint8_t AvrIspProgrammerHvWaitReady(AvrIspProgrammerHvInterface_t interface) {
    for (uint16_t i = 0; i < 1000; i++) {
        AvrIspProgrammerDelayUs(100);
        if (AvrIspProgrammerHvIsSerial(interface) ? AvrIspProgrammerHvspIoSdo() : AvrIspProgrammerHvppIoRdy()) {
            return 1;
        }
    }
    return 0;
}

/**
 * Executes the loaded command.
 *
 * @param time100us The programming time in units of 100 us, for a device without a busy signal. 0: the device has a busy signal.
 *
 * @returns 1 when the target is ready, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerHvWrite(AvrIspProgrammerHvInterface_t interface, uint8_t bs1, uint8_t bs2, uint16_t time100us) {
    if (AvrIspProgrammerHvIsSerial(interface)) {
        uint8_t sixteenClocks = interface == AVR_ISP_PROGRAMMER_HVSP_16_CLOCKS;
        uint8_t instruction = 0x64 | bs1 << 4 | bs2 << 1;
        // ~WR low, and then ~WR high. A device without a busy signal gets the programming time after both, because the datasheet is not clear: for a chip erase the time starts after ~WR high, but for fuse bits after ~WR low (1004D, page 40, Table 16 "High-voltage Serial Programming Instruction Set").
        for (uint8_t wr = 0; wr < 2; wr++) {
            AvrIspProgrammerHvspTransfer(sixteenClocks, instruction | wr << 3, 0x00);
            for (uint16_t i = 0; i < time100us; i++) {
                AvrIspProgrammerDelayUs(100);
            }
        }
    } else {
        AvrIspProgrammerHvppWritePulse(interface == AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, bs1, bs2, time100us);
    }
    return AvrIspProgrammerHvWaitReady(interface);
}

/**
 * Reads the signature (2545T, page 297, 28.7.13 "Reading the signature bytes"). A locked device answers it too.
 */
static inline void AvrIspProgrammerHvReadSignature(AvrIspProgrammerHvInterface_t interface, uint8_t signature[3]) {
    AvrIspProgrammerHvLoadCommand(interface, 0x08);
    for (uint8_t i = 0; i < 3; i++) {
        AvrIspProgrammerHvLoad(interface, 0, 0, i);
        signature[i] = AvrIspProgrammerHvRead(interface, 0, 0);
    }
}

/**
 * Tries all protocols and all ways to enter programming mode until it reads the signature of a known device. It does not change the target.
 *
 * HVPP goes first. An HVSP device then gets no clock pulses, so it executes nothing.
 *
 * @param signature Receives the signature of the device. When no device is known, it receives the last answer that is not only 0x00 or 0xFF, otherwise 0xFF 0xFF 0xFF.
 *
 * @returns The device, in programming mode. NULL when there is no known device. The target is then off.
 */
static inline const AvrIspProgrammerHvDevice_t *AvrIspProgrammerHvDetect(uint8_t signature[3]) {
    memset(signature, 0xFF, 3);

    for (uint8_t interface = 0; interface < AVR_ISP_PROGRAMMER_HV_INTERFACE_COUNT; interface++) {
        for (uint8_t entry = 0; entry < AVR_ISP_PROGRAMMER_HV_ENTER_COUNT; entry++) {
            uint8_t answer[3];
            AvrIspProgrammerHvEnter((AvrIspProgrammerHvInterface_t)interface, (AvrIspProgrammerHvEntry_t)entry);
            AvrIspProgrammerHvReadSignature((AvrIspProgrammerHvInterface_t)interface, answer);

            const AvrIspProgrammerHvDevice_t *device = AvrIspProgrammerHvFindDevice(answer);
            if (device != NULL && device->interface == interface) {
                memcpy(signature, answer, sizeof(answer));
                if (device->entry != entry) {
                    // The device can answer to another way than its own, but then its oscillator can be too slow and flash reads can fail. Measured on an ATtiny26 with 12 V 20 us after VCC. A device with a disabled RESET pin possibly does not accept its own way.
                    AvrIspProgrammerHvEnter(device->interface, device->entry);
                    AvrIspProgrammerHvReadSignature(device->interface, answer);
                    if (memcmp(signature, answer, sizeof(answer)) != 0) {
                        AvrIspProgrammerHvEnter(device->interface, (AvrIspProgrammerHvEntry_t)entry);
                    }
                }
                return device;
            }
            if ((answer[0] != 0x00 && answer[0] != 0xFF) || answer[0] != answer[1] || answer[0] != answer[2]) {
                memcpy(signature, answer, sizeof(answer));
            }
        }
    }

    AvrIspProgrammerHvExit();
    return NULL;
}

/**
 * Erases the flash, the EEPROM and the lock bits (2545T, page 292, 28.7.3 "Chip erase"). The EEPROM stays when the EESAVE fuse is programmed.
 *
 * @returns 1 when the target is ready, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerHvErase(const AvrIspProgrammerHvDevice_t *device) {
    AvrIspProgrammerHvLoadCommand(device->interface, 0x80);

    // Most devices without a busy signal need 5 - 15 ms (0841G, page 85, Table 30 "Parallel Programming Characteristics"; 1004D, page 42, Table 17 "High-voltage Serial Programming Characteristics").
    uint8_t ready = AvrIspProgrammerHvWrite(device->interface, 0, 0, 100 * device->timedPulses);
    AvrIspProgrammerHvLoadCommand(device->interface, 0x00); // No operation (2586Q, page 157, 20.7.3 "Chip Erase", step 3).
    return ready;
}

static inline void AvrIspProgrammerHvLoadAddress(AvrIspProgrammerHvInterface_t interface, uint16_t address) {
    AvrIspProgrammerHvLoad(interface, 0, 1, address >> 8);
    AvrIspProgrammerHvLoad(interface, 0, 0, address);
}

/**
 * Loads bits 23..16 of a word address, for a device with more than 128 KB of flash (2549Q, page 332, 30.7.4 "Programming the Flash", step H). All these devices use HVPP without shared pins.
 *
 * @param address The address in bytes.
 */
static inline void AvrIspProgrammerHvLoadExtendedAddress(const AvrIspProgrammerHvDevice_t *device, uint32_t address) {
    if (device->flashKilobytes > 128) {
        AvrIspProgrammerHvppLoad(0, 0, 0, 1, address >> 17);
    }
}

/**
 * Latches the loaded data in the page buffer (2586Q, page 158, Table 20-16 "High-voltage Serial Programming Instruction Set").
 *
 * @param bs1 1 after the high byte of flash data, otherwise 0.
 */
static inline void AvrIspProgrammerHvLatch(AvrIspProgrammerHvInterface_t interface, uint8_t bs1) {
    if (AvrIspProgrammerHvIsSerial(interface)) {
        uint8_t sixteenClocks = interface == AVR_ISP_PROGRAMMER_HVSP_16_CLOCKS;
        AvrIspProgrammerHvspTransfer(sixteenClocks, 0x6D | bs1 << 4, 0x00);
        AvrIspProgrammerHvspTransfer(sixteenClocks, 0x6C | bs1 << 4, 0x00);
    } else {
        AvrIspProgrammerHvppLatch(interface == AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, bs1);
    }
}

/**
 * Reads a byte of the flash (2545T, page 295, 28.7.6 "Reading the flash"). Lock bits can prevent this.
 *
 * @param address The address in bytes.
 */
static inline uint8_t AvrIspProgrammerHvReadFlash(const AvrIspProgrammerHvDevice_t *device, uint32_t address) {
    AvrIspProgrammerHvLoadCommand(device->interface, 0x02);
    AvrIspProgrammerHvLoadExtendedAddress(device, address);
    AvrIspProgrammerHvLoadAddress(device->interface, address / 2);
    return AvrIspProgrammerHvRead(device->interface, address & 1, 0);
}

/**
 * Reads a byte of the EEPROM (2545T, page 295, 28.7.7 "Reading the EEPROM"). Lock bits can prevent this.
 */
static inline uint8_t AvrIspProgrammerHvReadEeprom(const AvrIspProgrammerHvDevice_t *device, uint16_t address) {
    AvrIspProgrammerHvLoadCommand(device->interface, 0x03);
    AvrIspProgrammerHvLoadAddress(device->interface, address);
    return AvrIspProgrammerHvRead(device->interface, 0, 0);
}

/**
 * Writes a page of the flash (2545T, page 292, 28.7.4 "Programming the flash"). It can only change a 1 to a 0, so erase the device first. The lock bits must be unprogrammed.
 *
 * Without a page buffer, the page is one word, and each byte has its own write pulse (0838H, page 39, "Programming the Flash").
 *
 * @param address The address in bytes, a multiple of the page size.
 * @param page The contents: 2 * device->flashPageWords bytes.
 *
 * @returns 1 when the page reads back correctly, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerHvWriteFlashPage(const AvrIspProgrammerHvDevice_t *device, uint32_t address, const uint8_t *page) {
    AvrIspProgrammerHvInterface_t interface = device->interface;
    uint16_t word = address / 2;
    uint8_t hasPageBuffer = device->flashPageWords > 1;
    uint8_t ready = 1;

    AvrIspProgrammerHvLoadCommand(interface, 0x10);
    for (uint8_t i = 0; i < device->flashPageWords; i++) {
        if (!hasPageBuffer) {
            AvrIspProgrammerHvLoad(interface, 0, 1, word >> 8);
        }
        AvrIspProgrammerHvLoad(interface, 0, 0, word + i);
        for (uint8_t high = 0; high < 2; high++) {
            uint8_t value = page[2 * i + high];
            AvrIspProgrammerHvLoad(interface, 1, high, value);
            if (hasPageBuffer) {
                if (high || device->latchesBytes) {
                    AvrIspProgrammerHvLatch(interface, high);
                }
            } else if (value != 0xFF) {
                ready &= AvrIspProgrammerHvWrite(interface, high, 0, 0);
            }
        }
    }
    if (hasPageBuffer) {
        // The high address comes after the data. When BS1 and PAGEL are one pin, it also gives a latch pulse.
        AvrIspProgrammerHvLoad(interface, 0, 1, word >> 8);
        AvrIspProgrammerHvLoadExtendedAddress(device, address);
        ready = AvrIspProgrammerHvWrite(interface, 0, 0, 0);
    }
    AvrIspProgrammerHvLoadCommand(interface, 0x00);

    for (uint16_t i = 0; ready && i < 2 * device->flashPageWords; i++) {
        ready = AvrIspProgrammerHvReadFlash(device, address + i) == page[i];
    }
    return ready;
}

/**
 * Writes a byte of the EEPROM (2545T, page 294, 28.7.5 "Programming the EEPROM"). It can only change a 1 to a 0. The lock bits must be unprogrammed.
 *
 * The device writes only the loaded bytes of a page (2586Q, page 160, note 4 to Table 20-16).
 *
 * @returns 1 when the byte reads back correctly, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerHvWriteEeprom(const AvrIspProgrammerHvDevice_t *device, uint16_t address, uint8_t value) {
    AvrIspProgrammerHvLoadCommand(device->interface, 0x11);
    AvrIspProgrammerHvLoadAddress(device->interface, address);
    AvrIspProgrammerHvLoad(device->interface, 1, 0, value);
    if (device->eepromPageSize > 1) {
        AvrIspProgrammerHvLatch(device->interface, 0);
    }
    uint8_t ready = AvrIspProgrammerHvWrite(device->interface, 0, 0, 0);
    AvrIspProgrammerHvLoadCommand(device->interface, 0x00);
    return ready && AvrIspProgrammerHvReadEeprom(device, address) == value;
}

/**
 * Reads the fuse bits (2545T, page 297, 28.7.12 "Reading the fuse and lock bits"). A programmed fuse reads as 0. A bit that is not a fuse reads as 1.
 *
 * @param fuses Receives the low, high and extended fuse byte.
 */
static inline void AvrIspProgrammerHvReadFuseBits(const AvrIspProgrammerHvDevice_t *device, uint8_t fuses[3]) {
    AvrIspProgrammerHvLoadCommand(device->interface, 0x04);
    // Some devices have the fuse bits and the lock bits in one byte, at BS1 = 1 (0841G, page 84, "Reading the Fuse and Lock Bits").
    fuses[0] = AvrIspProgrammerHvRead(device->interface, device->fusesInLockByte, 0) | ~device->fuseMask[0];
    fuses[1] = device->fuseMask[1] ? AvrIspProgrammerHvRead(device->interface, 1, 1) | ~device->fuseMask[1] : 0xFF;
    fuses[2] = device->fuseMask[2] ? AvrIspProgrammerHvRead(device->interface, 0, 1) | ~device->fuseMask[2] : 0xFF;
}

/**
 * Writes the fuse bits (2545T, page 296, 28.7.8 - 28.7.10). It skips a byte that the device does not have, and writes a bit that is not a fuse as 1. The lock bits must be unprogrammed.
 *
 * @param fuses The low, high and extended fuse byte.
 *
 * @returns 1 when the fuse bits read back correctly, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerHvWriteFuseBits(const AvrIspProgrammerHvDevice_t *device, const uint8_t fuses[3]) {
    for (uint8_t i = 0; i < 3; i++) {
        if (device->fuseMask[i] == 0) {
            continue;
        }
        AvrIspProgrammerHvLoadCommand(device->interface, 0x40);
        AvrIspProgrammerHvLoad(device->interface, 1, 0, fuses[i] | ~device->fuseMask[i]);
        // A device without a busy signal needs 1.0 - 1.8 ms (0841G, page 85, Table 30; 1004D, page 42, Table 17).
        if (!AvrIspProgrammerHvWrite(device->interface, i == 1, i == 2, device->timedPulses ? 15 : 0)) {
            return 0;
        }
    }

    uint8_t readBack[3];
    AvrIspProgrammerHvReadFuseBits(device, readBack);
    for (uint8_t i = 0; i < 3; i++) {
        if ((readBack[i] ^ fuses[i]) & device->fuseMask[i]) {
            return 0;
        }
    }
    return 1;
}

/**
 * Reads the lock bits (2545T, page 297, 28.7.12 "Reading the fuse and lock bits"). A programmed lock bit reads as 0. A bit that is not a lock bit reads as 1.
 *
 * @returns The lock bits, on the positions that AvrIspProgrammerHvWriteLockBits() uses.
 */
static inline uint8_t AvrIspProgrammerHvReadLockBits(const AvrIspProgrammerHvDevice_t *device) {
    AvrIspProgrammerHvLoadCommand(device->interface, 0x04);
    uint8_t value = AvrIspProgrammerHvRead(device->interface, 1, 0);
    if (device->fusesInLockByte) {
        // Lock bit 1 is bit 7 and lock bit 2 is bit 6 during reading. They are bit 1 and bit 2 during writing (0841G, page 84, "Reading the Fuse and Lock Bits" and "Programming the Lock Bits").
        value = (value >> 6 & 0x02) | (value >> 4 & 0x04);
    }
    return value | ~device->lockMask;
}

/**
 * Writes the lock bits (2545T, page 297, 28.7.11 "Programming the lock bits"). Only a chip erase makes a lock bit 1 again.
 *
 * @returns 1 when the lock bits read back correctly, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerHvWriteLockBits(const AvrIspProgrammerHvDevice_t *device, uint8_t lockBits) {
    lockBits |= ~device->lockMask;
    AvrIspProgrammerHvLoadCommand(device->interface, 0x20);
    AvrIspProgrammerHvLoad(device->interface, 1, 0, lockBits);
    return AvrIspProgrammerHvWrite(device->interface, 0, 0, 0) && AvrIspProgrammerHvReadLockBits(device) == lockBits;
}

/**
 * @returns 1 when the lock bits prevent a change of the fuse bits (2545T, page 285, Table 28-2 "Lock bit protection modes"), otherwise 0.
 */
static inline uint8_t AvrIspProgrammerHvIsLocked(const AvrIspProgrammerHvDevice_t *device) {
    return (AvrIspProgrammerHvReadLockBits(device) & device->fuseLockMask) != device->fuseLockMask;
}

/**
 * @param fuses The low, high and extended fuse byte of the device.
 *
 * @returns 1 when this fuse bit switches ISP off, otherwise 0. ISP needs the default value of all these fuse bits.
 */
static inline uint8_t AvrIspProgrammerHvIsIspOff(const AvrIspProgrammerHvDevice_t *device, const uint8_t fuses[3], AvrIspProgrammerHvIspFuse_t ispFuse) {
    uint8_t position = device->ispFuses[ispFuse];
    if (position == AVR_ISP_PROGRAMMER_HV_NO_FUSE) {
        return 0;
    }
    return (fuses[position / 8] ^ device->fuses[position / 8]) >> position % 8 & 1;
}

/**
 * Changes only the fuse bits that switch ISP off. It does not write them to the device.
 *
 * @param fuses The low, high and extended fuse byte of the device.
 *
 * @returns The number of changed bits.
 */
static inline uint8_t AvrIspProgrammerHvRepairFuseBits(const AvrIspProgrammerHvDevice_t *device, uint8_t fuses[3]) {
    uint8_t count = 0;
    for (uint8_t i = 0; i < AVR_ISP_PROGRAMMER_HV_ISP_FUSE_COUNT; i++) {
        if (AvrIspProgrammerHvIsIspOff(device, fuses, (AvrIspProgrammerHvIspFuse_t)i)) {
            fuses[device->ispFuses[i] / 8] ^= 1 << device->ispFuses[i] % 8;
            count++;
        }
    }
    return count;
}

/**
 * @returns The clock source that the fuse bits select. ISP works only when the device has a clock.
 */
static inline AvrIspProgrammerHvClock_t AvrIspProgrammerHvGetClock(const AvrIspProgrammerHvDevice_t *device, const uint8_t fuses[3]) {
    return (AvrIspProgrammerHvClock_t)device->clocks[fuses[0] & 0x0F];
}

#endif
