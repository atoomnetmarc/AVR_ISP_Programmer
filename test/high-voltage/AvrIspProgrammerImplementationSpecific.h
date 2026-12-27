/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Runs the high voltage protocols on a PC. Connects a simulated target and records the pins in a VCD file.
 *
 * Sources:
 * - 0841G: Atmel AT90S8515 datasheet, revision 0841G (09/01).
 * - 1187H: Atmel ATtiny15L datasheet, revision 1187H (09/07).
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 * - 2586Q: Atmel ATtiny25/45/85 datasheet, revision 2586Q (08/2013).
 *
 */

#ifndef AvrIspProgrammerImplementationSpecific_h
#define AvrIspProgrammerImplementationSpecific_h

#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

typedef enum {
    VCC,
    HIGH_VOLTAGE,
    XTAL1,
    OE,
    WR,
    BS1,
    BS2,
    XA0,
    XA1,
    RDY,
    SCI,
    SCI16,
    SII,
    SDI,
    SDO,
    PAGEL,
    PIN_COUNT,
} Pin_t;

static const char *const PinNames[PIN_COUNT] = {"VCC", "12V", "XTAL1", "OE", "WR", "BS1", "BS2", "XA0", "XA1", "RDY", "SCI", "SCI16", "SII", "SDI", "SDO", "PAGEL"};

static FILE *vcd; // NULL: no recording.
static uint8_t pins[PIN_COUNT];
static uint8_t dataPins;
static uint32_t timeUs;

// The simulated target. Set per scenario:
static uint8_t targetIsSerial;
static uint8_t targetSharedPin;     // 1: XA1 and BS2 are one pin.
static uint8_t targetSixteenClocks; // 1: 16 clock pulses for each bit.
static uint8_t targetEntry;         // The accepted AvrIspProgrammerHvEntry_t.
static uint8_t targetAcceptsAnyEntry;
static uint8_t targetLastEntry; // The AvrIspProgrammerHvEntry_t of the last attempt.
static uint8_t targetTimedPulses;
static uint8_t targetFusesInLockByte;
static uint8_t targetSignature[3];
static uint8_t targetFuses[3];
static uint8_t targetLockBits;
static uint8_t targetFuseLockMask; // The lock bits that protect the fuse bits.
static uint8_t targetPageWords;    // 1: no page buffer.
static uint8_t targetLatchesBytes;
static uint8_t targetHasEepromBuffer;
static uint8_t targetIsStuck; // 1: the target stays busy.

static uint8_t targetIsProgramming;
static uint8_t targetCommand;
static uint32_t targetAddress;
static uint8_t targetData[2]; // The low and the high byte.
static uint8_t targetFlash[0x40000];
static uint8_t targetEeprom[0x1000];
static uint8_t targetPage[0x100]; // The page buffer. The write of a page erases it.
static int16_t targetEepromLatch; // The byte in the EEPROM page buffer, or -1.
static uint8_t targetOutput;
static uint32_t targetVccTime;
static uint32_t targetWriteStart;
static uint8_t targetClocks; // Since VCC.
static uint8_t targetBitCount;
static uint8_t targetBitClocks; // The clock pulses for the current bit of the ATtiny15.
static uint16_t targetSii;
static uint16_t targetSdi;

static inline void Record(Pin_t pin, uint8_t value) {
    if (pins[pin] != value) {
        pins[pin] = value;
        if (vcd != NULL) {
            fprintf(vcd, "%u%c\n", value, 'A' + pin);
        }
    }
}

static inline void RecordData(uint8_t value) {
    dataPins = value;
    if (vcd != NULL) {
        fputc('b', vcd);
        for (int8_t bit = 7; bit >= 0; bit--) {
            fputc('0' + (value >> bit & 1), vcd);
        }
        fputs(" Z\n", vcd);
    }
}

/**
 * Loads a command, an address or data (2545T, page 291, Table 28-13 "XA1 and XA0 coding").
 */
