/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Detect the target, and erase and write it in the way that the device needs.
 *
 * Sources:
 * - 0838H: Atmel AT90S1200 datasheet, revision 0838H (03/02).
 * - 0943E: Atmel AVR910 In-System Programming application note, revision 0943E (08/08).
 *
 */

#ifndef AvrIspProgrammer_Target_h
#define AvrIspProgrammer_Target_h

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "Devices.h"
#include "Flash.h"
#include "Identification.h"
#include "Protocol.h"

/**
 * Enables serial programming and finds the device that matches the signature.
 *
 * It does not use the echo of the programming enable instruction, because the AT90S1200 datasheet does not describe one. The signature shows that the target accepts instructions (0943E, page 5, "Enable Memory Access").
 *
 * To find out which device it is, compare the signature or the name. The pointer is never equal to the address of a device constant, such as &AvrIspProgrammerAtmega48.
 *
 * @returns The device, or NULL when there is no target or its signature is unknown.
 */
static inline const AvrIspProgrammerDevice_t *AvrIspProgrammerDetect(void) {
    AvrIspProgrammerIoInit();

    for (uint8_t retries = 16; retries > 0; retries--) {
        uint8_t signature[3];
        AvrIspProgrammerSendProgrammingEnable();
        AvrIspProgrammerReadSignature(signature);

        for (uint8_t i = 0; i < sizeof(AvrIspProgrammerDevices) / sizeof(AvrIspProgrammerDevices[0]); i++) {
            const AvrIspProgrammerDevice_t *device = AvrIspProgrammerGetDevice(i);
            if (memcmp(signature, device->signature, sizeof(signature)) == 0) {
                return device;
            }
        }
    }

    AvrIspProgrammerDisableSerialProgramming();
    return NULL;
}

/**
 * Enables serial programming and checks that the target is the expected device.
 *
 * When a lock hides the signature of the expected device, it also accepts a target that answers 0x00 0x01 0x02 (0838H, page 37, "Signature Bytes"). That can be another device. AvrIspProgrammerErase() unlocks the target (0943E, page 5, "Device Code") and checks the signature.
 *
 * @returns 1 when the target is the expected device or hides its signature, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerEnable(const AvrIspProgrammerDevice_t *device) {
    static const uint8_t lockedSignature[3] = {0x00, 0x01, 0x02};

    AvrIspProgrammerIoInit();

    for (uint8_t retries = 16; retries > 0; retries--) {
        uint8_t signature[3];
        AvrIspProgrammerSendProgrammingEnable();
        AvrIspProgrammerReadSignature(signature);

        if (memcmp(signature, device->signature, sizeof(signature)) == 0 ||
            (device->lockHidesSignature && memcmp(signature, lockedSignature, sizeof(signature)) == 0)) {
            return 1;
        }
    }

    AvrIspProgrammerDisableSerialProgramming();
    return 0;
}

/**
 * Erases the flash, the EEPROM and the lock bits. See AvrIspProgrammerChipErase() for the EEPROM and the EESAVE fuse.
 *
 * @returns 1 when the target is erased, otherwise 0. Also 0 when an erased target turns out to be another device. Do not write that target.
 */
static inline uint8_t AvrIspProgrammerErase(const AvrIspProgrammerDevice_t *device) {
    if (device->chipEraseDelayMs == 0) {
        AvrIspProgrammerChipErase();
        return 1;
    }

    AvrIspProgrammerSerialProgrammingInstruction(0xAC, 0x80, 0x00, 0x00); // Chip erase (0838H, page 46, Table 19).
    for (uint8_t ms = 0; ms < device->chipEraseDelayMs; ms++) {
        AvrIspProgrammerDelayUs(1000);
    }

    // Pulse reset and enable serial programming again (0838H, page 45, "Serial Programming Algorithm", step 3).
    AvrIspProgrammerSendProgrammingEnable();

    // The signature shows that the target accepts instructions, and that an unlocked target is the expected device.
    uint8_t signature[3];
    AvrIspProgrammerReadSignature(signature);
    return memcmp(signature, device->signature, sizeof(signature)) == 0;
}

/**
 * Writes a flash byte on a device without flash pages (0838H, page 46, Table 19 "Serial Programming Instruction Set for AT90S1200").
 *
 * The target reads as 0xFF until the byte is written (0838H, page 45, "Data Polling Flash"). An erased byte is already 0xFF, so the function does not write 0xFF.
 *
 * @returns 1 when the byte reads back correctly, otherwise 0.
 */
static inline uint8_t AvrIspProgrammerWriteFlashByte(const AvrIspProgrammerDevice_t *device, uint16_t address, uint8_t data) {
    uint16_t wordAddress = address >> 1;

    if (data != 0xFF) {
        uint8_t instruction = address & 0x01 ? 0x48 : 0x40; // High byte or low byte
        AvrIspProgrammerSerialProgrammingInstruction(instruction, wordAddress >> 8, wordAddress & 0xFF, data);
    }

    for (uint8_t ms = 0; ms < device->flashByteDelayMs; ms++) {
        if (AvrIspProgrammerReadProgramMemory(address) == data) {
            return 1;
        }
        AvrIspProgrammerDelayUs(1000);
    }

    return AvrIspProgrammerReadProgramMemory(address) == data;
}

/**
 * Writes and verifies the flash. Erase the target first.
 *
 * @param device The target.
 * @param address Byte address. It must be even.
 * @param data The bytes to write.
 * @param size Number of bytes.
 *
 * @returns 1 when all bytes read back correctly, otherwise 0. Also 0 when the address is odd or the data does not fit in the flash.
 */
static inline uint8_t AvrIspProgrammerWriteFlash(const AvrIspProgrammerDevice_t *device, uint16_t address, const uint8_t *data, uint16_t size) {
    if (address & 0x01 || size > device->flashSize || address > device->flashSize - size) {
        return 0;
    }

    if (device->flashPageSize == 0) {
        for (uint16_t i = 0; i < size; i++) {
            if (!AvrIspProgrammerWriteFlashByte(device, address + i, data[i])) {
                return 0;
            }
        }
        return 1;
    }

    for (uint16_t i = 0; i < size; i += 2) {
        // Load whole words. The high byte after the last data byte stays erased.
        AvrIspProgrammerLoadProgramMemoryPage(address + i, data[i]);
        AvrIspProgrammerLoadProgramMemoryPage(address + i + 1, i + 1 < size ? data[i + 1] : 0xFF);

        // Write the page after its last word, and after the last data.
        if ((address + i + 2) % device->flashPageSize == 0 || i + 2 >= size) {
            AvrIspProgrammerWriteMemoryPage(address + i);
        }
    }

    for (uint16_t i = 0; i < size; i++) {
        if (AvrIspProgrammerReadProgramMemory(address + i) != data[i]) {
            return 0;
        }
    }
    return 1;
}

#endif
