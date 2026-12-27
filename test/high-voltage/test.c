/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Rescues each device of the high voltage list on a PC, writes its flash and EEPROM, checks the result, and records the pins of some devices in a VCD file.
 * Usage: test <output directory>
 *
 */

#include <AvrIspProgrammer/HighVoltage.h>
#include <stdlib.h>
#include <string.h>

// One device for each interface, and for each way to program.
static const char *const RecordedDevices[] = {"ATmega8", "ATmega48", "AT90S1200", "AT90S2333", "ATtiny2313", "ATtiny85", "ATtiny15", "AT90S2323"};

static const char *outputDirectory;

static void Begin(const char *name) {
    char path[4096];
    snprintf(path, sizeof(path), "%s/HighVoltage-%s.vcd", outputDirectory, name);
    vcd = fopen(path, "w");
    if (vcd == NULL) {
        perror(path);
        exit(1);
    }

    fputs("$timescale 1 us $end\n$scope module high_voltage $end\n", vcd);
    for (Pin_t pin = VCC; pin < PIN_COUNT; pin++) {
        fprintf(vcd, "$var wire 1 %c %s $end\n", 'A' + pin, PinNames[pin]);
    }
    fputs("$var wire 8 Z DATA $end\n$upscope $end\n$enddefinitions $end\n#0\n", vcd);
    for (Pin_t pin = VCC; pin < PIN_COUNT; pin++) {
        fprintf(vcd, "0%c\n", 'A' + pin);
    }
}

static void End(void) {
    if (vcd != NULL) {
        assert(fclose(vcd) == 0);
        vcd = NULL;
    }
}

/**
 * Puts a locked device in the socket. No fuse bit has its default value.
 */
static void InsertTarget(const AvrIspProgrammerHvDevice_t *device, AvrIspProgrammerHvEntry_t entry) {
    memset(pins, 0, sizeof(pins));
    timeUs = 0;
    targetIsProgramming = 0;
    targetIsSerial = AvrIspProgrammerHvIsSerial(device->interface);
    targetSharedPin = device->interface == AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN;
    targetSixteenClocks = device->interface == AVR_ISP_PROGRAMMER_HVSP_16_CLOCKS;
    targetEntry = entry;
    targetAcceptsAnyEntry = 0;
    targetTimedPulses = device->timedPulses;
    targetFusesInLockByte = device->fusesInLockByte;
    memcpy(targetSignature, device->signature, sizeof(targetSignature));
    for (uint8_t i = 0; i < sizeof(targetFuses); i++) {
        targetFuses[i] = ~device->fuses[i];
    }
    targetLockBits = ~device->fuseLockMask;
    targetFuseLockMask = device->fuseLockMask;
    targetPageWords = device->flashPageWords;
    targetLatchesBytes = device->latchesBytes;
    targetHasEepromBuffer = device->eepromPageSize > 1;
    targetIsStuck = 0;
}

/**
 * Switches ISP off with one fuse bit at a time. The repair changes only that bit.
 */
static void Repair(const AvrIspProgrammerHvDevice_t *device) {
    uint8_t fuses[3];
    memcpy(fuses, device->fuses, sizeof(fuses));
    assert(AvrIspProgrammerHvRepairFuseBits(device, fuses) == 0);
    assert(strlen(device->clocks) == 16);
    assert(AvrIspProgrammerHvGetClock(device, fuses) != AVR_ISP_PROGRAMMER_HV_CLOCK_RESERVED);

    assert(device->ispFuses[AVR_ISP_PROGRAMMER_HV_SPIEN] != AVR_ISP_PROGRAMMER_HV_NO_FUSE);
    for (uint8_t i = 0; i < AVR_ISP_PROGRAMMER_HV_ISP_FUSE_COUNT; i++) {
        uint8_t position = device->ispFuses[i];
        if (position == AVR_ISP_PROGRAMMER_HV_NO_FUSE) {
            continue;
        }
        uint8_t mask = 1 << position % 8;
        assert(device->fuseMask[position / 8] & mask);
        // SPIEN is programmed (0) by default. The other two are not.
        assert(!(device->fuses[position / 8] & mask) == (i == AVR_ISP_PROGRAMMER_HV_SPIEN));

        fuses[position / 8] ^= mask;
        assert(AvrIspProgrammerHvIsIspOff(device, fuses, (AvrIspProgrammerHvIspFuse_t)i));
        assert(AvrIspProgrammerHvRepairFuseBits(device, fuses) == 1);
        assert(memcmp(fuses, device->fuses, sizeof(fuses)) == 0);
    }
}

