/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * The devices for high voltage programming and their properties.
 *
 * Sources:
 * - 0838H: Atmel AT90S1200 datasheet, revision 0838H (03/02).
 * - 0839I: Atmel AT90S2313 datasheet, revision 0839I (06/02).
 * - 0841E: Atmel AT90S4414/8515 datasheet, revision 0841E (04/99).
 * - 0841G: Atmel AT90S8515 datasheet, revision 0841G (09/01).
 * - 0945I: Atmel ATmega103 datasheet, revision 0945I (02/07).
 * - 1004D: Atmel AT90S2323/2343 datasheet, revision 1004D (09/01).
 * - 1006F: Atmel ATtiny11/12 datasheet, revision 1006F (06/07).
 * - 1041E: Atmel AT90S4434/8535 datasheet, revision 1041E (04/99).
 * - 1041H: Atmel AT90S8535 datasheet, revision 1041H (11/01).
 * - 1042D: Atmel AT90S2333/4433 datasheet, revision 1042D (04/99).
 * - 1042H: Atmel AT90S4433 datasheet, revision 1042H (04/03).
 * - 1142E: Atmel ATmega163 datasheet, revision 1142E (02/03).
 * - 1187H: Atmel ATtiny15L datasheet, revision 1187H (09/07).
 * - 1228D: Atmel ATmega161 datasheet, revision 1228D (02/07).
 * - 1273B: Atmel ATtiny22L datasheet, revision 1273B (02/00).
 * - 1457G: Atmel ATmega323 datasheet, revision 1457G (09/03).
 * - 1477K: Atmel ATtiny26 datasheet, revision 1477K (08/10).
 * - 2466T: Atmel ATmega16 datasheet, revision 2466T (07/10).
 * - 2467X: Atmel ATmega128 datasheet, revision 2467X (06/11).
 * - 2486AA: Atmel ATmega8 datasheet, revision 2486AA (02/2013).
 * - 2490R: Atmel ATmega64 datasheet, revision 2490R (02/2013).
 * - 2502K: Atmel ATmega8535 datasheet, revision 2502K (10/06).
 * - 2503Q: Atmel ATmega32 datasheet, revision 2503Q (02/11).
 * - 2512K: Atmel ATmega8515 datasheet, revision 2512K (01/10).
 * - 2513L: Atmel ATmega162 datasheet, revision 2513L (03/2013).
 * - 2535J: Atmel ATtiny13 datasheet, revision 2535J (08/10).
 * - 2543L: Atmel ATtiny2313 datasheet, revision 2543L (08/10).
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 * - 2549Q: Atmel ATmega640/1280/1281/2560/2561 datasheet, revision 2549Q (02/2014).
 * - 2552K: Atmel ATmega329/3290/649/6490 datasheet, revision 2552K (04/11).
 * - 2570N: Atmel ATmega325/3250/645/6450 datasheet, revision 2570N (05/11).
 * - 2586Q: Atmel ATtiny25/45/85 datasheet, revision 2586Q (08/2013).
 * - 2588F: Atmel ATtiny261/461/861 datasheet, revision 2588F (06/2013).
 * - 4317K: Atmel AT90PWM2/3/2B/3B datasheet, revision 4317K (03/2013).
 * - 4378C: Atmel AT90PWM1 datasheet, revision 4378C (09/08).
 * - 7593J: Atmel ATmega32U6/AT90USB64/128 datasheet, revision 7593J (03/09).
 * - 7593L: Atmel AT90USB64/128 datasheet, revision 7593L (09/12).
 * - 7647O: Atmel ATmega16M1/32M1/64M1/32C1/64C1 datasheet, revision 7647O (01/15).
 * - 7679H: Atmel AT90CAN32/64/128 datasheet, revision 7679H (08/08).
 * - 7707F: Atmel AT90USB82/162 datasheet, revision 7707F (11/10).
 * - 7710H: Atmel AT90PWM216/316 datasheet, revision 7710H (07/2013).
 * - 7734Q: Atmel AT90PWM81/161 datasheet, revision 7734Q (02/12).
 * - 7766J: Atmel ATmega16U4/32U4 datasheet, revision 7766J (04/2016).
 * - 7799D: Atmel ATmega8U2/16U2/32U2 datasheet, revision 7799D (11/10).
 * - 8006H: Atmel ATtiny24/44/84 datasheet, revision 8006H (10/09).
 * - 8008H: Atmel ATtiny48/88 datasheet, revision 8008H (04/11).
 * - 8018P: Atmel ATmega169P datasheet, revision 8018P (08/10).
 * - 8019K: Atmel ATmega165P datasheet, revision 8019K (11/10).
 * - 8021H: Atmel ATmega329P/3290P datasheet, revision 8021H (07/2015).
 * - 8023F: Atmel ATmega325P/3250P datasheet, revision 8023F (07/09).
 * - 8025M: Atmel ATmega48P/88P/168P datasheet, revision 8025M (06/11).
 * - 8048C: Atmel ATtiny43U datasheet, revision 8048C (02/12).
 * - 8197C: Atmel ATtiny261A/461A/861A datasheet, revision 8197C (05/11).
 * - 8246B: Atmel ATtiny2313A/4313 datasheet, revision 8246B (09/11).
 * - 8265D: Atmel ATtiny87/167 datasheet, revision 8265D (01/2014).
 * - 8271G: Atmel ATmega48A/PA/88A/PA/168A/PA/328/P datasheet, revision 8271G (02/2013).
 * - 8272G: Atmel ATmega164A/PA/324A/PA/644A/PA/1284/P datasheet, revision 8272G (01/2015).
 * - 8284F: Atmel ATmega169A/PA/329A/PA/3290A/PA/649A/P/6490A/P datasheet, revision 8284F (07/2014).
 * - 8285F: Atmel ATmega165A/PA/325A/PA/3250A/PA/645A/P/6450A/P datasheet, revision 8285F (08/2014).
 * - 8303H: Atmel ATtiny1634 datasheet, revision 8303H (02/2014).
 * - 8371A: Atmel ATtiny828 datasheet, revision 8371A (08/12).
 * - 8495H: Atmel ATtiny441/841 datasheet, revision 8495H (05/2014).
 * - 42176F: Atmel ATmega48PB/88PB/168PB datasheet, revision 42176F (02/2016).
 * - 42397C: Atmel ATmega328PB datasheet, revision 42397C (10/2015).
 * - 42546C: Atmel ATmega324PB datasheet, revision 42546C (10/2016).
 * - DS40001906B: Microchip ATmega328PB datasheet, revision B (01/2018).
 * - DS40002071A: Microchip ATmega164P/324P/644P datasheet, revision A (10/2018).
 *
 */

