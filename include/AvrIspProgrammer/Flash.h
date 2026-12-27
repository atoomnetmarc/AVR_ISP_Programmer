/*
 *
 * Copyright Marc Ketel
 * SPDX-License-Identifier: Apache-2.0
 *
 * Erase the chip, and read and write the program memory.
 *
 * Sources:
 * - 2545T: Atmel ATmega48/88/168 datasheet, revision 2545T (05/2011).
 * - 8272E: Atmel ATmega164A/PA/324A/PA/644A/PA/1284/P datasheet, revision 8272E (04/2013).
 *
 */

#ifndef AvrIspProgrammer_Flash_h
#define AvrIspProgrammer_Flash_h

#include <stdint.h>

#include "Protocol.h"

/**
 * Chip erase (2545T, page 300, Table 28-17 "Serial programming instruction set"). Sets every byte of the program memory and the EEPROM to 0xFF (2545T, page 298, 28.8 "Serial downloading"). The EEPROM keeps its content when the EESAVE fuse is programmed (2545T, page 287, Table 28-6 "Fuse high byte").
 */
static inline void AvrIspProgrammerChipErase(void) {
    AvrIspProgrammerSerialProgrammingInstruction(0xAC, 0x80, 0x00, 0x00);
    AvrIspProgrammingWaitReady();
}

/**
 * Load extended address byte (2545T, page 300, Table 28-17 "Serial programming instruction set").
 *
 * It selects a block of 64K words, and the target keeps it until the next load (8272E, page 314, 27.8.2 "Serial Programming Algorithm", steps 4 and 6). Not all parts have this instruction (2545T, page 301, note 1).
 *
 * The other functions use 16-bit byte addresses, so they reach only the first 64 KB of each block of 128 KB.
 *
 * @param extendedAddress The extended address byte.
 */
static inline void AvrIspProgrammerLoadExtendedAddress(uint8_t extendedAddress) {
    AvrIspProgrammerSerialProgrammingInstruction(0x4D, 0x00, extendedAddress, 0x00);
}

/**
 * Load program memory page (2545T, page 300, Table 28-17 "Serial programming instruction set").
 *
 * The target uses a word address (2545T, page 301, note 6). Load the low byte of a word before the high byte (2545T, page 299, 28.8.2, step 4).
 *
 * @param address Byte address.
 * @param data The byte to load into page memory.
 */
static inline void AvrIspProgrammerLoadProgramMemoryPage(uint16_t address, uint8_t data) {
    uint8_t wordAddress = address >> 1;

    // Serial.printf("Writing value 0x%.2X to page address %i\r\n", data, address);

    if (address & 0x01) {
        AvrIspProgrammerSerialProgrammingInstruction(0x48, 0x00, wordAddress, data); // High byte
    } else {
        AvrIspProgrammerSerialProgrammingInstruction(0x40, 0x00, wordAddress, data); // Low byte
    }
}

/**
 * Write memory page (2545T, page 301, Table 28-17 "Serial programming instruction set"). The target uses a word address (2545T, page 301, note 6).
 *
 * @param address Byte address of the page.
 */
static inline void AvrIspProgrammerWriteMemoryPage(uint16_t address) {
    uint16_t wordAddress = address >> 1;
    uint8_t addressWordLSB = wordAddress & 0xFF;
    uint8_t addressWordMSB = wordAddress >> 8;

    AvrIspProgrammerSerialProgrammingInstruction(0x4C, addressWordMSB, addressWordLSB, 0x00);
    AvrIspProgrammingWaitReady();
}

/**
 * Read program memory (2545T, page 300, Table 28-17 "Serial programming instruction set"). The target uses a word address (2545T, page 301, note 6).
 *
 * @param address Byte address.
 *
 * @returns The byte read from memory.
 */
static inline uint8_t AvrIspProgrammerReadProgramMemory(uint16_t address) {

    uint16_t wordAddress = address >> 1;
    uint8_t addressWordLSB = wordAddress & 0xFF;
    uint8_t addressWordMSB = wordAddress >> 8;

    if (address & 0x01) {
        // High byte
        return AvrIspProgrammerSerialProgrammingInstruction(0x28, addressWordMSB, addressWordLSB, 0x00);
    }

    // Low byte
    return AvrIspProgrammerSerialProgrammingInstruction(0x20, addressWordMSB, addressWordLSB, 0x00);
}

#endif
