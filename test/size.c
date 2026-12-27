/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * A small program that uses the library, to check the size of the code.
 *
 */

#include <AvrIspProgrammer.h>

int main(void) {
    static uint8_t data[64];
    FuseBits_t fuseBits;
    const AvrIspProgrammerDevice_t *device = AvrIspProgrammerDetect();

    if (device != NULL && AvrIspProgrammerErase(device) && AvrIspProgrammerWriteFlash(device, 0, data, sizeof(data))) {
        AvrIspProgrammerReadFuseBits(&fuseBits);
        AvrIspProgrammerWriteFuseBits(&fuseBits);
    }

    AvrIspProgrammerDisableSerialProgramming();
}
