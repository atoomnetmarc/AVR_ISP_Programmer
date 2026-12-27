/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Runs the library on a PC. Connects a simulated target and records the pins in a VCD file.
 *
 * Sources:
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 *
 */

#ifndef AvrIspProgrammerImplementationSpecific_h
#define AvrIspProgrammerImplementationSpecific_h

#include <assert.h>
#include <stdint.h>
#include <stdio.h>

#define _BV(bit) (1 << (bit))

typedef enum {
    RESET,
    SCK,
    MOSI,
    MISO,
    PIN_COUNT,
} Pin_t;

static FILE *vcd;
static uint8_t pins[PIN_COUNT];
static uint32_t timeUs;
static uint8_t ioInitialized;

// The simulated target. It answers instructions, but has no memory.
static const uint8_t targetSignature[3] = {0x1E, 0x92, 0x05}; // ATmega48 (2545T, page 288, Table 28-8 "Device ID").
static uint8_t targetFailedEnables;                           // Number of programming enable instructions without an echo.
static uint8_t targetBusyPolls;                               // Number of polls that answer busy after a write.
static uint8_t targetAnswer;                                  // Answer to the next read instruction. Goes up by 1 per read, except for the signature.
static uint8_t targetInstruction[4];
static uint8_t targetBitCount;
static uint8_t targetPollsLeft;

static inline void SetPin(Pin_t pin, uint8_t value) {
    if (pins[pin] != value) {
        pins[pin] = value;
        fprintf(vcd, "%u%c\n", value, "RCOI"[pin]);
    }
}

/**
 * @returns The byte that the target sends while it receives the byte with this index. By default, that is the previous byte.
 */
static inline uint8_t TargetReply(uint8_t index) {
    const uint8_t *instruction = targetInstruction;

    if (index == 0) {
        return 0x00;
    }

    if (index == 2 && instruction[0] == 0xAC && instruction[1] == 0x53 && targetFailedEnables > 0) {
        targetFailedEnables--;
        return 0x00;
    }

    if (index == 3) {
        switch (instruction[0]) {
            case 0x20: // Read program memory, low byte
            case 0x28: // Read program memory, high byte
            case 0x38: // Read calibration byte
            case 0x50: // Read fuse bits, extended fuse bits
            case 0x58: // Read lock bits, fuse high bits
                return targetAnswer++;
            case 0x30: // Read signature byte
                return targetSignature[instruction[2]];
            case 0xF0: // Poll RDY/~BSY
                if (targetPollsLeft > 0) {
                    targetPollsLeft--;
                    return 0x01;
                }
                return 0x00;
            default:
                targetPollsLeft = targetBusyPolls;
        }
    }

    return instruction[index - 1];
}

static inline void AvrIspProgrammerIoInit(void) {
    ioInitialized = 1;
}

static inline void AvrIspProgrammerIoResetHigh(void) {
    assert(ioInitialized);
    SetPin(RESET, 1);
}

static inline void AvrIspProgrammerIoResetLow(void) {
    SetPin(RESET, 0);
    targetBitCount = 0;
}

/**
 * The target samples MOSI on the rising edge of SCK.
 */
static inline void AvrIspProgrammerIoSckHigh(void) {
    uint8_t *byte = &targetInstruction[targetBitCount / 8];
    *byte = *byte << 1 | pins[MOSI];
    targetBitCount = (targetBitCount + 1) % 32;
    SetPin(SCK, 1);
}

/**
 * The target changes MISO on the falling edge of SCK.
 */
static inline void AvrIspProgrammerIoSckLow(void) {
    static uint8_t reply;

    if (pins[SCK] == 0) {
        return;
    }

    SetPin(SCK, 0);
    reply = targetBitCount % 8 ? reply << 1 : TargetReply(targetBitCount / 8);
    SetPin(MISO, reply >> 7);
}

static inline void AvrIspProgrammerIoMosiHigh(void) {
    SetPin(MOSI, 1);
}

static inline void AvrIspProgrammerIoMosiLow(void) {
    SetPin(MOSI, 0);
}

static inline uint8_t AvrIspProgrammerIoMiso(void) {
    return pins[MISO];
}

static inline void AvrIspProgrammerDelayUs(double us) {
    assert(us == (uint32_t)us); // The VCD file has a resolution of 1 us.
    timeUs += us;
    fprintf(vcd, "#%u\n", timeUs);
}

#endif