/**
 * Writes the first and the last page of the flash, and the first and the last byte of the EEPROM. A recording has only the last ones, without the writes that fail, to keep the file small.
 */
static void WriteMemories(const AvrIspProgrammerHvDevice_t *device) {
    uint8_t page[256];
    uint16_t pageSize = 2 * device->flashPageWords;
    uint32_t flashSize = device->flashKilobytes * 1024UL;
    const uint32_t pages[] = {0, flashSize - pageSize};

    uint8_t isRecording = vcd != NULL;
    for (uint8_t i = isRecording; i < 2; i++) {
        for (uint16_t j = 0; j < pageSize; j++) {
            page[j] = 0x5A + i + 7 * j;
        }
        assert(AvrIspProgrammerHvReadFlash(device, pages[i]) == 0xFF);
        assert(AvrIspProgrammerHvWriteFlashPage(device, pages[i], page));
        assert(memcmp(&targetFlash[pages[i]], page, pageSize) == 0);

        uint16_t address = i == 0 ? 0 : device->eepromSize - 1;
        assert(AvrIspProgrammerHvReadEeprom(device, address) == 0xFF);
        assert(AvrIspProgrammerHvWriteEeprom(device, address, 0xA5 + i));
        assert(targetEeprom[address] == 0xA5 + i);
        if (isRecording) {
            continue;
        }
        // The device cannot change a 0 to a 1.
        page[0] = 0xFF;
        assert(!AvrIspProgrammerHvWriteFlashPage(device, pages[i], page));
        assert(!AvrIspProgrammerHvWriteEeprom(device, address, 0xFF));
    }
    // The bytes between them stay erased.
    for (uint32_t i = pageSize; i < flashSize - pageSize; i++) {
        assert(targetFlash[i] == 0xFF);
    }
    for (uint16_t i = 1; i < device->eepromSize - 1; i++) {
        assert(targetEeprom[i] == 0xFF);
    }
}

static void Rescue(const AvrIspProgrammerHvDevice_t *expected, AvrIspProgrammerHvEntry_t entry) {
    static const uint8_t programmed[3] = {0x00, 0x00, 0x00};
    uint8_t signature[3];
    uint8_t fuses[3];

    InsertTarget(expected, entry);
    const AvrIspProgrammerHvDevice_t *device = AvrIspProgrammerHvDetect(signature);
    assert(device == expected);
    assert(memcmp(signature, expected->signature, sizeof(signature)) == 0);

    // A locked device refuses new fuse bits.
    assert(AvrIspProgrammerHvIsLocked(device));
    assert(!AvrIspProgrammerHvWriteFuseBits(device, device->fuses));

    assert(AvrIspProgrammerHvErase(device));
    assert(!AvrIspProgrammerHvIsLocked(device));
    assert(AvrIspProgrammerHvReadLockBits(device) == 0xFF);

    assert(AvrIspProgrammerHvWriteFuseBits(device, device->fuses));
    AvrIspProgrammerHvReadFuseBits(device, fuses);
    assert(memcmp(fuses, device->fuses, sizeof(fuses)) == 0);
    assert(AvrIspProgrammerHvWriteFuseBits(device, programmed));

    WriteMemories(device);

    assert(AvrIspProgrammerHvWriteLockBits(device, 0x00));
    assert(AvrIspProgrammerHvReadLockBits(device) == (uint8_t)~device->lockMask);
    assert(AvrIspProgrammerHvIsLocked(device));

    AvrIspProgrammerHvExit();
    assert(!pins[VCC] && !pins[HIGH_VOLTAGE]);
}