#ifndef AvrIspProgrammer_HighVoltageDevices_h
#define AvrIspProgrammer_HighVoltageDevices_h

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef __AVR__
#include <avr/pgmspace.h>
#endif

/**
 * The protocol, and the differences in the connection between devices.
 */
typedef enum {
    AVR_ISP_PROGRAMMER_HVPP,
    AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, // XA1 and BS2 are one pin, and so are BS1 and PAGEL (2543L, page 161, Table 71 "Pin Name Mapping"). The AT90S1200 and the AT90S2313 have no BS2. They ignore its level.
    AVR_ISP_PROGRAMMER_HVSP,
    AVR_ISP_PROGRAMMER_HVSP_16_CLOCKS, // 16 clock pulses for each bit (1187H, page 56, "High-voltage Serial Programming Algorithm").
    AVR_ISP_PROGRAMMER_HV_INTERFACE_COUNT,
} AvrIspProgrammerHvInterface_t;

/**
 * The ways to enter programming mode.
 */
typedef enum {
    AVR_ISP_PROGRAMMER_HV_ENTER_FAST,         // 12 V follows 20 - 60 us after VCC (2545T, page 291, 28.7.1 "Enter programming mode").
    AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS,       // At least 100 us and clock pulses between VCC and 12 V (2486AA, page 221, "Enter Programming Mode").
    AVR_ISP_PROGRAMMER_HV_ENTER_SIMULTANEOUS, // VCC and 12 V at the same time, for a device with a disabled RESET pin or an unsuitable clock source (2486AA, page 221, "Enter Programming Mode").
    AVR_ISP_PROGRAMMER_HV_ENTER_COUNT,
} AvrIspProgrammerHvEntry_t;

/**
 * The fuse bits that can switch ISP off.
 */
typedef enum {
    AVR_ISP_PROGRAMMER_HV_RSTDISBL, // Programmed: RESET is an I/O pin.
    AVR_ISP_PROGRAMMER_HV_DWEN,     // Programmed: RESET is the debugWIRE pin.
    AVR_ISP_PROGRAMMER_HV_SPIEN,    // Unprogrammed: ISP is off.
    AVR_ISP_PROGRAMMER_HV_ISP_FUSE_COUNT,
} AvrIspProgrammerHvIspFuse_t;

#define AVR_ISP_PROGRAMMER_HV_NO_FUSE 0xFF // The device does not have this fuse bit.

/**
 * The clock sources.
 */
typedef enum {
    AVR_ISP_PROGRAMMER_HV_CLOCK_INTERNAL = 'I', // An internal oscillator of 1 MHz or more.
    AVR_ISP_PROGRAMMER_HV_CLOCK_SLOW = 'S',     // An internal oscillator of 512 kHz or less.
    AVR_ISP_PROGRAMMER_HV_CLOCK_EXTERNAL = 'E', // A clock signal on XTAL1.
    AVR_ISP_PROGRAMMER_HV_CLOCK_CRYSTAL = 'C',  // A crystal or a ceramic resonator.
    AVR_ISP_PROGRAMMER_HV_CLOCK_WATCH = 'W',    // A low-frequency crystal of 32.768 kHz.
    AVR_ISP_PROGRAMMER_HV_CLOCK_RC = 'R',       // An external resistor and capacitor.
    AVR_ISP_PROGRAMMER_HV_CLOCK_RESERVED = '-',
} AvrIspProgrammerHvClock_t;

// The clock source for each value of bits 3..0 of the low fuse byte. A device with fewer CKSEL bits has repeated values.
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL  "CCCCCCCCCCCCCCCC" // No internal oscillator, for example 0841G, page 6, "Crystal Oscillator".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_INTERNAL "IIIIIIIIIIIIIIII" // 1273B, page 3, "Clock Source"; 1187H, page 24, "Tuneable Internal RC Oscillator".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90S1200       "ICICICICICICICIC" // RCEN is bit 0 (0838H, page 37, "Fuse Bits").
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90S2343       "IEIEIEIEIEIEIEIE" // RCEN is bit 0 (1004D, page 5, "External Clock", and page 37, "Fuse Bits in AT90S/LS2343").
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA163       "EEIIIRRRWWCCCCCC" // 1142E, page 5, Table 1; 1457G, page 6, Table 1; 1006F, page 10, Table 3 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8         "EIIIIRRRRWCCCCCC" // 2486AA, page 26, Table 2; 2466T, page 25, Table 2; 2467X, page 36, Table 6; 2490R, page 38, Table 6; 2503Q, page 25, Table 2; 2512K, page 35, Table 5; 2502K, page 25, Table 2; 1477K, page 25, Table 3 "Device Clocking Options Select". On the ATtiny26, 0001 is the internal oscillator or the PLL.
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA162       "E-I-WWWWCCCCCCCC" // 2513L, page 36, Table 5; 7679H, page 38, Table 5-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169       "E-I---WWCCCCCCCC" // 8018P, page 31, Table 8-1; 8019K, page 27, Table 7-1; 2552K, page 27, Table 8-1; 2570N, page 27, Table 9-1; 8021H, page 28, Table 8-1; 8023F, page 30, Table 8-1; 8284F, page 31, Table 9-1; 8285F, page 29, Table 9-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48        "E-ISWWCCCCCCCCCC" // 2545T, page 28, Table 9-1; 2549Q, page 40, Table 10-1; 8025M, page 28, Table 9-1; 8271G, page 27, Table 9-1; 8272G, page 31, Table 9-1; DS40002071A, page 37, Table 6-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2        "E-II----CCCCCCCC" // 4317K, page 31, Table 7-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2B       "EEIICC--CCCCCCCC" // 4317K, page 31, Table 7-2; 4378C, page 28, Table 7-1; 7710H, page 26, Table 6-1; 7647O, page 26, Table 5-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM81       "EIISCEICCCCCCCCC" // 7734Q, page 28, Table 5-1 "Device clocking options select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB1286     "E-I-WW--CCCCCCCC" // 7593L, page 41, Table 7-1; 7593J, page 40, Table 6-1; 7766J, page 28, Table 6-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB162      "E-I-----CCCCCCCC" // 7707F, page 29, Table 6-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8U2       "E-I---CCCCCCCCCC" // 7799D, page 29, Table 8-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48PB      "E-ISWW--CCCCCCCC" // 42176F, page 49, Table 14-1; 42397C, page 43, Table 12-1; 42546C, page 42, Table 10-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY828       "EEISEEISEEISEEIS" // CKSEL1..0 (8371A, page 28, Table 6 "CKSEL Fuse Bits and Device Clocking Options").
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY1634      "E-I-S---CCCCCCCC" // 8303H, page 30, Table 6-3 "Device Clocking Options".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY43U       "E-IS------------" // 8048C, page 24, Table 6-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY87        "E-ISWWWWCCCCCCCC" // 8265D, page 25, Table 4-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY48        "E-ISE-ISE-ISE-IS" // CKSEL1..0 (8008H, page 29, Table 6-1 "Device Clocking Options").
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY13        "EIISEIISEIISEIIS" // CKSEL1..0 (2535J, page 24, Table 6-1 "Device Clocking Options Select").
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY2313      "E-I-I-S-CCCCCCCC" // 2543L, page 23, Table 2; 8246B, page 27, Table 6-1 "Device Clocking Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY24        "E-I-S-W-CCCCCCCC" // 8006H, page 25, Table 6-1; 8495H, page 26, Table 6-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY25        "EIIIS-W-CCCCCCCC" // 2586Q, page 25, Table 6-1 "Device Clocking Options Select".
#define AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY261       "EIISWWWWCCCCCCCC" // 8197C, page 25, Table 6-1; 2588F, page 25, Table 6-1 "Device Clocking Options Select".

