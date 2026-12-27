/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Read the signature and the calibration byte.
 *
 * Sources:
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 *
 */

#ifndef AvrIspProgrammer_Identification_h
#define AvrIspProgrammer_Identification_h

#include <stdint.h>

#include "Protocol.h"

/**
 * Read signature bytes (2545T, page 300, Table 28-17 "Serial programming instruction set"). The bytes are at addresses 0 - 2, for example 0x1E 0x92 0x05 for the ATmega48 (2545T, page 288, Table 28-8 "Device ID").
 *
 * @param signature The 3 byte signature.
 */
static inline void AvrIspProgrammerReadSignature(uint8_t signature[3]) {
    for (uint8_t i = 0; i < 3; i++) {
        signature[i] = AvrIspProgrammerSerialProgrammingInstruction(
            0x30,
            0x00,
            i,
            0x00);
    }
}

/**
 * Read calibration byte (2545T, page 300, Table 28-17 "Serial programming instruction set") of the internal RC oscillator (2545T, page 288, 28.4 "Calibration byte").
 */
static inline uint8_t AvrIspProgrammerReadCalibrationByte(void) {
    return AvrIspProgrammerSerialProgrammingInstruction(
        0x38,
        0x00,
        0x00,
        0x00);
}

#endif
