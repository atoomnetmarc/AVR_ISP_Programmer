/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Turns on the LED on PB0 when the target enters serial programming mode. Does not change the target.
 *
 */

#include <AvrIspProgrammer.h>

#define LED PB0

int main(void) {
    DDRB |= _BV(LED);

    if (AvrIspProgrammerEnableSerialProgramming()) {
        PORTB |= _BV(LED);
    }

    // Release reset, so that the target starts.
    AvrIspProgrammerDisableSerialProgramming();

    while (1) {
    }
}