static inline void TargetLoad(uint8_t xa, uint8_t bs1, uint8_t bs2, uint8_t value) {
    if (xa == 0) {
        // 2549Q, page 329, Table 30-10 "BS2 and BS1 Encoding".
        uint8_t shift = bs2 ? 16 : bs1 ? 8
                                       : 0;
        targetAddress = (targetAddress & ~(0xFFUL << shift)) | (uint32_t)value << shift;
    } else if (xa == 1) {
        targetData[bs1] = value;
    } else if (xa == 2) {
        targetCommand = value;
    }
}

/**
 * Latches the loaded data in the page buffer (2545T, page 293, 28.7.4 "Programming the flash", step E). A second latch of the same byte can only change a 1 to a 0.
 */
static inline void TargetLatch(uint8_t bs1) {
    if (targetCommand == 0x10 && targetPageWords > 1) {
        uint8_t *word = &targetPage[2 * (targetAddress % targetPageWords)];
        if (!targetLatchesBytes || !bs1) {
            word[0] &= targetData[0];
        }
        if (bs1) {
            word[1] &= targetData[1];
        }
    } else if (targetCommand == 0x11) {
        targetEepromLatch = targetData[0];
    }
}

/**
 * The byte that the target sends (2545T, page 297, 28.7.12 and 28.7.13).
 */
static inline uint8_t TargetRead(uint8_t bs1, uint8_t bs2) {
    if (targetCommand == 0x02) {
        return targetFlash[2 * targetAddress + bs1];
    }
    if (targetCommand == 0x03 && !bs1) {
        return targetEeprom[(uint16_t)targetAddress];
    }
    if (targetCommand == 0x08 && !bs1 && (uint8_t)targetAddress < 3) {
        return targetSignature[(uint8_t)targetAddress];
    }
    if (targetCommand == 0x04 && targetFusesInLockByte) {
        // 0841G, page 84, "Reading the Fuse and Lock Bits".
        return bs1 ? (targetFuses[0] & 0x3F) | (targetLockBits & 0x02) << 6 | (targetLockBits & 0x04) << 4 : 0xFF;
    }
    if (targetCommand == 0x04) {
        return bs1 && !bs2 ? targetLockBits : targetFuses[bs1 ? 1 : bs2 ? 2
                                                                        : 0];
    }
    return 0xFF;
}

/**
 * The end of a pulse on ~WR (2545T, pages 296 and 297, 28.7.8 - 28.7.11).
 */
static inline void TargetWrite(uint8_t bs1, uint8_t bs2) {
    uint32_t width = timeUs - targetWriteStart;

    if (targetCommand == 0x80) {
        // 0841G, page 85, Table 30 "Parallel Programming Characteristics"; 0945I, page 107, Table 40 "Minimum WR Pulse Width for Chip Erase".
        if (!targetTimedPulses || (targetTimedPulses == 1 ? width >= 5000 && width <= 15000 : width >= 22000)) {
            targetLockBits = 0xFF;
            memset(targetFlash, 0xFF, sizeof(targetFlash));
            memset(targetEeprom, 0xFF, sizeof(targetEeprom));
        }
    } else if (targetCommand == 0x10 && targetPageWords == 1) {
        targetFlash[2 * targetAddress + bs1] &= targetData[bs1];
    } else if (targetCommand == 0x10) {
        assert(!bs1);
        uint32_t start = 2 * (targetAddress - targetAddress % targetPageWords);
        for (uint16_t i = 0; i < 2 * targetPageWords; i++) {
            targetFlash[start + i] &= targetPage[i];
        }
        memset(targetPage, 0xFF, sizeof(targetPage));
    } else if (targetCommand == 0x11) {
        targetEeprom[(uint16_t)targetAddress] &= targetHasEepromBuffer ? (uint8_t)targetEepromLatch : targetData[0];
        targetEepromLatch = -1;
    } else if (targetCommand == 0x40 && (targetLockBits & targetFuseLockMask) == targetFuseLockMask) {
        if (!targetTimedPulses || (width >= 1000 && width <= 1800)) {
            targetFuses[bs1 ? 1 : bs2 ? 2
                                      : 0] = targetData[0];
        }
    } else if (targetCommand == 0x20) {
        targetLockBits &= targetData[0];
    }
}