/**
 * The properties of a device. The fuse bytes have the order low, high, extended.
 */
typedef struct {
    char name[12];
    uint8_t signature[3];
    AvrIspProgrammerHvInterface_t interface;
    AvrIspProgrammerHvEntry_t entry;
    uint8_t timedPulses;                                    // 0: the device has a busy signal. Otherwise it has no busy signal for a chip erase and for fuse bits, and this is the width of the pulse for a chip erase, in units of 10 ms.
    uint8_t fusesInLockByte;                                // 1: the fuse bits and the lock bits are read as one byte.
    uint8_t fuses[3];                                       // The factory default. A bit that is not a fuse is 1.
    uint8_t fuseMask[3];                                    // The bits that are a fuse. 0: the device does not have this byte.
    uint8_t lockMask;                                       // The bits that are a lock bit.
    uint8_t fuseLockMask;                                   // Lock bits 1 and 2. When one of them is programmed, the fuse bits do not change.
    uint8_t ispFuses[AVR_ISP_PROGRAMMER_HV_ISP_FUSE_COUNT]; // The positions of RSTDISBL, DWEN and SPIEN: the bit number, plus 8 for the high byte or 16 for the extended byte.
    char clocks[17];                                        // The clock source for each value of bits 3..0 of the low fuse byte.
    uint16_t flashKilobytes;
    uint8_t flashPageWords; // 1: the device writes its flash byte by byte.
    uint8_t latchesBytes;   // 1: the flash page buffer latches the low byte and the high byte separately.
    uint16_t eepromSize;    // In bytes.
    uint8_t eepromPageSize; // In bytes. 1: the device has no EEPROM page buffer.
} AvrIspProgrammerHvDevice_t;

/**
 * The devices that AvrIspProgrammerHvDetect() recognizes. The comments give the pages of the datasheet. The devices are grouped by programming style: the same values for interface, entry, timedPulses and fusesInLockByte, and the same way to write the flash and the EEPROM.
 */
static const AvrIspProgrammerHvDevice_t AvrIspProgrammerHvDevices[]
#ifdef __AVR__
    PROGMEM
