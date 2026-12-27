/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Prints the signature of the target every 2 seconds. Does not change the target.
 *
 */

#include <AvrIspProgrammer.h>

void setup() {
    Serial.begin(115200);
}

void loop() {
    if (AvrIspProgrammerEnableSerialProgramming()) {
        uint8_t signature[3];
        AvrIspProgrammerReadSignature(signature);
        Serial.printf("Signature: 0x%02X 0x%02X 0x%02X\r\n", signature[0], signature[1], signature[2]);
    } else {
        Serial.println("No target found.");
    }

    // Release reset, so that the target starts.
    AvrIspProgrammerDisableSerialProgramming();
    delay(2000);
}
