# AVR ISP Programmer

A library that programs AVR devices by bit-banging ISP (in-system programming). It does not depend on the architecture it runs on, and it is small enough for a small microcontroller.

The library can:

- erase the chip;
- read and write flash;
- read and write fuse bits and lock bits;
- read the signature and the calibration byte.

It can also rescue a device that does not answer to ISP, with [high voltage programming](#high-voltage-programming).

It reads and writes the EEPROM only with high voltage programming. A chip erase can erase the EEPROM too: see the EESAVE fuse in the datasheet of the target.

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

| Source     | ISP | High voltage |
| ---------- | --- | ------------ |
| ESP32-S2   | ☑️  |              |
| ATmega48   | ☑️  |              |
| ATmega328P |     | ☑️           |

Target devices:

| Chip                           | ISP | Style | High voltage |
| ------------------------------ | --- | ----- | ------------ |
| ATmega8535                     |     | P1    | ☑️           |
| ATmega164A                     |     | P1    | ☑️           |
| ATmega164PA                    |     | P1    | Expected     |
| ATmega16                       |     | P1    | Expected     |
| ATmega16A                      |     | P1    | ☑️           |
| ATmega32                       |     | P1    | Expected     |
| ATmega32A                      |     | P1    | ☑️           |
| ATmega324A                     |     | P1    | Expected     |
| ATmega324P                     |     | P1    | Expected     |
| ATmega324PA                    |     | P1    | ☑️           |
| ATmega644A                     |     | P1    | Expected     |
| ATmega644PA                    |     | P1    | ☑️           |
| ATmega1284                     |     | P1    | Expected     |
| ATmega1284P                    |     | P1    | ☑️           |
| ATmega8515                     |     | P1    | ☑️           |
| ATmega162                      |     | P1    | ☑️           |
| ATmega8                        |     | P1    | ☑️           |
| ATmega165P                     |     | P1    | Expected     |
| ATmega165A                     |     | P1    | Expected     |
| ATmega645P                     |     | P1    | Expected     |
| ATmega6450P                    |     | P1    | Expected     |
| ATmega169P                     |     | P1    | Expected     |
| ATmega169A                     |     | P1    | Expected     |
| ATmega649P                     |     | P1    | Expected     |
| ATmega6490P                    |     | P1    | Expected     |
| ATmega64                       |     | P1    | Expected     |
| ATmega128                      |     | P1    | Expected     |
| ATmega640                      |     | P1    | Expected     |
| ATmega1280                     |     | P1    | Expected     |
| ATmega1281                     |     | P1    | Expected     |
| ATmega2560                     |     | P1    | Expected     |
| ATmega2561                     |     | P1    | Expected     |
| AT90CAN32                      |     | P1    | Expected     |
| AT90CAN64                      |     | P1    | Expected     |
| AT90CAN128                     |     | P1    | Expected     |
| AT90USB1286                    |     | P1    | Expected     |
| AT90USB646                     |     | P1    | Expected     |
| ATmega32U6                     |     | P1    | Expected     |
| AT90USB162                     |     | P1    | Expected     |
| AT90USB82                      |     | P1    | Expected     |
| ATmega8U2                      |     | P1    | Expected     |
| ATmega16U2                     |     | P1    | Expected     |
| ATmega32U2                     |     | P1    | Expected     |
| ATmega16U4                     |     | P1    | Expected     |
| ATmega32U4                     |     | P1    | Expected     |
| ATmega163                      |     | P2    | ☑️           |
| ATmega161                      |     | P2    | ☑️           |
| ATmega323                      |     | P3    | ☑️           |
| AT90S4434                      |     | P4    | Expected     |
| AT90S8535                      |     | P4    | ☑️           |
| AT90S4414                      |     | P4    | ☑️           |
| AT90S8515                      |     | P4    | ☑️           |
| AT90S2333                      |     | P5    | ☑️           |
| AT90S4433                      |     | P5    | ☑️           |
| ATmega48                       | ☑️  | P6    | ☑️           |
| ATmega48P                      |     | P6    | ☑️           |
| ATmega48PA                     |     | P6    | ☑️           |
| ATmega88                       |     | P6    | Expected     |
| ATmega88P                      |     | P6    | Expected     |
| ATmega88PA                     |     | P6    | ☑️           |
| ATmega168                      |     | P6    | ☑️           |
| ATmega168P                     |     | P6    | Expected     |
| ATmega328                      |     | P6    | Expected     |
| ATmega328P                     |     | P6    | ☑️           |
| ATtiny48                       |     | P6    | ☑️           |
| ATtiny88                       |     | P6    | ☑️           |
| ATmega325                      |     | P6    | Expected     |
| ATmega3250                     |     | P6    | Expected     |
| ATmega645                      |     | P6    | Expected     |
| ATmega6450                     |     | P6    | Expected     |
| ATmega325P                     |     | P6    | Expected     |
| ATmega3250P                    |     | P6    | Expected     |
| ATmega329                      |     | P6    | Expected     |
| ATmega3290                     |     | P6    | Expected     |
| ATmega649                      |     | P6    | Expected     |
| ATmega6490                     |     | P6    | Expected     |
| ATmega329P                     |     | P6    | Expected     |
| ATmega3290P                    |     | P6    | Expected     |
| AT90PWM2                       |     | P6    | Expected     |
| AT90PWM2B                      |     | P6    | Expected     |
| AT90PWM216                     |     | P6    | Expected     |
| AT90PWM81                      |     | P6    | Expected     |
| AT90PWM161                     |     | P6    | Expected     |
| ATmega16M1                     |     | P6    | Expected     |
| ATmega32M1                     |     | P6    | Expected     |
| ATmega64M1                     |     | P6    | Expected     |
| ATmega32C1                     |     | P6    | Expected     |
| ATmega64C1                     |     | P6    | Expected     |
| ATmega48PB                     |     | P6    | Expected     |
| ATmega88PB                     |     | P6    | Expected     |
| ATmega168PB                    |     | P6    | Expected     |
| ATmega328PB                    |     | P6    | Expected     |
| ATmega324PB                    |     | P6    | Expected     |
| ATtiny828                      |     | P6    | Expected     |
| [AT90S1200](docs/AT90S1200.md) |     | P7    | ☑️           |
| AT90S2313                      |     | P7    | ☑️           |
| ATtiny2313                     |     | P8    | ☑️           |
| ATtiny2313A                    |     | P8    | ☑️           |
| ATtiny4313                     |     | P8    | ☑️           |
| ATtiny1634                     |     | P8    | Expected     |
| ATtiny26                       |     | P9    | ☑️           |
| ATtiny261A                     |     | P9    | ☑️           |
| ATtiny461                      |     | P9    | ☑️           |
| ATtiny461A                     |     | P9    | ☑️           |
| ATtiny861A                     |     | P9    | ☑️           |
| ATtiny43U                      |     | P9    | Expected     |
| ATtiny87                       |     | P9    | Expected     |
| ATtiny167                      |     | P9    | Expected     |
| ATmega103                      |     | P10   | Uncertain    |
| ATtiny24                       |     | S1    | Expected     |
| ATtiny24A                      |     | S1    | ☑️           |
| ATtiny44                       |     | S1    | Expected     |
| ATtiny84                       |     | S1    | Expected     |
| ATtiny441                      |     | S1    | Expected     |
| ATtiny841                      |     | S1    | Expected     |
| AT90S2323                      |     | S2    | ☑️           |
| AT90S2343                      |     | S2    | ☑️           |
| ATtiny22                       |     | S3    | Uncertain    |
| ATtiny12                       |     | S4    | ☑️           |
| ATtiny15                       |     | S5    | ☑️           |
| ATtiny13                       |     | S6    | ☑️           |
| ATtiny13A                      |     | S6    | ☑️           |
| ATtiny25                       |     | S6    | ☑️           |
| ATtiny45                       |     | S6    | ☑️           |
| ATtiny85                       |     | S6    | ☑️           |

The last column tells how sure high voltage programming is:

- ☑️: tested on hardware.
- Expected: the properties come from the datasheet, and the programming style is tested with another device.
- Uncertain: the properties come from the datasheet, but no device with this programming style is tested.

These are the programming styles:

| Style | Protocol              | 12 V               | Busy signal           | Flash                  | EEPROM | Fuse bits          |
| ----- | --------------------- | ------------------ | --------------------- | ---------------------- | ------ | ------------------ |
| P1    | HVPP                  | After clock pulses | Yes                   | Page                   | Page   | Separate           |
| P2    | HVPP                  | Directly after VCC | Yes                   | Page, separate latches | Byte   | Separate           |
| P3    | HVPP                  | Directly after VCC | Yes                   | Page                   | Byte   | Separate           |
| P4    | HVPP                  | Directly after VCC | No                    | Byte                   | Byte   | With the lock bits |
| P5    | HVPP                  | Directly after VCC | No                    | Byte                   | Byte   | Separate           |
| P6    | HVPP                  | Directly after VCC | Yes                   | Page                   | Page   | Separate           |
| P7    | HVPP, shared pins     | Directly after VCC | No                    | Byte                   | Byte   | With the lock bits |
| P8    | HVPP, shared pins     | Directly after VCC | Yes                   | Page                   | Page   | Separate           |
| P9    | HVPP, shared pins     | After clock pulses | Yes                   | Page                   | Page   | Separate           |
| P10   | HVPP                  | Directly after VCC | Only for the memories | Page, separate latches | Byte   | Separate           |
| S1    | HVSP                  | Directly after VCC | Yes                   | Page, separate latches | Page   | Separate           |
| S2    | HVSP                  | After clock pulses | No                    | Byte                   | Byte   | With the lock bits |
| S3    | HVSP                  | Directly after VCC | No                    | Byte                   | Byte   | With the lock bits |
| S4    | HVSP                  | After clock pulses | Yes                   | Byte                   | Byte   | Separate           |
| S5    | HVSP, 16 clock pulses | Directly after VCC | Yes                   | Byte                   | Byte   | Separate           |
| S6    | HVSP                  | Directly after VCC | Yes                   | Page                   | Page   | Separate           |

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

# High voltage programming

Wrong fuse bits can disable ISP, and high voltage programming can then restore them. It needs a board that puts 12 V on RESET and switches the supply voltage of the target. The library supports HVPP (parallel) and HVSP (serial).

`AvrIspProgrammerHvDetect` finds the protocol and the device. This example unlocks the target and writes the default fuse bits. A chip erase destroys the program in the target.

```c
#include <AvrIspProgrammer/HighVoltage.h>

/**
 * @returns 1 when the target has its default fuse bits, otherwise 0.
 */
uint8_t rescueTarget(void) {
    uint8_t ok = 0;
    uint8_t signature[3];
    const AvrIspProgrammerHvDevice_t *device = AvrIspProgrammerHvDetect(signature);

    if (device != NULL && (!AvrIspProgrammerHvIsLocked(device) || AvrIspProgrammerHvErase(device))) {
        ok = AvrIspProgrammerHvWriteFuseBits(device, device->fuses);
    }

    // Switch the target off.
    AvrIspProgrammerHvExit();
    return ok;
}
```

A chip erase is not always necessary. `AvrIspProgrammerHvRepairFuseBits` changes only the fuse bits that switch ISP off: RSTDISBL, DWEN and SPIEN. `AvrIspProgrammerHvIsIspOff` tells which of them is wrong, and `AvrIspProgrammerHvGetClock` gives the clock source. A target with an external clock source does not answer on ISP without that source.

`AvrIspProgrammerHvReadFlash` and `AvrIspProgrammerHvReadEeprom` read a byte. `AvrIspProgrammerHvWriteFlashPage` writes a page of `2 * device->flashPageWords` bytes, and `AvrIspProgrammerHvWriteEeprom` writes a byte. Both read back what they write. They need an erased memory and an unlocked target.

`AvrIspProgrammer.h` does not include these functions, so an ISP project does not need the extra pins. The file `AvrIspProgrammerImplementationSpecific.h` needs these functions, next to `AvrIspProgrammerDelayUs`:

| Function                                                                                                    | Task                                                                                                                    |
| ----------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| `void AvrIspProgrammerHvIoInit(void)`                                                                       | Make all signals outputs with a low level, also SDO and RDY/~BSY                                                        |
| `void AvrIspProgrammerHvIoVcc(uint8_t on)`                                                                  | Switch the supply voltage of the target                                                                                 |
| `void AvrIspProgrammerHvIoHighVoltage(uint8_t on)`                                                          | 1: 12 V on RESET. 0: 0 V on RESET                                                                                       |
| `void AvrIspProgrammerHvppIoXtal1(uint8_t level)`, and also `Oe`, `Wr`, `Bs1`, `Bs2`, `Pagel`, `Xa0`, `Xa1` | HVPP: set the level of the signal                                                                                       |
| `void AvrIspProgrammerHvppIoDataWrite(uint8_t value)`                                                       | HVPP: make DATA0 - DATA7 outputs, and set their levels                                                                  |
| `void AvrIspProgrammerHvppIoDataRelease(void)`                                                              | HVPP: make DATA0 - DATA7 inputs                                                                                         |
| `uint8_t AvrIspProgrammerHvppIoDataRead(void)`                                                              | HVPP: read DATA0 - DATA7                                                                                                |
| `void AvrIspProgrammerHvppIoRdyRelease(void)`                                                               | HVPP: make RDY/~BSY an input                                                                                            |
| `uint8_t AvrIspProgrammerHvppIoRdy(void)`                                                                   | HVPP: return 0 when RDY/~BSY is low, otherwise another value                                                            |
| `void AvrIspProgrammerHvspIoSci(uint8_t level)`, and also `Sii`, `Sdi`                                      | HVSP: set the level of the signal                                                                                       |
| `void AvrIspProgrammerHvspIoSci16(uint8_t level)`                                                           | HVSP: set the level of the clock pin of the ATtiny15, PB3. It is on another package pin than SCI of other 8-pin devices |
| `void AvrIspProgrammerHvspIoSdoRelease(void)`                                                               | HVSP: make SDO an input                                                                                                 |
| `uint8_t AvrIspProgrammerHvspIoSdo(void)`                                                                   | HVSP: return 0 when SDO is low, otherwise another value                                                                 |

Keep all other pins that select programming mode low, such as PA2:0 of the ATtiny24.

The [Yaafr example](examples/Yaafr) contains a complete implementation, for the [Yaafr](https://github.com/atoomnetmarc/yaafr) board. It detects the target and does not change it.

[`HighVoltageDevices.h`](include/AvrIspProgrammer/HighVoltageDevices.h) lists the 117 supported devices by programming style. The table in [Supported devices](#supported-devices) shows which devices are tested on hardware.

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

[`test/run.sh`](test/run.sh) runs the library on a PC with a simulated target and records the pins, one VCD file per scenario. For high voltage programming, it rescues each supported device, writes its flash and EEPROM, and records some of them. It fails when a recording differs from the file in [`test/reference/`](test/reference/), or when a function returns the wrong value. The test needs GCC.

The reference files show how the library behaves. They do not prove that the behavior is correct. After an intended change, run `test/run.sh --update` and check the differences.

[`test/avrdude.py`](test/avrdude.py) compares the instructions in the reference files, the signature, flash size and page size of each ISP device, and the signature, default fuse bits and memory sizes of each device for high voltage programming, with the installed avrdude. It needs Python and avrdude. avrdude is a second opinion, not a source: when the two differ, check the datasheet. The script does not check timing, address values or data values. avrdude has no pattern for the poll of the RDY/~BSY flag, so the script skips the polls.

[`test/size.sh`](test/size.sh) builds a small program with the compiler of the ATmega48 example, once with `-Og` and once with `-Os`. It fails when the program does not fit in the flash of an ATmega48. The test needs PlatformIO.

To check a reference file, open it in PulseView or decode it with `sigrok-cli`:

```
sigrok-cli -I vcd -i test/reference/ProgrammingSequence.vcd -P spi:clk=SCK:mosi=MOSI:miso=MISO,avr_isp -A avr_isp
```

The `avr_isp` decoder does not know all instructions. It shows a write of fuse bits or lock bits as "Chip erase", and a poll of the RDY/~BSY flag as "Unknown command". Some versions of the decoder also show program memory instructions as "Unknown command".

[![License](https://img.shields.io/badge/License-Apache%202.0-blue.svg)](https://opensource.org/licenses/Apache-2.0)
