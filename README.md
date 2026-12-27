# AVR ISP Programmer

A library that programs AVR devices by bit-banging ISP (in-system programming). It does not depend on the architecture it runs on, and it is small enough for a small microcontroller.

The library can:

- erase the chip;
- read and write flash;
- read and write fuse bits and lock bits;
- read the signature and the calibration byte.

It cannot read or write the EEPROM. A chip erase can erase the EEPROM too: see the EESAVE fuse in the datasheet of the target.

# Quick start

To try the library first, wire and upload one of the [example projects](#implementation). They do not change the target.

To use the library in your own PlatformIO project:

1. Connect SCK, MOSI, MISO, RESET and GND to the target. See [Wiring](#wiring).
2. Add the library to `platformio.ini`:

   ```ini
   lib_deps = https://github.com/atoomnetmarc/AVR_ISP_Programmer.git
   ```

3. Copy `AvrIspProgrammerImplementationSpecific.h` from the example for your programmer to the `include` directory of your project. Change the pin numbers to match your wiring. See [Implementation](#implementation).
4. Read the signature to check the connection:

   ```c
   #include <AvrIspProgrammer.h>

   uint8_t signature[3];

   if (AvrIspProgrammerEnableSerialProgramming()) {
       AvrIspProgrammerReadSignature(signature);
       AvrIspProgrammerDisableSerialProgramming();
   }
   ```

5. Compare the signature with the datasheet of the target. When it matches, write the flash. See [Usage](#usage).

# Supported devices

The library works with the devices in these tables. Other devices are not tested.

Devices that program the target:

| Source   | Working? |
| -------- | -------- |
| ESP32-S2 | ☑️       |
| ATmega48 | ☑️       |

Target devices:

| Target   | Working? |
| -------- | -------- |
| ATmega48 | ☑️       |

# Wiring

Connect GND and these four signals between the programmer and the target. The datasheet of the target gives the pins, under "Serial downloading" or "Serial programming pin mapping".

| Signal | Direction   | Purpose                |
| ------ | ----------- | ---------------------- |
| SCK    | to target   | clock                  |
| MOSI   | to target   | data to the target     |
| MISO   | from target | data from the target   |
| RESET  | to target   | low during programming |

Use the same supply voltage on both sides, so that each side reads the signals of the other correctly.

# Implementation

The library does not know your pins. Write a file with the name `AvrIspProgrammerImplementationSpecific.h` in your own project, and put it in the include path. It contains these functions:

| Function                                  | Task                                                |
| ----------------------------------------- | --------------------------------------------------- |
| `void AvrIspProgrammerIoInit(void)`       | Make SCK, MOSI and RESET outputs, and MISO an input |
| `void AvrIspProgrammerIoResetHigh(void)`  | Set RESET high                                      |
| `void AvrIspProgrammerIoResetLow(void)`   | Set RESET low                                       |
| `void AvrIspProgrammerIoSckHigh(void)`    | Set SCK high                                        |
| `void AvrIspProgrammerIoSckLow(void)`     | Set SCK low                                         |
| `void AvrIspProgrammerIoMosiHigh(void)`   | Set MOSI high                                       |
| `void AvrIspProgrammerIoMosiLow(void)`    | Set MOSI low                                        |
| `uint8_t AvrIspProgrammerIoMiso(void)`    | Return 0 when MISO is low, otherwise another value  |
| `void AvrIspProgrammerDelayUs(double us)` | Wait for at least `us` microseconds                 |

The file must also define the macro `_BV(bit)` as `(1 << (bit))`, unless your platform already does. On an AVR, `avr/io.h` defines it. On an ESP32 with the Arduino framework, `Arduino.h` defines it.

These PlatformIO projects contain a complete implementation. Build one with `pio run` in its directory. They do not change the target.

- [ATmega48](examples/ATmega48): turns on an LED when the target enters serial programming mode.
- [ESP32-S2 with the Arduino framework](examples/ESP32-S2): prints the signature of the target.

# Usage

This example erases the target, writes the first flash page and verifies it. The signature and the page size, in bytes, are in the datasheet of the target.

```c
#include <AvrIspProgrammer.h>

/**
 * @returns 1 when the page is written and verified, otherwise 0.
 */
uint8_t programFirstPage(const uint8_t expectedSignature[3], const uint8_t *data, uint16_t pageSize) {
    if (!AvrIspProgrammerEnableSerialProgramming()) {
        return 0;
    }

    // Continue only when the target is the expected device.
    uint8_t ok = 1;
    uint8_t signature[3];
    AvrIspProgrammerReadSignature(signature);
    for (uint8_t i = 0; i < 3; i++) {
        if (signature[i] != expectedSignature[i]) {
            ok = 0;
        }
    }

    if (ok) {
        AvrIspProgrammerChipErase();

        for (uint16_t i = 0; i < pageSize; i++) {
            AvrIspProgrammerLoadProgramMemoryPage(i, data[i]);
        }
        AvrIspProgrammerWriteMemoryPage(0);

        for (uint16_t i = 0; i < pageSize; i++) {
            if (AvrIspProgrammerReadProgramMemory(i) != data[i]) {
                ok = 0;
            }
        }
    }

    // Release reset, so that the target starts.
    AvrIspProgrammerDisableSerialProgramming();
    return ok;
}
```

# Limitations

- **Target clock**: the target clock must be above 400 kHz. The library keeps SCK low and high for 5 us each, and the target needs more than 2 clock cycles (for example 2545T, page 298, 28.8 "Serial downloading").
- **Flash size**: addresses are 16-bit byte addresses, so the library reaches the first 64 KB of flash. `AvrIspProgrammerLoadExtendedAddress` selects a block of 128 KB, of which only the first 64 KB is reachable (8272E, page 314, 27.8.2 "Serial Programming Algorithm").
- **No timeout**: the library waits without end when the target stays busy or loses its connection while MISO is high.

# Sources

- 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
- 8272E: Atmel ATmega164A/PA/324A/PA/644A/PA/1284/P datasheet, revision 8272E (04/2013).

# Development

## Rules

- Base every hardware fact in documentation and code on a primary source: a datasheet, a reference manual, or a hardware test.
- Cite the source next to the fact: document number with revision, page, and section title.
- Use only Atmel-branded documents, not Microchip-branded revisions.
- List each cited document under "Sources" at the top of the source file.
- Mark a fact without a source as unverified. Do not design on undocumented behavior.
- Run `clang-format -i` on new or modified source files after editing.
- Run `prettier --write` on new or modified markdown files after editing.
- Run [`tools/bump-version.sh`](tools/bump-version.sh) on a code change commit.
- Run [`test/run.sh`](test/run.sh) after a change in `include/`.
- Run [`test/avrdude.py`](test/avrdude.py) after a change of the reference files.

## Regression test

[`test/run.sh`](test/run.sh) runs the library on a PC with a simulated target and records the pins, one VCD file per scenario. It fails when a recording differs from the file in [`test/reference/`](test/reference/), or when a function returns the wrong value. The test needs GCC.

The reference files show how the library behaves. They do not prove that the behavior is correct. After an intended change, run `test/run.sh --update` and check the differences.

[`test/avrdude.py`](test/avrdude.py) compares the instructions in the reference files with the instruction patterns of the installed avrdude. It needs Python and avrdude. avrdude is a second opinion, not a source: when the two differ, check the datasheet. The script does not check timing, address values or data values. avrdude has no pattern for the poll of the RDY/~BSY flag, so the script skips the polls.

To check a reference file, open it in PulseView or decode it with `sigrok-cli`:

```
sigrok-cli -I vcd -i test/reference/ProgrammingSequence.vcd -P spi:clk=SCK:mosi=MOSI:miso=MISO,avr_isp -A avr_isp
```

The `avr_isp` decoder does not know all instructions. It shows a write of fuse bits or lock bits as "Chip erase", and a poll of the RDY/~BSY flag as "Unknown command". Some versions of the decoder also show program memory instructions as "Unknown command".

[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://opensource.org/licenses/Apache-2.0)
