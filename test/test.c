/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Calls the library functions, checks the values they return and records the pins, one VCD file per scenario.
 * Usage: test <output directory>
 *
 */

#include <AvrIspProgrammer.h>
#include <stdlib.h>
#include <string.h>

static const char *outputDirectory;

static void Begin(const char *name) {
    char path[4096];
    snprintf(path, sizeof(path), "%s/%s.vcd", outputDirectory, name);
    vcd = fopen(path, "w");
    if (vcd == NULL) {
        perror(path);
        exit(1);
    }

    pins[RESET] = pins[SCK] = pins[MOSI] = pins[MISO] = 0;
    timeUs = 0;
    ioInitialized = 0;
    targetFailedEnables = 0;
    targetBusyPolls = 2;
    targetAnswer = 0xC1;
    targetBitCount = 0;
    targetPollsLeft = 0;

    fputs("$timescale 1 us $end\n"
          "$scope module isp $end\n"
          "$var wire 1 R RESET $end\n"
          "$var wire 1 C SCK $end\n"
          "$var wire 1 O MOSI $end\n"
          "$var wire 1 I MISO $end\n"
          "$upscope $end\n"
          "$enddefinitions $end\n"
          "#0\n0R\n0C\n0O\n0I\n",
          vcd);

    // Idle time, so that a decoder sees the first rising edge of SCK.
    AvrIspProgrammerDelayUs(5);
}

static void End(void) {
    assert(fclose(vcd) == 0);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <output directory>\n", argv[0]);
        return 1;
    }
    outputDirectory = argv[1];

    Begin("EnableSerialProgramming");
    assert(AvrIspProgrammerEnableSerialProgramming() == 1);
    AvrIspProgrammerDisableSerialProgramming();
    End();

    Begin("EnableSerialProgramming-retry");
    targetFailedEnables = 1;
    assert(AvrIspProgrammerEnableSerialProgramming() == 1);
    End();

    Begin("EnableSerialProgramming-no-target");
    targetFailedEnables = UINT8_MAX;
    assert(AvrIspProgrammerEnableSerialProgramming() == 0);
    End();

    Begin("ChipErase");
    AvrIspProgrammerChipErase();
    End();

    Begin("LoadExtendedAddress");
    AvrIspProgrammerLoadExtendedAddress(0x01);
    End();

    Begin("LoadProgramMemoryPage");
    AvrIspProgrammerLoadProgramMemoryPage(0x0B46, 0x12);
    AvrIspProgrammerLoadProgramMemoryPage(0x0B47, 0x34);
    End();

    Begin("WriteMemoryPage");
    AvrIspProgrammerWriteMemoryPage(0x0B40);
    End();

    Begin("ReadProgramMemory");
    assert(AvrIspProgrammerReadProgramMemory(0x0B46) == 0xC1);
    assert(AvrIspProgrammerReadProgramMemory(0x0B47) == 0xC2);
    End();

    FuseBits_t fuseBits;
    Begin("ReadFuseBits");
    AvrIspProgrammerReadFuseBits(&fuseBits);
    assert(fuseBits.low == 0xC1 && fuseBits.high == 0xC2 && fuseBits.extended == 0xC3);
    End();

    Begin("WriteFuseBits");
    fuseBits = (FuseBits_t){.low = 0x62, .high = 0xDF, .extended = 0xF9};
    AvrIspProgrammerWriteFuseBits(&fuseBits);
    End();

    Begin("ReadLockBits");
    assert(AvrIspProgrammerReadLockBits() == 0xC1);
    End();

    Begin("WriteLockBits");
    AvrIspProgrammerWriteLockBits(0xFC);
    End();

    uint8_t signature[3];
    Begin("ReadSignature");
    AvrIspProgrammerReadSignature(signature);
    assert(memcmp(signature, targetSignature, sizeof(signature)) == 0);
    End();

    Begin("ReadCalibrationByte");
    assert(AvrIspProgrammerReadCalibrationByte() == 0xC1);
    End();

    Begin("ProgrammingSequence");
    assert(AvrIspProgrammerEnableSerialProgramming() == 1);
    AvrIspProgrammerReadSignature(signature);
    AvrIspProgrammerChipErase();
    for (uint8_t i = 0; i < 4; i++) {
        AvrIspProgrammerLoadProgramMemoryPage(i, 0x12 + i);
    }
    AvrIspProgrammerWriteMemoryPage(0);
    targetAnswer = 0x12;
    for (uint8_t i = 0; i < 4; i++) {
        assert(AvrIspProgrammerReadProgramMemory(i) == 0x12 + i);
    }
    AvrIspProgrammerWriteFuseBits(&fuseBits);
    AvrIspProgrammerWriteLockBits(0xFC);
    AvrIspProgrammerDisableSerialProgramming();
    End();
}