#endif
    = {
        // Style P1.
        // 2502K: signature page 239, fuse bits pages 238 and 239, lock bits page 237, memory sizes page 241.
        {"ATmega8535", {0x1E, 0x93, 0x08}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0xE1, 0xD9, 0xFF}, {0xFF, 0xFF, 0x00}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8, 8, 32, 0, 512, 4},
        // 8272G: signature page 290, fuse bits pages 288 and 289, lock bits page 287, memory sizes pages 290 and 291.
        {"ATmega164A", {0x1E, 0x94, 0x0F}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 16, 64, 0, 512, 4},
        // 8272G: signature page 290, fuse bits pages 288 and 289, lock bits page 287, memory sizes pages 290 and 291.
        {"ATmega164PA", {0x1E, 0x94, 0x0A}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 16, 64, 0, 512, 4},
        // 2466T: signature page 261, fuse bits pages 260 and 261, lock bits page 259, memory sizes page 262.
        {"ATmega16", {0x1E, 0x94, 0x03}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0xE1, 0x99, 0xFF}, {0xFF, 0xFF, 0x00}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8, 16, 64, 0, 512, 4},
        // 2503Q: signature page 258, fuse bits pages 257 and 258, lock bits page 256, memory sizes pages 258 and 259.
        {"ATmega32", {0x1E, 0x95, 0x02}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0xE1, 0x99, 0xFF}, {0xFF, 0xFF, 0x00}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8, 32, 64, 0, 1024, 4},
        // 8272G: signature page 290, fuse bits pages 288 and 289, lock bits page 287, memory sizes pages 290 and 291.
        {"ATmega324A", {0x1E, 0x95, 0x15}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 32, 64, 0, 1024, 4},
        // DS40002071A: signature page 295, fuse bits pages 293 and 294, lock bits page 292, memory sizes pages 368 and 369.
        {"ATmega324P", {0x1E, 0x95, 0x08}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 32, 64, 0, 1024, 4},
        // 8272G: signature page 290, fuse bits pages 288 and 289, lock bits page 287, memory sizes pages 290 and 291.
        {"ATmega324PA", {0x1E, 0x95, 0x11}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 32, 64, 0, 1024, 4},
        // 8272G: signature page 290, fuse bits pages 288 and 289, lock bits page 287, memory sizes pages 290 and 291.
        {"ATmega644A", {0x1E, 0x96, 0x09}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 64, 128, 0, 2048, 8},
        // 8272G: signature page 290, fuse bits pages 288 and 289, lock bits page 287, memory sizes pages 290 and 291.
        {"ATmega644PA", {0x1E, 0x96, 0x0A}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 64, 128, 0, 2048, 8},
        // 8272G: signature page 290, fuse bits pages 288 and 289, lock bits page 287, memory sizes pages 290 and 291.
        {"ATmega1284", {0x1E, 0x97, 0x06}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 128, 128, 0, 4096, 8},
        // 8272G: signature page 290, fuse bits pages 288 and 289, lock bits page 287, memory sizes pages 290 and 291.
        {"ATmega1284P", {0x1E, 0x97, 0x05}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 128, 128, 0, 4096, 8},
        // 2512K: signature page 181, fuse bits pages 180, 181 and 188, lock bits pages 179, 180 and 189, memory sizes page 183.
        {"ATmega8515", {0x1E, 0x93, 0x06}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0xE1, 0xD9, 0xFF}, {0xFF, 0xFF, 0x00}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8, 8, 32, 0, 512, 4},
        // 2513L: signature page 234, fuse bits pages 232, 233, 240 and 241, lock bits pages 231 and 242, memory sizes page 236.
        {"ATmega162", {0x1E, 0x94, 0x04}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x1E}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA162, 16, 64, 0, 512, 4},
        // 2486AA: signature page 218, fuse bits pages 216, 217, 225 and 226, lock bits pages 215, 216 and 226, memory sizes page 218.
        {"ATmega8", {0x1E, 0x93, 0x07}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0xE1, 0xD9, 0xFF}, {0xFF, 0xFF, 0x00}, 0x3F, 0x03, {15, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8, 8, 32, 0, 512, 4},
        // 8019K: signature page 269, fuse bits pages 267 and 268, lock bits page 266, memory sizes page 269. The ATmega165 and the ATmega165PA have the same signature.
        {"ATmega165P", {0x1E, 0x94, 0x07}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 16, 64, 0, 512, 4},
        // 8285F: signature page 264, fuse bits pages 262 and 263, lock bits page 261, memory sizes page 264.
        {"ATmega165A", {0x1E, 0x94, 0x10}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 16, 64, 0, 512, 4},
        // 8285F: signature page 264, fuse bits pages 262 and 263, lock bits page 261, memory sizes pages 7 and 258. The EEPROM page size is that of the ATmega645 (2570N, page 270).
        {"ATmega645P", {0x1E, 0x96, 0x0D}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 64, 128, 0, 2048, 8},
        // 8285F: signature page 264, fuse bits pages 262 and 263, lock bits page 261, memory sizes pages 7 and 258. The EEPROM page size is that of the ATmega6450 (2570N, page 270).
        {"ATmega6450P", {0x1E, 0x96, 0x0E}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 64, 128, 0, 2048, 8},
        // 8018P: signature page 299, fuse bits pages 297 and 298, lock bits page 296, memory sizes page 299. The ATmega169 and the ATmega169PA have the same signature.
        {"ATmega169P", {0x1E, 0x94, 0x05}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 16, 64, 0, 512, 4},
        // 8284F: signature page 294, fuse bits pages 292 and 293, lock bits page 291, memory sizes pages 8 and 288. The EEPROM page size is that of the ATmega169P (8018P, page 299).
        {"ATmega169A", {0x1E, 0x94, 0x11}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 16, 64, 0, 512, 4},
        // 8284F: signature page 294, fuse bits pages 292 and 293, lock bits page 291, memory sizes page 8. The page sizes are those of the ATmega649 (2552K, page 298). The table on page 294 has only a device with 32 KB.
        {"ATmega649P", {0x1E, 0x96, 0x0B}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 64, 128, 0, 2048, 8},
        // 8284F: signature page 294, fuse bits pages 292 and 293, lock bits page 291, memory sizes page 8. The page sizes are those of the ATmega6490 (2552K, page 298). The table on page 294 has only a device with 32 KB.
        {"ATmega6490P", {0x1E, 0x96, 0x0C}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 64, 128, 0, 2048, 8},
        // 2490R: signature page 293, fuse bits pages 291 and 292, lock bits page 290, memory sizes page 296. The ATmega64A has the same signature.
        {"ATmega64", {0x1E, 0x96, 0x02}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0xE1, 0x99, 0xFD}, {0xFF, 0xFF, 0x03}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8, 64, 128, 0, 2048, 8},
        // 2467X: signature page 289, fuse bits pages 287 and 288, lock bits page 286, memory sizes pages 291 and 292. The ATmega128A has the same signature.
        {"ATmega128", {0x1E, 0x97, 0x02}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0xE1, 0x99, 0xFD}, {0xFF, 0xFF, 0x03}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8, 128, 128, 0, 4096, 8},
        // 2549Q: signature page 328, fuse bits pages 326 and 327, lock bits page 325, memory sizes pages 7, 320 and 328.
        {"ATmega640", {0x1E, 0x96, 0x08}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 64, 128, 0, 4096, 8},
        // 2549Q: signature page 328, fuse bits pages 326 and 327, lock bits page 325, memory sizes pages 7, 321 and 328.
        {"ATmega1280", {0x1E, 0x97, 0x03}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 128, 128, 0, 4096, 8},
        // 2549Q: signature page 328, fuse bits pages 326 and 327, lock bits page 325, memory sizes pages 7, 321 and 328.
        {"ATmega1281", {0x1E, 0x97, 0x04}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 128, 128, 0, 4096, 8},
        // 2549Q: signature page 328, fuse bits pages 326 and 327, lock bits page 325, memory sizes pages 7 and 328.
        {"ATmega2560", {0x1E, 0x98, 0x01}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 256, 128, 0, 4096, 8},
        // 2549Q: signature page 328, fuse bits pages 326 and 327, lock bits page 325, memory sizes pages 7 and 328.
        {"ATmega2561", {0x1E, 0x98, 0x02}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 256, 128, 0, 4096, 8},
        // 7679H: signature page 339, fuse bits pages 337 and 338, lock bits page 336, memory sizes page 341. Bit 0 of the extended byte is TA0SEL, reserved for factory tests.
        {"AT90CAN32", {0x1E, 0x95, 0x81}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA162, 32, 128, 0, 1024, 8},
        // 7679H: signature page 339, fuse bits pages 337 and 338, lock bits page 336, memory sizes page 341. Bit 0 of the extended byte is TA0SEL, reserved for factory tests.
        {"AT90CAN64", {0x1E, 0x96, 0x81}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA162, 64, 128, 0, 2048, 8},
        // 7679H: signature page 339, fuse bits pages 337 and 338, lock bits page 336, memory sizes page 341. Bit 0 of the extended byte is TA0SEL, reserved for factory tests.
        {"AT90CAN128", {0x1E, 0x97, 0x81}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA162, 128, 128, 0, 4096, 8},
        // 7593L: signature page 362, fuse bits pages 360 and 361, lock bits page 359, memory sizes pages 364 and 365. The AT90USB1287 has the same signature.
        {"AT90USB1286", {0x1E, 0x97, 0x82}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x5E, 0x99, 0xF3}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB1286, 128, 128, 0, 4096, 8},
        // 7593L: signature page 362, fuse bits pages 360 and 361, lock bits page 359, memory sizes pages 364 and 365. The AT90USB647 has the same signature.
        {"AT90USB646", {0x1E, 0x96, 0x82}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x5E, 0x9B, 0xF3}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB1286, 64, 128, 0, 2048, 8},
        // 7593J: signature page 369, fuse bits pages 367 and 368, lock bits page 366, memory sizes page 372.
        {"ATmega32U6", {0x1E, 0x95, 0x88}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x5E, 0x99, 0xF3}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB1286, 32, 64, 0, 1024, 4},
        // 7707F: signature page 246, fuse bits pages 244 and 245, lock bits page 243, memory sizes page 248.
        {"AT90USB162", {0x1E, 0x94, 0x82}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x5E, 0xD9, 0xF4}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {14, 15, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB162, 16, 64, 0, 512, 4},
        // 7707F: signature page 246, fuse bits pages 244 and 245, lock bits page 243, memory sizes page 248. Page 246 gives only the signature of the AT90USB162. On page 246, 0x94 is 16 KB of flash memory. The value of 8 KB is 0x93.
        {"AT90USB82", {0x1E, 0x93, 0x82}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x5E, 0xD9, 0xF4}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {14, 15, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB162, 8, 64, 0, 512, 4},
        // 7799D: signature page 249, fuse bits pages 247 and 248, lock bits page 246, memory sizes pages 18 and 239. Tables 25-7 and 25-8 on page 249 give pages of 32 words and 256 bytes of EEPROM, which contradicts them.
        {"ATmega8U2", {0x1E, 0x93, 0x89}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x5E, 0xD9, 0xF4}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {14, 15, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8U2, 8, 64, 0, 512, 4},
        // 7799D: signature page 249, fuse bits pages 247 and 248, lock bits page 246, memory sizes page 249.
        {"ATmega16U2", {0x1E, 0x94, 0x89}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x5E, 0xD9, 0xF4}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {14, 15, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8U2, 16, 64, 0, 512, 4},
        // 7799D: signature page 249, fuse bits pages 247 and 248, lock bits page 246, memory sizes page 249.
        {"ATmega32U2", {0x1E, 0x95, 0x8A}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x5E, 0xD9, 0xF4}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {14, 15, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8U2, 32, 64, 0, 1024, 4},
        // 7766J: signature page 356, fuse bits pages 354 and 355, lock bits page 353, memory sizes page 359. The RC version has the same signature, but other defaults. These are the defaults of the RC version: the internal oscillator.
        {"ATmega16U4", {0x1E, 0x94, 0x88}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x52, 0x99, 0xFB}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB1286, 16, 64, 0, 512, 4},
        // 7766J: signature page 356, fuse bits pages 354 and 355, lock bits page 353, memory sizes page 359. The RC version has the same signature, but other defaults. These are the defaults of the RC version: the internal oscillator.
        {"ATmega32U4", {0x1E, 0x95, 0x87}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x52, 0x99, 0xFB}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90USB1286, 32, 64, 0, 1024, 4},
        // Style P2.
        // 1142E: signature page 144, fuse bits pages 144, 150 and 151, lock bits pages 143 and 151, memory sizes pages 16 and 147.
        {"ATmega163", {0x1E, 0x94, 0x02}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0xD2, 0xFF, 0xFF}, {0xEF, 0x07, 0x00}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA163, 16, 64, 1, 512, 1},
        // 1228D: signature page 117, fuse bits pages 116, 117 and 123, lock bits pages 116 and 123, memory sizes pages 11 and 120.
        {"ATmega161", {0x1E, 0x94, 0x01}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0xDA, 0xFF, 0xFF}, {0x77, 0x00, 0x00}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 16, 64, 1, 512, 1},
        // Style P3.
        // 1457G: signature page 188, fuse bits pages 187, 188 and 194, lock bits pages 186, 187 and 194, memory sizes pages 17 and 190.
        {"ATmega323", {0x1E, 0x95, 0x01}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0xF2, 0x9F, 0xFF}, {0xCF, 0xEF, 0x00}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA163, 32, 64, 0, 1024, 1},
        // Style P4.
        // 1041E: signature page 82, fuse bits pages 82 and 87, lock bits pages 82 and 87, memory sizes page 3.
        {"AT90S4434", {0x1E, 0x92, 0x02}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 1, {0xDF, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 4, 1, 0, 256, 1},
        // 1041H: signature page 92, fuse bits pages 92 and 98, lock bits pages 92 and 98, memory sizes page 4.
        {"AT90S8535", {0x1E, 0x93, 0x03}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 1, {0xDF, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 8, 1, 0, 512, 1},
        // 0841E: signature page 69, fuse bits pages 69 and 74, lock bits pages 69 and 75, memory sizes page 69.
        {"AT90S4414", {0x1E, 0x92, 0x01}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 1, {0xDF, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 4, 1, 0, 256, 1},
        // 0841G: signature page 78, fuse bits pages 78 and 84, lock bits pages 78 and 84, memory sizes page 4.
        {"AT90S8515", {0x1E, 0x93, 0x01}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 1, {0xDF, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 8, 1, 0, 512, 1},
        // Style P5.
        // 1042D: signature page 71, fuse bits pages 71 and 76, lock bits pages 71 and 76, memory sizes page 1.
        {"AT90S2333", {0x1E, 0x91, 0x05}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 0, {0xDA, 0xFF, 0xFF}, {0x3F, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 2, 1, 0, 128, 1},
        // 1042H: signature page 85, fuse bits pages 85 and 91, lock bits pages 85 and 91, memory sizes page 3.
        {"AT90S4433", {0x1E, 0x92, 0x03}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 0, {0xDA, 0xFF, 0xFF}, {0x3F, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 4, 1, 0, 256, 1},
        // Style P6.
        // 2545T: signature page 288, fuse bits pages 286, 287 and 288, lock bits page 285, memory sizes page 289.
        {"ATmega48", {0x1E, 0x92, 0x05}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 4, 32, 0, 256, 4},
        // 8025M: signature page 294, fuse bits pages 292, 293 and 294, lock bits page 291, memory sizes page 295.
        {"ATmega48P", {0x1E, 0x92, 0x0A}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 4, 32, 0, 256, 4},
        // 2545T: signature page 288, fuse bits pages 287 and 288, lock bits page 285, memory sizes page 289.
        {"ATmega88", {0x1E, 0x93, 0x0A}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 8, 32, 0, 512, 4},
        // 8025M: signature page 294, fuse bits pages 293 and 294, lock bits page 291, memory sizes page 295.
        {"ATmega88P", {0x1E, 0x93, 0x0F}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 8, 32, 0, 512, 4},
        // 2545T: signature page 288, fuse bits pages 287 and 288, lock bits page 285, memory sizes page 289.
        {"ATmega168", {0x1E, 0x94, 0x06}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 16, 64, 0, 512, 4},
        // 8025M: signature page 294, fuse bits pages 293 and 294, lock bits page 291, memory sizes page 295.
        {"ATmega168P", {0x1E, 0x94, 0x0B}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 16, 64, 0, 512, 4},
        // 8271G: signature page 289, fuse bits pages 287, 288, 289 and 312, lock bits pages 285 and 286, memory sizes page 290.
        {"ATmega328", {0x1E, 0x95, 0x14}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 32, 64, 0, 1024, 4},
        // 8271G: signature page 289, fuse bits pages 287, 288, 289 and 312, lock bits pages 285 and 286, memory sizes page 290.
        {"ATmega328P", {0x1E, 0x95, 0x0F}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48, 32, 64, 0, 1024, 4},
        // 8008H: signature page 190, fuse bits pages 189 and 190, lock bits page 188, memory sizes page 191.
        {"ATtiny48", {0x1E, 0x92, 0x09}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x6E, 0xDF, 0xFF}, {0xF3, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY48, 4, 32, 0, 64, 4},
        // 8008H: signature page 190, fuse bits pages 189 and 190, lock bits page 188, memory sizes page 191.
        {"ATtiny88", {0x1E, 0x93, 0x11}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x6E, 0xDF, 0xFF}, {0xF3, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY48, 8, 32, 0, 64, 4},
        // 2570N: signature pages 225 and 268, fuse bits pages 266 and 267, lock bits page 265, memory sizes page 270.
        {"ATmega325", {0x1E, 0x95, 0x05}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 32, 64, 0, 1024, 4},
        // 2570N: signature pages 225 and 268, fuse bits pages 266 and 267, lock bits page 265, memory sizes page 270.
        {"ATmega3250", {0x1E, 0x95, 0x06}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 32, 64, 0, 1024, 4},
        // 2570N: signature pages 225 and 268, fuse bits pages 266 and 267, lock bits page 265, memory sizes page 270.
        {"ATmega645", {0x1E, 0x96, 0x05}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 64, 128, 0, 2048, 8},
        // 2570N: signature pages 225 and 268, fuse bits pages 266 and 267, lock bits page 265, memory sizes page 270.
        {"ATmega6450", {0x1E, 0x96, 0x06}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 64, 128, 0, 2048, 8},
        // 8023F: signature page 274, fuse bits pages 272 and 273, lock bits page 271, memory sizes page 276.
        {"ATmega325P", {0x1E, 0x95, 0x0D}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 32, 64, 0, 1024, 4},
        // 8023F: signature page 274, fuse bits pages 272 and 273, lock bits page 271, memory sizes page 276.
        {"ATmega3250P", {0x1E, 0x95, 0x0E}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 32, 64, 0, 1024, 4},
        // 2552K: signature pages 252 and 296, fuse bits pages 294 and 295, lock bits page 293, memory sizes page 298.
        {"ATmega329", {0x1E, 0x95, 0x03}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 32, 64, 0, 1024, 4},
        // 2552K: signature pages 252 and 296, fuse bits pages 294 and 295, lock bits page 293, memory sizes page 298.
        {"ATmega3290", {0x1E, 0x95, 0x04}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 32, 64, 0, 1024, 4},
        // 2552K: signature pages 252 and 296, fuse bits pages 294 and 295, lock bits page 293, memory sizes page 298.
        {"ATmega649", {0x1E, 0x96, 0x03}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 64, 128, 0, 2048, 8},
        // 2552K: signature pages 252 and 296, fuse bits pages 294 and 295, lock bits page 293, memory sizes page 298.
        {"ATmega6490", {0x1E, 0x96, 0x04}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 64, 128, 0, 2048, 8},
        // 8021H: signature page 299, fuse bits pages 297 and 298, lock bits page 296, memory sizes page 299.
        {"ATmega329P", {0x1E, 0x95, 0x0B}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 32, 64, 0, 1024, 4},
        // 8021H: signature page 299, fuse bits pages 297 and 298, lock bits page 296, memory sizes page 299.
        {"ATmega3290P", {0x1E, 0x95, 0x0C}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xFF}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {16, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA169, 32, 64, 0, 1024, 4},
        // 4317K: signature page 284, fuse bits pages 282 and 283, lock bits page 280, memory sizes page 286. The AT90PWM3 has the same signature.
        {"AT90PWM2", {0x1E, 0x93, 0x81}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0xF7}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2, 8, 32, 0, 512, 4},
        // 4317K: signature page 284, fuse bits pages 282 and 283, lock bits page 280, memory sizes page 286. The AT90PWM3B and the AT90PWM1 have the same signature. The AT90PWM1 has no fuse bit PSC1RB (4378C, page 221, Table 76 "Extended Fuse Byte").
        {"AT90PWM2B", {0x1E, 0x93, 0x83}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0xF7}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2B, 8, 32, 0, 512, 4},
        // 7710H: signature page 268, fuse bits pages 266 and 267, lock bits page 265, memory sizes page 270. The AT90PWM316 has the same signature.
        {"AT90PWM216", {0x1E, 0x94, 0x83}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0xF7}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2B, 16, 64, 0, 512, 4},
        // 7734Q: signature page 251, fuse bits pages 249, 250 and 251, lock bits page 248, memory sizes page 254. The signature addresses on page 251 are those for software. Parallel programming uses 0x00 - 0x02 (page 260, "Reading the Signature Bytes").
        {"AT90PWM81", {0x1E, 0x93, 0x88}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFD}, {0xFF, 0xFF, 0xFF}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM81, 8, 32, 0, 512, 4},
        // 7734Q: signature page 251, fuse bits pages 249, 250 and 251, lock bits page 248, memory sizes page 254. The signature addresses on page 251 are those for software. Parallel programming uses 0x00 - 0x02 (page 260, "Reading the Signature Bytes").
        {"AT90PWM161", {0x1E, 0x94, 0x8B}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFD}, {0xFF, 0xFF, 0xFF}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM81, 16, 64, 0, 512, 4},
        // 7647O: signature page 258, fuse bits pages 256 and 257, lock bits page 255, memory sizes page 260.
        {"ATmega16M1", {0x1E, 0x94, 0x84}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFF}, {0xFF, 0xFF, 0x3F}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2B, 16, 64, 0, 512, 4},
        // 7647O: signature page 258, fuse bits pages 256 and 257, lock bits page 255, memory sizes page 260.
        {"ATmega32M1", {0x1E, 0x95, 0x84}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFF}, {0xFF, 0xFF, 0x3F}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2B, 32, 64, 0, 1024, 4},
        // 7647O: signature page 258, fuse bits pages 256 and 257, lock bits page 255, memory sizes page 260.
        {"ATmega64M1", {0x1E, 0x96, 0x84}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFF}, {0xFF, 0xFF, 0x3F}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2B, 64, 128, 0, 2048, 8},
        // 7647O: signature page 258, fuse bits pages 256 and 257, lock bits page 255, memory sizes page 260.
        {"ATmega32C1", {0x1E, 0x95, 0x86}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFF}, {0xFF, 0xFF, 0x3F}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2B, 32, 64, 0, 1024, 4},
        // 7647O: signature page 258, fuse bits pages 256 and 257, lock bits page 255, memory sizes page 260.
        {"ATmega64C1", {0x1E, 0x96, 0x86}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xFF}, {0xFF, 0xFF, 0x3F}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90PWM2B, 64, 128, 0, 2048, 8},
        // 42176F: signature page 379, fuse bits pages 376, 377 and 378, lock bits page 375, memory sizes pages 379 and 380.
        {"ATmega48PB", {0x1E, 0x92, 0x10}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48PB, 4, 32, 0, 256, 4},
        // 42176F: signature page 379, fuse bits pages 376, 377 and 378, lock bits page 375, memory sizes pages 379 and 380.
        {"ATmega88PB", {0x1E, 0x93, 0x16}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48PB, 8, 32, 0, 512, 4},
        // 42176F: signature page 379, fuse bits pages 376, 377 and 378, lock bits page 375, memory sizes pages 379 and 380.
        {"ATmega168PB", {0x1E, 0x94, 0x15}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xF9}, {0xFF, 0xFF, 0x07}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48PB, 16, 64, 0, 512, 4},
        // 42397C: signature page 360, fuse bits pages 358 and 359, lock bits page 357, memory sizes page 361. 42397C is a preliminary datasheet without the fuse bit CFD, so the extended byte comes from DS40001906B, page 386, Table 32-5 "Extended Fuse Byte for ATmega328PB".
        {"ATmega328PB", {0x1E, 0x95, 0x16}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xD9, 0xF7}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48PB, 32, 64, 0, 1024, 4},
        // 42546C: signature page 392, fuse bits pages 390 and 391, lock bits page 389, memory sizes page 400. The title of Table 31-5 gives 0x0F for the extended fuse byte, which contradicts its rows: CFD is programmed.
        {"ATmega324PB", {0x1E, 0x95, 0x17}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0x99, 0xF7}, {0xFF, 0xFF, 0x0F}, 0x3F, 0x03, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA48PB, 32, 64, 0, 1024, 4},
        // 8371A: signature page 229, fuse bits pages 226 and 227, lock bits page 225, memory sizes page 232.
        {"ATtiny828", {0x1E, 0x93, 0x14}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x6E, 0xDF, 0xFF}, {0xF3, 0xFF, 0xF7}, 0x3F, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY828, 8, 32, 0, 256, 4},
        // Style P7.
        // 0838H: signature page 37, fuse bits pages 4, 37 and 42, lock bits pages 37 and 42, memory sizes page 37.
        {"AT90S1200", {0x1E, 0x90, 0x01}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 1, {0xDF, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90S1200, 1, 1, 0, 64, 1},
        // 0839I: signature page 60, fuse bits pages 60 and 65, lock bits pages 60 and 65, memory sizes page 60.
        {"AT90S2313", {0x1E, 0x91, 0x01}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 1, {0xDF, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 2, 1, 0, 128, 1},
        // Style P8.
        // 2543L: signature page 160, fuse bits pages 159 and 160, lock bits page 158, memory sizes page 160. The ATtiny2313A has the same signature.
        {"ATtiny2313", {0x1E, 0x91, 0x0A}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x64, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {8, 15, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY2313, 2, 16, 0, 128, 4},
        // 8246B: signature page 181, fuse bits pages 179 and 180, lock bits page 178, memory sizes page 184. The default of CKSEL comes from page 27, "Default Clock Source": the device is shipped with 0100. Table 20-5 on page 180 gives 0010, which contradicts it.
        {"ATtiny4313", {0x1E, 0x92, 0x0D}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x64, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {8, 15, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY2313, 4, 32, 0, 256, 4},
        // 8303H: signature page 211, fuse bits pages 209 and 210, lock bits page 208, memory sizes page 214.
        {"ATtiny1634", {0x1E, 0x94, 0x12}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xDF, 0xFF, 0x1F}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY1634, 16, 16, 0, 256, 4},
        // Style P9.
        // 1477K: signature page 109, fuse bits page 108, lock bits page 107, memory sizes page 109.
        {"ATtiny26", {0x1E, 0x91, 0x09}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0xE1, 0xF7, 0xFF}, {0xFF, 0x1F, 0x00}, 0x03, 0x03, {12, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 11}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA8, 2, 16, 0, 128, 4},
        // 8197C: signature page 170, fuse bits pages 169 and 170, lock bits page 168, memory sizes page 171. Table 18-4 gives bit 6 for DWEN and also for SPIEN. Bit 5 is the only free bit, so it is SPIEN.
        {"ATtiny261A", {0x1E, 0x91, 0x0C}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY261, 2, 16, 0, 128, 4},
        // 2588F: signature page 172, fuse bits pages 171 and 172, lock bits page 170, memory sizes page 173. Table 18-4 gives bit 6 for DWEN and also for SPIEN. Bit 5 is the only free bit, so it is SPIEN.
        {"ATtiny461", {0x1E, 0x92, 0x08}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY261, 4, 32, 0, 256, 4},
        // 8197C: signature page 170, fuse bits pages 169 and 170, lock bits page 168, memory sizes page 171. Table 18-4 gives bit 6 for DWEN and also for SPIEN. Bit 5 is the only free bit, so it is SPIEN.
        {"ATtiny861A", {0x1E, 0x93, 0x0D}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY261, 8, 32, 0, 512, 4},
        // 8048C: signature page 144, fuse bits pages 142 and 143, lock bits page 141, memory sizes page 144.
        {"ATtiny43U", {0x1E, 0x92, 0x0C}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY43U, 4, 32, 0, 64, 4},
        // 8265D: signature page 226, fuse bits pages 225 and 226, lock bits page 224, memory sizes page 227.
        {"ATtiny87", {0x1E, 0x93, 0x87}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY87, 8, 64, 0, 512, 4},
        // 8265D: signature page 226, fuse bits pages 225 and 226, lock bits page 224, memory sizes page 227.
        {"ATtiny167", {0x1E, 0x94, 0x87}, AVR_ISP_PROGRAMMER_HVPP_SHARED_PIN, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY87, 16, 64, 0, 512, 4},
        // Style P10.
        // 0945I: signature page 104, fuse bits pages 104, 110 and 111, lock bits pages 104 and 111, memory sizes page 105. Table 40 on page 107 gives at least 22 ms at 5.0 V and 35 ms at 4.0 V for a chip erase. Table 41 on page 112 gives 5 - 15 ms, which contradicts it. The pulse is 30 ms, because a pulse that is too short does not erase the device.
        {"ATmega103", {0x1E, 0x97, 0x01}, AVR_ISP_PROGRAMMER_HVPP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 3, 0, {0xDF, 0xFF, 0xFF}, {0x2B, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 128, 128, 1, 4096, 1},
        // Style S1.
        // 8006H: signature page 162, fuse bits pages 160 and 161, lock bits page 159, memory sizes page 162. Table 19-4 gives bit 6 for DWEN and also for SPIEN. The instruction set gives bit 5 for SPIEN (page 173, note to Table 19-16).
        {"ATtiny24", {0x1E, 0x91, 0x0B}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY24, 2, 16, 1, 128, 4},
        // 8006H: signature page 162, fuse bits pages 160 and 161, lock bits page 159, memory sizes page 162. Table 19-4 gives bit 6 for DWEN and also for SPIEN. The instruction set gives bit 5 for SPIEN (page 173, note to Table 19-16).
        {"ATtiny44", {0x1E, 0x92, 0x07}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY24, 4, 32, 1, 256, 4},
        // 8006H: signature page 162, fuse bits pages 160 and 161, lock bits page 159, memory sizes page 162. Table 19-4 gives bit 6 for DWEN and also for SPIEN. The instruction set gives bit 5 for SPIEN (page 173, note to Table 19-16).
        {"ATtiny84", {0x1E, 0x93, 0x0C}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY24, 8, 32, 1, 512, 4},
        // 8495H: signature page 222, fuse bits pages 219 and 220, lock bits page 218, memory sizes page 225.
        {"ATtiny441", {0x1E, 0x92, 0x15}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xDF, 0xFF, 0xFF}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY24, 4, 8, 1, 256, 4},
        // 8495H: signature page 222, fuse bits pages 219 and 220, lock bits page 218, memory sizes page 225.
        {"ATtiny841", {0x1E, 0x93, 0x15}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xDF, 0xFF, 0xFF}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY24, 8, 8, 1, 512, 4},
        // Style S2.
        // 1004D: signature page 37, fuse bits pages 37 and 40, lock bits pages 37 and 40, memory sizes page 38.
        {"AT90S2323", {0x1E, 0x91, 0x02}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 1, 1, {0xDE, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_CRYSTAL, 2, 1, 0, 128, 1},
        // 1004D: signature page 37, fuse bits pages 37 and 40, lock bits pages 37 and 40, memory sizes page 38. The default of RCEN differs between versions. This is the default of the AT90LS2343-1: the internal oscillator.
        {"AT90S2343", {0x1E, 0x91, 0x03}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 1, 1, {0xDE, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_AT90S2343, 2, 1, 0, 128, 1},
        // Style S3.
        // 1273B: signature page 34, fuse bits pages 34 and 37, lock bits pages 34 and 37, memory sizes page 34. SPIEN is the only fuse bit. Bit 0 is always 0, like RCEN of the AT90S2343.
        {"ATtiny22", {0x1E, 0x91, 0x06}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 1, 1, {0xDE, 0xFF, 0xFF}, {0x21, 0x00, 0x00}, 0x06, 0x06, {AVR_ISP_PROGRAMMER_HV_NO_FUSE, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_INTERNAL, 2, 1, 0, 128, 1},
        // Style S4.
        // 1006F: signature page 49, fuse bits pages 48, 49 and 52, lock bits pages 48, 52 and 53, memory sizes page 4.
        {"ATtiny12", {0x1E, 0x90, 0x05}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_CLOCKS, 0, 0, {0x52, 0xFF, 0xFF}, {0xFF, 0x00, 0x00}, 0x06, 0x06, {4, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATMEGA163, 1, 1, 0, 64, 1},
        // Style S5.
        // 1187H: signature page 54, fuse bits pages 54 and 57, lock bits pages 54, 57 and 58, memory sizes page 2.
        {"ATtiny15", {0x1E, 0x90, 0x06}, AVR_ISP_PROGRAMMER_HVSP_16_CLOCKS, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x5C, 0xFF, 0xFF}, {0xF3, 0x00, 0x00}, 0x06, 0x06, {4, AVR_ISP_PROGRAMMER_HV_NO_FUSE, 5}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ALWAYS_INTERNAL, 1, 1, 0, 64, 1},
        // Style S6.
        // 2535J: signature page 104, fuse bits pages 103, 110 and 111, lock bits page 102, memory sizes page 104.
        {"ATtiny13", {0x1E, 0x90, 0x07}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x6A, 0xFF, 0xFF}, {0xFF, 0x1F, 0x00}, 0x03, 0x03, {8, 11, 7}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY13, 1, 16, 0, 64, 4},
        // 2586Q: signature page 150, fuse bits pages 148, 149 and 160, lock bits pages 147 and 160, memory sizes page 150.
        {"ATtiny25", {0x1E, 0x91, 0x08}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY25, 2, 16, 0, 128, 4},
        // 2586Q: signature page 150, fuse bits pages 148, 149 and 160, lock bits pages 147 and 160, memory sizes page 150.
        {"ATtiny45", {0x1E, 0x92, 0x06}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY25, 4, 32, 0, 256, 4},
        // 2586Q: signature page 150, fuse bits pages 148, 149 and 160, lock bits pages 147 and 160, memory sizes page 150.
        {"ATtiny85", {0x1E, 0x93, 0x0B}, AVR_ISP_PROGRAMMER_HVSP, AVR_ISP_PROGRAMMER_HV_ENTER_FAST, 0, 0, {0x62, 0xDF, 0xFF}, {0xFF, 0xFF, 0x01}, 0x03, 0x03, {15, 14, 13}, AVR_ISP_PROGRAMMER_HV_CLOCKS_ATTINY25, 8, 32, 0, 512, 4},
};

#define AVR_ISP_PROGRAMMER_HV_DEVICE_COUNT (sizeof(AvrIspProgrammerHvDevices) / sizeof(AvrIspProgrammerHvDevices[0]))

/**
 * Reads a device from the list.
 *
 * @param index The position in AvrIspProgrammerHvDevices.
 *
 * @returns The device. On an AVR, it is valid until the next call.
 */
static inline const AvrIspProgrammerHvDevice_t *AvrIspProgrammerHvGetDevice(uint8_t index) {
#ifdef __AVR__
    static AvrIspProgrammerHvDevice_t device;
    memcpy_P(&device, &AvrIspProgrammerHvDevices[index], sizeof(device));
    return &device;
#else
    return &AvrIspProgrammerHvDevices[index];
#endif
}

/**
 * Finds the device with a signature.
 *
 * @returns The device, or NULL when the signature is unknown.
 */
static inline const AvrIspProgrammerHvDevice_t *AvrIspProgrammerHvFindDevice(const uint8_t signature[3]) {
    for (uint8_t i = 0; i < AVR_ISP_PROGRAMMER_HV_DEVICE_COUNT; i++) {
        const AvrIspProgrammerHvDevice_t *device = AvrIspProgrammerHvGetDevice(i);
        if (memcmp(signature, device->signature, sizeof(device->signature)) == 0) {
            return device;
        }
    }
    return NULL;
}

#endif
