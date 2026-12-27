/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Example for an ATmega48 as programmer. PB2 drives RESET of the target.
 *
 * Sources:
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 *
 */

#ifndef AvrIspProgrammerImplementationSpecific_h
#define AvrIspProgrammerImplementationSpecific_h

#include <avr/io.h>
#include <stdint.h>
#include <util/delay.h> // Needs F_CPU, the clock of the programmer in Hz.

#define ISP_RESET PB2
#define ISP_MOSI  PB3
#define ISP_MISO  PB4
#define ISP_SCK   PB5

/**
 * Initializes all the ISP I/O pins. A DDRB bit of 1 makes the pin an output (2545T, page 72, 14.2.1 "Configuring the pin").
 */
static inline void AvrIspProgrammerIoInit(void) {
    DDRB |= _BV(ISP_RESET) | _BV(ISP_MOSI) | _BV(ISP_SCK);
    DDRB &= ~_BV(ISP_MISO);
}

static inline void AvrIspProgrammerIoResetHigh(void) {
    PORTB |= _BV(ISP_RESET);
}

static inline void AvrIspProgrammerIoResetLow(void) {
    PORTB &= ~_BV(ISP_RESET);
}

static inline void AvrIspProgrammerIoSckHigh(void) {
    PORTB |= _BV(ISP_SCK);
}

static inline void AvrIspProgrammerIoSckLow(void) {
    PORTB &= ~_BV(ISP_SCK);
}

static inline void AvrIspProgrammerIoMosiHigh(void) {
    PORTB |= _BV(ISP_MOSI);
}

static inline void AvrIspProgrammerIoMosiLow(void) {
    PORTB &= ~_BV(ISP_MOSI);
}

/**
 * @returns 0 when MISO is low, otherwise another value.
 */
static inline uint8_t AvrIspProgrammerIoMiso(void) {
    return PINB & _BV(ISP_MISO);
}

/**
 * Delay for at least the given number of microseconds.
 */
static inline __attribute__((always_inline)) void AvrIspProgrammerDelayUs(double us) {
    _delay_us(us); // Needs compiler optimization, for example -Os.
}

#endif