static inline uint8_t TargetXa1(void) {
    return pins[targetSharedPin ? BS2 : XA1];
}

/**
 * A frame of 11 bits (2586Q, page 158, Table 20-16 "High-voltage Serial Programming Instruction Set"). HighVoltage.h describes the bits of the instruction.
 */
static inline void TargetFrame(uint8_t instruction, uint8_t data) {
    uint8_t bs1 = instruction >> 4 & 1;
    uint8_t bs2 = instruction >> 1 & 1;

    if ((instruction & 0x8F) == 0x0C && instruction >> 5 != 3) {
        TargetLoad(instruction >> 5 & 3, bs1, 0, data);
    } else if ((instruction & 0xEF) == 0x6D) {
        TargetLatch(bs1);
    } else if ((instruction & 0xED) == 0x64) {
        targetWriteStart = timeUs;
    } else if ((instruction & 0xED) == 0x6C && targetWriteStart != 0) {
        TargetWrite(bs1, bs2);
        targetWriteStart = 0;
    } else if ((instruction & 0xED) == 0x68) {
        targetOutput = TargetRead(bs1, bs2);
    }
}

/**
 * A rising edge of the clock. The ATtiny15 reads its input at edge 8 and changes SDO at edge 9 (1187H, page 59, Table 26 "High-voltage Serial Programming Characteristics").
 */
static inline void TargetSerialClock(void) {
    uint8_t clocks = targetBitClocks = targetBitClocks % 16 + 1;

    if (!targetSixteenClocks || clocks == 8) {
        targetSii = targetSii << 1 | pins[SII];
        targetSdi = targetSdi << 1 | pins[SDI];
    }
    if (!targetSixteenClocks || clocks == 9) {
        Record(SDO, targetIsStuck ? 0 : targetBitCount < 8 ? targetOutput >> (7 - targetBitCount) & 1
                                                           : 1);
    }
    if ((!targetSixteenClocks || clocks == 16) && ++targetBitCount == 11) {
        TargetFrame(targetSii >> 2, targetSdi >> 2);
        targetBitCount = 0;
        targetSii = targetSdi = 0;
        Record(SDO, !targetIsStuck);
    }
}

static inline void AvrIspProgrammerDelayUs(double us) {
    assert(us == (uint32_t)us); // The VCD file has a resolution of 1 us.
    timeUs += us;
    if (vcd != NULL) {
        fprintf(vcd, "#%u\n", timeUs);
    }
}

static inline void AvrIspProgrammerHvIoInit(void) {
    for (Pin_t pin = XTAL1; pin < PIN_COUNT; pin++) {
        Record(pin, 0);
    }
    RecordData(0x00);
}

static inline void AvrIspProgrammerHvIoVcc(uint8_t on) {
    Record(VCC, on);
    targetVccTime = timeUs;
    targetClocks = 0;
}

static inline void AvrIspProgrammerHvIoHighVoltage(uint8_t on) {
    Record(HIGH_VOLTAGE, on);
    uint32_t time = timeUs - targetVccTime;
    uint8_t entry = time == 0 ? 2 : targetClocks >= 6 && time >= 100 ? 1
                                                                     : 0;

    targetLastEntry = entry;
    targetIsProgramming = on && pins[VCC] && (entry == targetEntry || targetAcceptsAnyEntry) && (entry != 0 || (time >= 20 && time <= 60)) && !pins[BS1] && !pins[XA0] && !TargetXa1() && !pins[SDO];
    targetCommand = targetAddress = targetBitCount = targetBitClocks = 0;
    targetSii = targetSdi = 0;
    targetWriteStart = 0;
    targetOutput = 0xFF;
    memset(targetPage, 0xFF, sizeof(targetPage));
    targetEepromLatch = -1;
}

