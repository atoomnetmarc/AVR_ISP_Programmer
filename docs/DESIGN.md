# Design

The goal of the library is to program every Atmel AVR that has an SPI-based ISP interface. This document gives the design choices, and the differences between devices that the design must handle. [Supported devices](../README.md#supported-devices) lists the devices that the library supports.

## Choices

- **The user names or detects the device, and the library knows how to program it.** Page sizes, delays and special steps are not the concern of the user.
- **Properties of devices are data, not code.** The code looks at a property, such as the page size, and never at the name of a device. A device that behaves like a supported device then needs only data.
- **The user pays only for the chosen devices.** A list of all devices does not fit in the flash of a small microcontroller. With one device, the compiler removes the code for the other devices.
- **Device data does not fill the RAM.** On an AVR, a list of devices stays in flash.
- **Polling goes before a fixed delay.** A poll shows that the target is ready. The library uses a fixed delay only when the datasheet describes no poll.
- **ISP and high voltage programming have separate device lists.** They need different properties, and a project mostly uses one of them.
- **High voltage programming has one set of commands for two protocols.** HVPP and HVSP have the same five actions: load a command, an address or data, give a write pulse, and read. Only these actions know the protocol.
- **Functions for single instructions stay available.** The functions that take a device use them, and so can the user.

## Proof

Each kind of proof answers a different question:

| Proof                                                     | Question                                      |
| --------------------------------------------------------- | --------------------------------------------- |
| Datasheet, cited in the code                              | Is it correct according to the manufacturer?  |
| [`test/avrdude.py`](../test/avrdude.py)                   | Does an independent implementation agree?     |
| [`test/run.sh`](../test/run.sh)                           | Does the library still behave as it did?      |
| [`test/size.sh`](../test/size.sh)                         | Does it still fit in a small microcontroller? |
| ☑️ in [Supported devices](../README.md#supported-devices) | Does it work on a real device?                |

A device can be in the library without a ☑️. Only a test on a real device gives the ☑️.

## Differences between devices

The numbers come from avrdude 8.3, which knows 178 Atmel devices with ISP. They show which differences exist. They are not a source for the properties of a device: use the datasheet for those.

| Property                   | Differences                                                                                                                                                     |
| -------------------------- | --------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Signature                  | The 178 devices have 128 different signatures. Variants share one, such as the ATmega48 and the ATmega48A. avrdude has the same memory layout for each of them. |
| Flash writes               | 13 devices write byte by byte: the AT90S devices, ATtiny12, ATtiny15 and ATtiny22. The others write pages.                                                      |
| Flash size                 | 28 devices have 64 KB, 14 have 128 KB and 4 have 256 KB. In avrdude, only the devices with 256 KB use the extended address.                                     |
| Fuse bits                  | 4 devices have no instruction to write them: AT90S1200, AT90S2313, AT90S4414 and AT90S8515. The others have 1, 2 or 3 fuse bytes.                               |
| Fuse and lock instructions | Older devices use other instructions than the ATmega48. For the lock bits, the ATtiny26 and ATtiny261 families do too.                                          |

Pages and the RDY/~BSY flag do not always go together. These devices write pages, but their instruction set has no poll of the flag:

- ATmega8 (2486AA, page 233, Table 98)
- ATmega32 (2503Q, page 273, Table 115)
- ATmega161 (1228D, page 128, Table 48)
- ATmega163 (1142E, page 158, Table 61)
- ATmega8515 (2512K, page 196, Table 94)
- ATmega8535 (2502K, page 254, Table 109)
- ATtiny26 (1477K, page 124, Table 61)
