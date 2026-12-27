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
4. Detect the target to check the connection:

   ```c
   #include <AvrIspProgrammer.h>

   const AvrIspProgrammerDevice_t *device = AvrIspProgrammerDetect();

   // Here, device->name is the name of the target, or device is NULL when there is no known target.

   AvrIspProgrammerDisableSerialProgramming();
   ```

5. Write the flash. See [Usage](#usage).

# Supported devices

The library works with the devices that have a ☑️ in these tables. Other devices are not tested.

Devices that program the target:

| Source   | Working? |
| -------- | -------- |
| ESP32-S2 | ☑️       |
| ATmega48 | ☑️       |

Target devices:

| Target                         | Working? |
| ------------------------------ | -------- |
| ATmega48                       | ☑️       |
| [AT90S1200](docs/AT90S1200.md) |          |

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

This example detects the target, erases it, and writes and verifies the flash:

```c
#include <AvrIspProgrammer.h>

/**
 * @returns 1 when the flash is written and verified, otherwise 0.
 */
uint8_t programTarget(const uint8_t *data, uint16_t size) {
    uint8_t ok = 0;
    const AvrIspProgrammerDevice_t *device = AvrIspProgrammerDetect();

    if (device != NULL) {
        ok = AvrIspProgrammerErase(device) && AvrIspProgrammerWriteFlash(device, 0, data, size);
    }

    // Release reset, so that the target starts.
    AvrIspProgrammerDisableSerialProgramming();
    return ok;
}
```

To find out which device `AvrIspProgrammerDetect` returns, compare `device->signature` or `device->name`. The pointer is never equal to `&AvrIspProgrammerAtmega48`.

When you know the target in advance, name it. The library then refuses other devices:

```c
const AvrIspProgrammerDevice_t *device = &AvrIspProgrammerAtmega48;

if (AvrIspProgrammerEnable(device)) {
    ok = AvrIspProgrammerErase(device) && AvrIspProgrammerWriteFlash(device, 0, data, size);
}
```

To save flash, choose the devices to support in `platformio.ini`. Without a choice, the library supports all devices.

```ini
build_flags =
  -D AVR_ISP_PROGRAMMER_AT90S1200
  -D AVR_ISP_PROGRAMMER_ATMEGA48
```

[`Devices.h`](include/AvrIspProgrammer/Devices.h) contains the devices, and [`Target.h`](include/AvrIspProgrammer/Target.h) the functions of these examples. The other headers in [`include/AvrIspProgrammer/`](include/AvrIspProgrammer/) contain functions for single instructions, such as reading fuse bits.

# Limitations

- **Target clock**: must be above 400 kHz, or 800 kHz for the [AT90S1200](docs/AT90S1200.md).
- **Flash size**: only the first 64 KB of each 128 KB block is reachable.
- **No timeout**: the library waits without end when the target stays busy or loses its connection while MISO is high.

# Development

[Design](docs/DESIGN.md) gives the design choices and the differences between AVR devices.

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
- Run [`test/size.sh`](test/size.sh) after a change in `include/`.
- Run [`test/avrdude.py`](test/avrdude.py) after a change of the reference files or the devices.

## Regression test

[`test/run.sh`](test/run.sh) runs the library on a PC with a simulated target and records the pins, one VCD file per scenario. It fails when a recording differs from the file in [`test/reference/`](test/reference/), or when a function returns the wrong value. The test needs GCC.

The reference files show how the library behaves. They do not prove that the behavior is correct. After an intended change, run `test/run.sh --update` and check the differences.

[`test/avrdude.py`](test/avrdude.py) compares the instructions in the reference files, and the signature, flash size and page size of each device, with the installed avrdude. It needs Python and avrdude. avrdude is a second opinion, not a source: when the two differ, check the datasheet. The script does not check timing, address values or data values. avrdude has no pattern for the poll of the RDY/~BSY flag, so the script skips the polls.

[`test/size.sh`](test/size.sh) builds a small program with the compiler of the ATmega48 example, once with `-Og` and once with `-Os`. It fails when the program does not fit in the flash of an ATmega48. The test needs PlatformIO.

To check a reference file, open it in PulseView or decode it with `sigrok-cli`:

```
sigrok-cli -I vcd -i test/reference/ProgrammingSequence.vcd -P spi:clk=SCK:mosi=MOSI:miso=MISO,avr_isp -A avr_isp
```

The `avr_isp` decoder does not know all instructions. It shows a write of fuse bits or lock bits as "Chip erase", and a poll of the RDY/~BSY flag as "Unknown command". Some versions of the decoder also show program memory instructions as "Unknown command".

[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://opensource.org/licenses/Apache-2.0)
