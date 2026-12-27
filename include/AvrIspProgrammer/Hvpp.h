/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * High voltage parallel programming (HVPP): programming mode, loading, write pulses and reading.
 *
 * All pulses and delays are 1 us or longer. The datasheets ask for at most 200 ns for the pulses (2545T, page 313, Table 29-8 "Parallel programming characteristics").
 *
 * Sources:
 * - 2543L: Atmel ATtiny2313 datasheet, revision 2543L (08/10).
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 * - 2549Q: Atmel ATmega640/1280/1281/2560/2561 datasheet, revision 2549Q (02/2014).
 * - 8246B: Atmel ATtiny2313A/4313 datasheet, revision 8246B (09/11).
 *
 */

#ifndef AvrIspProgrammer_Hvpp_h
#define AvrIspProgrammer_Hvpp_h

#include <stdint.h>

#include <AvrIspProgrammerImplementationSpecific.h>

/**
 * Sets XA1 and BS2. Some devices have both signals on one pin (2543L, page 161, Table 71 "Pin Name Mapping"). Then both signals get the same level.
 */
static inline void AvrIspProgrammerHvppSetXa1Bs2(uint8_t sharedPin, uint8_t xa1, uint8_t bs2) {
    AvrIspProgrammerHvppIoXa1(sharedPin ? xa1 | bs2 : xa1);
    AvrIspProgrammerHvppIoBs2(sharedPin ? xa1 | bs2 : bs2);
}

/**
 * Loads a command, an address or a data byte (2545T, page 291, Table 28-13 "XA1 and XA0 coding").
 *
 * @param sharedPin 1: the device has XA1 and BS2 on one pin.
 * @param xa The levels of XA1 and XA0: 0 loads an address, 1 loads data and 2 loads a command.
 * @param bs1 0 loads the low byte of an address or of flash data, 1 loads the high byte.
 * @param bs2 1 loads the extended high byte of an address (2549Q, page 332, 30.7.4 "Programming the Flash", step H), otherwise 0.
 * @param value The byte to load.
 */
static inline void AvrIspProgrammerHvppLoad(uint8_t sharedPin, uint8_t xa, uint8_t bs1, uint8_t bs2, uint8_t value) {
    AvrIspProgrammerHvppSetXa1Bs2(sharedPin, xa >> 1, bs2);
    AvrIspProgrammerHvppIoXa0(xa & 0x01);
    AvrIspProgrammerHvppIoBs1(bs1);
    AvrIspProgrammerHvppIoDataWrite(value);
    AvrIspProgrammerDelayUs(1);
    AvrIspProgrammerHvppIoXtal1(1);
    AvrIspProgrammerDelayUs(1);
    AvrIspProgrammerHvppIoXtal1(0);
    AvrIspProgrammerDelayUs(1);
}

/**
 * Gives PAGEL a positive pulse to latch the loaded data in the page buffer (2545T, page 293, 28.7.4 "Programming the flash", step E).
 *
 * @param sharedPin 1: the device has BS1 and PAGEL on one pin (2543L, page 161, Table 71 "Pin Name Mapping").
 * @param bs1 The level of BS1.
 */
static inline void AvrIspProgrammerHvppLatch(uint8_t sharedPin, uint8_t bs1) {
    if (sharedPin) {
        AvrIspProgrammerHvppIoBs1(1);
        AvrIspProgrammerDelayUs(1);
        AvrIspProgrammerHvppIoBs1(0);
    } else {
        AvrIspProgrammerHvppIoBs1(bs1);
        AvrIspProgrammerDelayUs(1);
        AvrIspProgrammerHvppIoPagel(1);
        AvrIspProgrammerDelayUs(1);
        AvrIspProgrammerHvppIoPagel(0);
    }
    AvrIspProgrammerDelayUs(1);
}

/**
 * Gives ~WR a negative pulse to execute the loaded command (2545T, page 292, 28.7.3 "Chip erase").
 *
 * @param sharedPin 1: the device has XA1 and BS2 on one pin.
 * @param bs1 The level of BS1.
 * @param bs2 The level of BS2.
 * @param width100us The width of the pulse in units of 100 us. 0: 1 us.
 */
static inline void AvrIspProgrammerHvppWritePulse(uint8_t sharedPin, uint8_t bs1, uint8_t bs2, uint16_t width100us) {
    AvrIspProgrammerHvppSetXa1Bs2(sharedPin, 0, bs2);
    AvrIspProgrammerHvppIoBs1(bs1);
    AvrIspProgrammerDelayUs(1);
    AvrIspProgrammerHvppIoWr(0);
    AvrIspProgrammerDelayUs(1);
    for (; width100us > 0; width100us--) {
        AvrIspProgrammerDelayUs(100);
    }
    AvrIspProgrammerHvppIoWr(1);
    AvrIspProgrammerDelayUs(1);
}

/**
 * Reads the byte that the loaded command selects (2545T, page 297, 28.7.12 "Reading the fuse and lock bits").
 *
 * @param sharedPin 1: the device has XA1 and BS2 on one pin.
 * @param bs1 The level of BS1.
 * @param bs2 The level of BS2.
 */
static inline uint8_t AvrIspProgrammerHvppRead(uint8_t sharedPin, uint8_t bs1, uint8_t bs2) {
    AvrIspProgrammerHvppIoDataRelease();
    AvrIspProgrammerHvppSetXa1Bs2(sharedPin, 0, bs2);
    AvrIspProgrammerHvppIoBs1(bs1);
    AvrIspProgrammerDelayUs(1);
    AvrIspProgrammerHvppIoOe(0);
    AvrIspProgrammerDelayUs(2); // The data is valid after at most 1 us (8246B, page 203, Table 22-7 "Parallel Programming Characteristics").
    uint8_t value = AvrIspProgrammerHvppIoDataRead();
    AvrIspProgrammerHvppIoOe(1);
    AvrIspProgrammerDelayUs(1);
    return value;
}

#endif