static uint8_t HasSameStyle(const AvrIspProgrammerHvDevice_t *a, const AvrIspProgrammerHvDevice_t *b) {
    return a->interface == b->interface && a->entry == b->entry && a->timedPulses == b->timedPulses && a->fusesInLockByte == b->fusesInLockByte &&
           (a->flashPageWords == 1) == (b->flashPageWords == 1) && a->latchesBytes == b->latchesBytes && (a->eepromPageSize == 1) == (b->eepromPageSize == 1);
}

/**
 * The devices with the same programming style are next to each other in the list.
 */
static void CheckGroups(void) {
    for (uint8_t i = 2; i < AVR_ISP_PROGRAMMER_HV_DEVICE_COUNT; i++) {
        const AvrIspProgrammerHvDevice_t *device = AvrIspProgrammerHvGetDevice(i);
        for (uint8_t j = 0; j < i - 1 && !HasSameStyle(device, AvrIspProgrammerHvGetDevice(i - 1)); j++) {
            assert(!HasSameStyle(device, AvrIspProgrammerHvGetDevice(j)));
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <output directory>\n", argv[0]);
        return 1;
    }
    outputDirectory = argv[1];

    CheckGroups();

    for (uint8_t i = 0; i < AVR_ISP_PROGRAMMER_HV_DEVICE_COUNT; i++) {
        const AvrIspProgrammerHvDevice_t *device = AvrIspProgrammerHvGetDevice(i);
        for (uint8_t j = 0; j < sizeof(RecordedDevices) / sizeof(RecordedDevices[0]); j++) {
            if (strcmp(device->name, RecordedDevices[j]) == 0) {
                Begin(device->name);
            }
        }
        Rescue(device, device->entry);
        End();

        // A device with a disabled RESET pin.
        Rescue(device, AVR_ISP_PROGRAMMER_HV_ENTER_SIMULTANEOUS);

        Repair(device);

        // A device that answers to each way to enter programming mode ends up with its own way.
        uint8_t signature[3];
        InsertTarget(device, device->entry);
        targetAcceptsAnyEntry = 1;
        assert(AvrIspProgrammerHvDetect(signature) == device);
        assert(targetIsProgramming && targetLastEntry == device->entry);
        AvrIspProgrammerHvExit();

        // Without a busy signal in time, the write fails.
        InsertTarget(device, device->entry);
        AvrIspProgrammerHvEnter(device->interface, device->entry);
        targetIsStuck = 1;
        Record(RDY, 0);
        assert(!AvrIspProgrammerHvErase(device));
        AvrIspProgrammerHvExit();
    }

    // An unknown device, and an empty socket.
    uint8_t signature[3];
    InsertTarget(AvrIspProgrammerHvGetDevice(0), AvrIspProgrammerHvGetDevice(0)->entry);
    memcpy(targetSignature, (const uint8_t[]){0x1E, 0xEE, 0xEE}, sizeof(targetSignature));
    assert(AvrIspProgrammerHvDetect(signature) == NULL);
    assert(memcmp(signature, targetSignature, sizeof(signature)) == 0);
    assert(!pins[VCC] && !pins[HIGH_VOLTAGE]);

    targetEntry = AVR_ISP_PROGRAMMER_HV_ENTER_COUNT;
    assert(AvrIspProgrammerHvDetect(signature) == NULL);
    assert(memcmp(signature, (const uint8_t[]){0xFF, 0xFF, 0xFF}, sizeof(signature)) == 0);

    printf("%u devices rescued with high voltage programming.\n", (unsigned)AVR_ISP_PROGRAMMER_HV_DEVICE_COUNT);
}
