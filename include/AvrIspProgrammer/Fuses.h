/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Read and write the fuse bits and lock bits.
 *
 * Sources:
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 *
 */

#ifndef AvrIspProgrammer_Fuses_h
#define AvrIspProgrammer_Fuses_h

#include <stdint.h>

#include "Protocol.h"

/**
 * The three fuse bytes (2545T, page 286, 28.2 "Fuse bits"). A programmed fuse reads as 0.
 */
typedef struct {
    uint8_t low;
    uint8_t high;
    uint8_t extended;
} FuseBits_t;

/**
 * Read all fuse bits (2545T, page 300, Table 28-17 "Serial programming instruction set").
 *
 * @param fusebits Fuse bits.
 */
static inline void AvrIspProgrammerReadFuseBits(FuseBits_t *fusebits) {
    fusebits->low = AvrIspProgrammerSerialProgrammingInstruction(
        0x50,
        0x00,
        0x00,
        0x00);

    fusebits->high = AvrIspProgrammerSerialProgrammingInstruction(
        0x58,
        0x08,
        0x00,
        0x00);

    fusebits->extended = AvrIspProgrammerSerialProgrammingInstruction(
        0x50,
        0x08,
        0x00,
        0x00);
}

/**
 * Write all fuse bits (2545T, page 301, Table 28-17 "Serial programming instruction set"). Write unused bits as 1 (2545T, page 301, note 4).
 *
 * New values, except EESAVE, take effect when the target leaves programming mode (2545T, page 288, 28.2.1 "Latching of fuses").
 *
 * @param fusebits Fuse bits.
 */
static inline void AvrIspProgrammerWriteFuseBits(FuseBits_t *fusebits) {
    AvrIspProgrammerSerialProgrammingInstruction(0xAC, 0xA0, 0x00, fusebits->low);
    AvrIspProgrammingWaitReady();
    AvrIspProgrammerSerialProgrammingInstruction(0xAC, 0xA8, 0x00, fusebits->high);
    AvrIspProgrammingWaitReady();
    AvrIspProgrammerSerialProgrammingInstruction(0xAC, 0xA4, 0x00, fusebits->extended);
    AvrIspProgrammingWaitReady();
}

/**
 * Read lock bits (2545T, page 300, Table 28-17 "Serial programming instruction set").
 */
static inline uint8_t AvrIspProgrammerReadLockBits(void) {
    return AvrIspProgrammerSerialProgrammingInstruction(
        0x58,
        0x00,
        0x00,
        0x00);
}

/**
 * Write lock bits (2545T, page 301, Table 28-17 "Serial programming instruction set"). Write unused bits as 1 (2545T, page 301, note 4).
 *
 * Write the fuse bits first: lock bit LB1 locks the fuse bits (2545T, page 288, 28.2 "Fuse bits").
 */
static inline void AvrIspProgrammerWriteLockBits(uint8_t lockbits) {
    AvrIspProgrammerSerialProgrammingInstruction(0xAC, 0xE0, 0x00, lockbits);
    AvrIspProgrammingWaitReady();
}

#endif
