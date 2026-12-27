/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * The supported target devices and their properties.
 *
 * Sources:
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 * - 0838H: Atmel AT90S1200 datasheet, revision 0838H (03/02).
 *
 */

#ifndef AvrIspProgrammer_Devices_h
#define AvrIspProgrammer_Devices_h

#include <stdint.h>

// Define one or more of these macros, for example in build_flags, to support only those devices. Without a choice, the library supports all devices.
#if !defined(AVR_ISP_PROGRAMMER_AT90S1200) && !defined(AVR_ISP_PROGRAMMER_ATMEGA48)
#define AVR_ISP_PROGRAMMER_AT90S1200
#define AVR_ISP_PROGRAMMER_ATMEGA48
#endif

// An AVR copies constants to RAM, so it keeps a list of devices in flash. One device stays a normal constant: the compiler then removes the code for other devices.
#if defined(__AVR__) && defined(AVR_ISP_PROGRAMMER_AT90S1200) + defined(AVR_ISP_PROGRAMMER_ATMEGA48) > 1
#include <avr/pgmspace.h>
#define AVR_ISP_PROGRAMMER_DEVICES_IN_FLASH
#endif

/**
 * The properties of a target device. The _PROPERTIES macros give the values in this order.
 */
typedef struct {
    char name[10];
    uint8_t signature[3];
    uint16_t flashSize;         // In bytes.
    uint16_t flashPageSize;     // In bytes. 0: the device writes the flash byte by byte.
    uint8_t flashByteDelayMs;   // Maximum time to write a flash byte. Only for devices without flash pages.
    uint8_t chipEraseDelayMs;   // 0: the device has a RDY/~BSY flag. Otherwise, wait this time and enable serial programming again.
    uint8_t lockHidesSignature; // 1: the device answers 0x00 0x01 0x02 instead of its signature when both lock bits are programmed.
} AvrIspProgrammerDevice_t;

#ifdef AVR_ISP_PROGRAMMER_AT90S1200
/**
 * Signature: 0838H, page 37, "Signature Bytes". Flash size: 0838H, page 37, "Programming the Flash and EEPROM". Delays at 3.2 V: 0838H, page 47, Tables 21 and 22. Hidden signature: 0838H, page 37, "Signature Bytes".
 */
#define AVR_ISP_PROGRAMMER_AT90S1200_PROPERTIES {"AT90S1200", {0x1E, 0x90, 0x01}, 1024, 0, 9, 18, 1}
static const AvrIspProgrammerDevice_t AvrIspProgrammerAt90s1200 = AVR_ISP_PROGRAMMER_AT90S1200_PROPERTIES;
#endif

#ifdef AVR_ISP_PROGRAMMER_ATMEGA48
/**
 * Signature: 2545T, page 288, Table 28-8 "Device ID". Flash size and page size: 2545T, page 289, Table 28-9 "No. of words in a page and no. of pages in the flash". The signature stays readable when the device is locked: 2545T, page 288, 28.3 "Signature bytes".
 */
#define AVR_ISP_PROGRAMMER_ATMEGA48_PROPERTIES {"ATmega48", {0x1E, 0x92, 0x05}, 4096, 64, 0, 0, 0}
static const AvrIspProgrammerDevice_t AvrIspProgrammerAtmega48 = AVR_ISP_PROGRAMMER_ATMEGA48_PROPERTIES;
#endif

/**
 * The devices that AvrIspProgrammerDetect() recognizes.
 */
static const AvrIspProgrammerDevice_t AvrIspProgrammerDevices[]
#ifdef AVR_ISP_PROGRAMMER_DEVICES_IN_FLASH
    PROGMEM
#endif
    = {
#ifdef AVR_ISP_PROGRAMMER_AT90S1200
        AVR_ISP_PROGRAMMER_AT90S1200_PROPERTIES,
#endif
#ifdef AVR_ISP_PROGRAMMER_ATMEGA48
        AVR_ISP_PROGRAMMER_ATMEGA48_PROPERTIES,
#endif
};

/**
 * Reads a device from the list.
 *
 * @param index The position in AvrIspProgrammerDevices.
 *
 * @returns The device. On an AVR, it is valid until the next call.
 */
static inline const AvrIspProgrammerDevice_t *AvrIspProgrammerGetDevice(uint8_t index) {
#ifdef AVR_ISP_PROGRAMMER_DEVICES_IN_FLASH
    static AvrIspProgrammerDevice_t device;
    memcpy_P(&device, &AvrIspProgrammerDevices[index], sizeof(device));
    return &device;
#else
    return &AvrIspProgrammerDevices[index];
#endif
}

#endif