static inline void AvrIspProgrammerHvppIoRdyRelease(void) {
    Record(RDY, !(targetIsProgramming && !targetIsSerial && targetIsStuck));
}

static inline uint8_t AvrIspProgrammerHvppIoRdy(void) {
    return pins[RDY];
}

static inline void AvrIspProgrammerHvppIoXtal1(uint8_t level) {
    if (level && !pins[XTAL1]) {
        targetClocks += !targetIsSerial;
        if (targetIsProgramming && !targetIsSerial) {
            TargetLoad(TargetXa1() << 1 | pins[XA0], pins[BS1], !targetSharedPin && pins[BS2], dataPins);
        }
    }
    Record(XTAL1, level);
}

static inline void AvrIspProgrammerHvppIoOe(uint8_t level) {
    assert(pins[VCC]);
    Record(OE, level);
    if (!level) {
        RecordData(targetIsProgramming && !targetIsSerial ? TargetRead(pins[BS1], pins[BS2]) : 0xFF);
    }
}

static inline void AvrIspProgrammerHvppIoWr(uint8_t level) {
    assert(pins[VCC]);
    if (targetIsProgramming && !targetIsSerial && level != pins[WR]) {
        if (!level) {
            targetWriteStart = timeUs;
        } else if (targetWriteStart != 0) {
            TargetWrite(pins[BS1], pins[BS2]);
            targetWriteStart = 0;
        }
    }
    Record(WR, level);
}

static inline void AvrIspProgrammerHvppIoBs1(uint8_t level) {
    // When BS1 and PAGEL are one pin, the end of the pulse latches the high byte after its load.
    if (!level && pins[BS1] && targetIsProgramming && targetSharedPin) {
        TargetLatch(1);
    }
    Record(BS1, level);
}

static inline void AvrIspProgrammerHvppIoPagel(uint8_t level) {
    if (level && !pins[PAGEL] && targetIsProgramming && !targetIsSerial && !targetSharedPin) {
        TargetLatch(pins[BS1]);
    }
    Record(PAGEL, level);
}

static inline void AvrIspProgrammerHvppIoBs2(uint8_t level) {
    Record(BS2, level);
}

static inline void AvrIspProgrammerHvppIoXa0(uint8_t level) {
    Record(XA0, level);
}

static inline void AvrIspProgrammerHvppIoXa1(uint8_t level) {
    Record(XA1, level);
}

static inline void AvrIspProgrammerHvppIoDataWrite(uint8_t value) {
    assert(pins[OE]); // Otherwise, the target drives the data lines too.
    RecordData(value);
}

static inline void AvrIspProgrammerHvppIoDataRelease(void) {
    RecordData(0xFF);
}

static inline uint8_t AvrIspProgrammerHvppIoDataRead(void) {
    return dataPins;
}

static inline void AvrIspProgrammerHvspIoSdoRelease(void) {
    Record(SDO, 1);
}

static inline uint8_t AvrIspProgrammerHvspIoSdo(void) {
    return pins[SDO];
}

static inline void AvrIspProgrammerHvspIoSci(uint8_t level) {
    if (level && !pins[SCI] && targetIsSerial && !targetSixteenClocks) {
        targetClocks++;
        if (targetIsProgramming) {
            TargetSerialClock();
        }
    }
    Record(SCI, level);
}

static inline void AvrIspProgrammerHvspIoSci16(uint8_t level) {
    if (level && !pins[SCI16] && targetIsProgramming && targetSixteenClocks) {
        TargetSerialClock();
    }
    Record(SCI16, level);
}

static inline void AvrIspProgrammerHvspIoSii(uint8_t level) {
    Record(SII, level);
}

static inline void AvrIspProgrammerHvspIoSdi(uint8_t level) {
    Record(SDI, level);
}

#endif
