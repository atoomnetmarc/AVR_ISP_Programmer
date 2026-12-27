/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Example for an ESP32-S2 as programmer, with the Arduino framework. The numbers are GPIO numbers. Change them to match your wiring.
 *
 */

#ifndef AvrIspProgrammerImplementationSpecific_h
#define AvrIspProgrammerImplementationSpecific_h

#include <Arduino.h>

#define ISP_RESET 5
#define ISP_SCK   7
#define ISP_MISO  9
#define ISP_MOSI  11

/**
 * Initializes all the ISP I/O pins.
 */
static inline void AvrIspProgrammerIoInit(void) {
    pinMode(ISP_RESET, OUTPUT);
    pinMode(ISP_SCK, OUTPUT);
    pinMode(ISP_MOSI, OUTPUT);
    pinMode(ISP_MISO, INPUT);
}

static inline void AvrIspProgrammerIoResetHigh(void) {
    digitalWrite(ISP_RESET, HIGH);
}

static inline void AvrIspProgrammerIoResetLow(void) {
    digitalWrite(ISP_RESET, LOW);
}

static inline void AvrIspProgrammerIoSckHigh(void) {
    digitalWrite(ISP_SCK, HIGH);
}

static inline void AvrIspProgrammerIoSckLow(void) {
    digitalWrite(ISP_SCK, LOW);
}

static inline void AvrIspProgrammerIoMosiHigh(void) {
    digitalWrite(ISP_MOSI, HIGH);
}

static inline void AvrIspProgrammerIoMosiLow(void) {
    digitalWrite(ISP_MOSI, LOW);
}

/**
 * @returns 0 when MISO is low, otherwise another value.
 */
static inline uint8_t AvrIspProgrammerIoMiso(void) {
    return digitalRead(ISP_MISO);
}

/**
 * Delay for at least the given number of microseconds. The library uses whole microseconds only.
 */
static inline void AvrIspProgrammerDelayUs(double us) {
    // delayMicroseconds() counts the current, partly elapsed microsecond as a whole one, so add 1.
    delayMicroseconds((uint32_t)us + 1);
}

#endif
