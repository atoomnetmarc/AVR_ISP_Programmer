/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Reads the signature of the device in the socket of a Yaafr board with high voltage programming. The green LED shows a known device, the red LED no known device. Does not change the target.
 *
 */

#include <AvrIspProgrammer/HighVoltage.h>

int main(void) {
    uint8_t signature[3];
    const AvrIspProgrammerHvDevice_t *device = AvrIspProgrammerHvDetect(signature);

    // The LEDs share their pins with signals of the target, so switch the target off first.
    AvrIspProgrammerHvExit();
    SetPin(&PORTC, device != NULL ? PIN_XA1_SDI : PIN_XA0_SII, 1);

    while (1) {
    }
}
