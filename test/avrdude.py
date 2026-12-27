#!/usr/bin/env python3
"""
Compares the device properties in the library and the instructions in the reference files with avrdude, a second opinion next to the datasheets.
Usage: ./test/avrdude.py

Copyright Marc Ketel
SPDX-License-Identifier: Apache-2.0
"""

import re
import subprocess
import sys
from pathlib import Path

REFERENCE_DIR = Path(__file__).parent / "reference"
HV_DEVICES_HEADER = Path(__file__).parent.parent / "include/AvrIspProgrammer/HighVoltageDevices.h"
DEVICES_HEADER = Path(__file__).parent.parent / "include/AvrIspProgrammer/Devices.h"

# Poll RDY/~BSY (2545T, page 300, Table 28-17 "Serial programming instruction set"). avrdude has no pattern for this instruction.
POLL = f"{0xF0000000:032b}"

WRITE_FUSES = ["lfuse write", "hfuse write", "efuse write"]
READ_SIGNATURE = ["signature read"] * 3
ENABLE = ["pgm_enable"] + READ_SIGNATURE
LOAD_WORD = ["flash loadpage_lo", "flash loadpage_hi"]
WRITE_PAGES = LOAD_WORD + ["flash writepage"] + LOAD_WORD * 2 + ["flash writepage"]

# The avrdude part and the expected instructions of each reference file, without the polls.
EXPECTED = {
    "Detect-AT90S1200": ("AT90S1200", ENABLE),
    "Detect-ATmega48": ("ATmega48", ENABLE),
    "Detect-unknown": ("ATmega48", ENABLE * 16),
    "Enable": ("ATmega48", ENABLE),
    "Enable-locked": ("AT90S1200", ENABLE),
    "Enable-locked-ATmega48": ("ATmega48", ENABLE * 16),
    "Enable-other-device": ("AT90S1200", ENABLE * 16),
    "Erase-AT90S1200": ("AT90S1200", ["chip_erase"] + ENABLE),
    "Erase-ATmega48": ("ATmega48", ["chip_erase"]),
    "Erase-other-device": ("AT90S1200", ["chip_erase"] + ENABLE),
    "WriteFlash-AT90S1200": ("AT90S1200", ["flash write_lo", "flash read_lo", "flash write_hi", "flash read_hi"]),
    "WriteFlash-AT90S1200-busy": ("AT90S1200", ["flash write_lo"] + ["flash read_lo"] * 3),
    "WriteFlash-AT90S1200-erased-value": ("AT90S1200", ["flash read_lo"]),
    "WriteFlash-AT90S1200-failure": ("AT90S1200", ["flash write_lo"] + ["flash read_lo"] * 10),
    "WriteFlash-ATmega48": ("ATmega48", WRITE_PAGES + ["flash read_lo", "flash read_hi"] * 2 + ["flash read_lo"]),
    "WriteFlash-ATmega48-failure": ("ATmega48", WRITE_PAGES + ["flash read_lo"]),
    "WriteFlash-invalid": ("AT90S1200", []),
    "ChipErase": ("ATmega48", ["chip_erase"]),
    "EnableSerialProgramming": ("ATmega48", ["pgm_enable"]),
    "EnableSerialProgramming-no-target": ("ATmega48", ["pgm_enable"] * 16),
    "EnableSerialProgramming-retry": ("ATmega48", ["pgm_enable"] * 2),
    # The ATmega48 does not have this instruction.
    "LoadExtendedAddress": ("ATmega2560", ["flash load_ext_addr"]),
    "LoadProgramMemoryPage": ("ATmega48", ["flash loadpage_lo", "flash loadpage_hi"]),
    "ProgrammingSequence": (
        "ATmega48",
        ["pgm_enable"]
        + READ_SIGNATURE
        + ["chip_erase"]
        + ["flash loadpage_lo", "flash loadpage_hi"] * 2
        + ["flash writepage"]
        + ["flash read_lo", "flash read_hi"] * 2
        + WRITE_FUSES
        + ["lock write"],
    ),
    "ReadCalibrationByte": ("ATmega48", ["calibration read"]),
    "ReadFuseBits": ("ATmega48", ["lfuse read", "hfuse read", "efuse read"]),
    "ReadLockBits": ("ATmega48", ["lock read"]),
    "ReadProgramMemory": ("ATmega48", ["flash read_lo", "flash read_hi"]),
    "ReadSignature": ("ATmega48", READ_SIGNATURE),
    "WriteFuseBits": ("ATmega48", WRITE_FUSES),
    "WriteLockBits": ("ATmega48", ["lock write"]),
    "WriteMemoryPage": ("ATmega48", ["flash writepage"]),
}

# Devices where the library follows the datasheet and avrdude has another value. HighVoltageDevices.h cites the datasheets.
KNOWN_DIFFERENCES = {
    ("ATmega163", "lfuse"),  # CKSEL3..0 is 0010 (1142E, page 144, "Fuse Bits").
    ("ATtiny4313", "lfuse"),  # CKSEL3..0 is 0100 (8246B, page 27, "Default Clock Source").
    ("ATmega645P", "efuse"),  # Bit 3 is BODLEVEL2 (8285F, page 262, Table 27-3 "Extended Fuse byte").
    ("ATmega6450P", "efuse"),  # The same as the ATmega645P.
    ("ATmega649P", "efuse"),  # BODLEVEL has three bits (8284F, page 332, Table 29-15 "BODLEVEL fuse coding").
    ("ATmega6490P", "efuse"),  # The same as the ATmega649P.
    ("ATmega324PB", "efuse"),  # Bits 7..4 are not a fuse (42546C, page 390, Table 31-5 "Extended Fuse Byte"), so the library makes them 1.
    ("ATtiny48", "lfuse"),  # Bits 3 and 2 are reserved (8008H, page 190, Table 20-5 "Fuse Low Byte").
    ("ATtiny88", "lfuse"),  # The same as the ATtiny48.
}

# The clock of the AT90S1200 is also a crystal (0838H, page 3, "Crystal Oscillator"). avrdude only has an external clock.
# avrdude has a low frequency crystal for CKSEL3..0 0100 - 0111 of all USB devices.
# On the AT90USB64/128 and ATmega16U4/32U4, 0110 and 0111 are reserved (7593L, page 41, Table 7-1; 7766J, page 28, Table 6-1).
# On the AT90USB82/162, 0100 - 0111 are reserved (7707F, page 29, Table 6-1).
# On the ATmega8U2/16U2/32U2, 0100 and 0101 are reserved, and 0110 and 0111 are a full swing crystal (7799D, page 29, Table 8-1).
KNOWN_CLOCK_DIFFERENCES = {
    "AT90S1200",
    "AT90USB1286",
    "AT90USB646",
    "AT90USB162",
    "AT90USB82",
    "ATmega8U2",
    "ATmega16U2",
    "ATmega32U2",
    "ATmega16U4",
    "ATmega32U4",
    "ATtiny43U",  # 0001 and 0100 - 1111 are reserved (8048C, page 24, Table 6-1 "Device Clocking Options Select").
}

# avrdude writes the EEPROM of these devices byte by byte. They have a page buffer (1477K, page 109, Table 53; 2512K, page 183, Table 90; 2502K, page 241, Table 105).
KNOWN_EEPROM_PAGE_DIFFERENCES = {"ATtiny26", "ATmega8515", "ATmega8535"}

# avrdude does not know these devices.
UNKNOWN_DEVICES = {"ATmega323", "ATmega32U6"}


def read_avrdude(part):
    """Returns the properties of a part, for example {"flash size": "4096", "lfuse read": "0101.0000--0000.0000--xxxx.xxxx--oooo.oooo"}."""
    result = subprocess.run(["avrdude", "-p", f"{part}/S"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, check=True)
    properties = {}
    memory = ""
    for line in result.stdout.splitlines():
        if match := re.match(r'\s*memory "(\w+)"', line):
            memory = match[1] + " "
        elif match := re.match(r'\s*(\w+)\s*= "?([^";]+)"?;', line):
            properties[memory + match[1]] = match[2]
    return properties


def read_devices():
    """Returns the name, and the signature, flash size and page size, of each device in the library."""
    devices = re.findall(r'_PROPERTIES \{"(\w+)", \{(\w+), (\w+), (\w+)\}, (\w+), (\w+)', DEVICES_HEADER.read_text())
    return {name: [int(value, 0) for value in values] for name, *values in devices}


def read_hv_devices():
    """Returns the name, signature, default fuse bits, fuse masks and lock mask of each device for high voltage programming."""
    pattern = r'\{"(\w+)", \{([^}]+)\}, \w+, \w+, \d, \d, \{([^}]+)\}, \{([^}]+)\}, (\w+), \w+, \{'
    devices = re.findall(pattern, HV_DEVICES_HEADER.read_text())
    return {name: [[int(value, 0) for value in values.split(",")] for values in lists] for name, *lists in devices}


def read_isp_fuses():
    """Returns the positions of RSTDISBL, DWEN and SPIEN, and the clock sources, of each device for high voltage programming."""
    header = HV_DEVICES_HEADER.read_text()
    clocks = dict(re.findall(r'#define (AVR_ISP_PROGRAMMER_HV_CLOCKS_\w+)\s+"(.{16})"', header))
    devices = re.findall(r'\{"(\w+)", .*, \{(\w+), (\w+), (\w+)\}, (AVR_ISP_PROGRAMMER_HV_CLOCKS_\w+),', header)
    return {name: ([None if p.endswith("NO_FUSE") else int(p) for p in positions], clocks[clock]) for name, *positions, clock in devices}


def read_hv_memories():
    """Returns the flash size, flash page size, EEPROM size and EEPROM page size in bytes, of each device for high voltage programming."""
    devices = re.findall(r'\{"(\w+)", .*_CLOCKS_\w+, (\d+), (\d+), \d, (\d+), (\d+)\}', HV_DEVICES_HEADER.read_text())
    return {name: [int(flash) * 1024, int(words) * 2, int(eeprom), int(page)] for name, flash, words, eeprom, page in devices}


def compare_memories(name, part, sizes):
    """Returns the differences between the memory sizes and avrdude. avrdude has page size 1 or none for a device without a page buffer."""
    flash_page = int(part.get("flash page_size", "1"), 0)
    eeprom_page = int(part.get("eeprom page_size", "1"), 0)
    avrdude = [int(part["flash size"], 0), max(flash_page, 2), int(part["eeprom size"], 0), eeprom_page]
    if name in KNOWN_EEPROM_PAGE_DIFFERENCES:
        sizes, avrdude = sizes[:3], avrdude[:3]
    return [] if sizes == avrdude else [f"{name}: the memory sizes are {sizes}, avrdude has {avrdude}"]


def get_clock(label):
    """Returns the letter in the library for a clock source of avrdude, for example "intrcosc_8mhz_6ck_0ms". After "pllin" comes the clock of the PLL."""
    if label.startswith("pllclk") and "pllin_" in label:
        label = label.split("pllin_")[1]
    for pattern, clock in [("intrcosc_128khz|wdosc|intulposc", "S"), ("intrcosc|pllclk|rc_", "I"), ("extclk", "E"), ("extrcosc", "R"), ("extlofxtal(?!res)", "W")]:
        if re.match(pattern, label):
            return clock
    return "C"


def compare_isp_fuses(name, positions, clocks):
    """Returns the differences between the fuse bits that can prevent ISP and avrdude."""
    result = subprocess.run(["avrdude", "-c", "dryrun", "-p", name, "-T", "config -av"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, check=True)
    avrdude = {}
    avrdude_clocks = ["-"] * 16
    byte = mask = 0
    for line in result.stdout.splitlines():
        if match := re.match(r"# (\w+) (\w+) value", line):
            byte = {"fuse": 0, "lfuse": 0, "hfuse": 1, "efuse": 2}.get(match[2])
        if match := re.search(r"[Mm]ask 0x(\w+)", line):
            mask = int(match[1], 16)
        if match := re.match(r"(?:# conf|config) (\w+)=(\w+)\s+#.*= 0x(\w+)>>", line):
            if match[1] in ("rstdisbl", "dwen", "spien"):
                avrdude[match[1]] = byte * 8 + mask.bit_length() - 1
            elif match[1] in ("cksel", "sut_cksel", "rcen"):
                for value in range(16):
                    if value & mask == int(match[3], 16) & 0x0F:
                        avrdude_clocks[value] = get_clock(match[2])

    errors = []
    if positions != [avrdude.get(fuse) for fuse in ("rstdisbl", "dwen", "spien")]:
        errors.append(f"{name}: the positions of RSTDISBL, DWEN and SPIEN are {positions}, avrdude has {avrdude}")
    # Without a choice between an internal and an external clock, CKSEL only selects the start-up time.
    # avrdude leaves out reserved values of other fuse bits in the same nibble.
    different = any(a not in ("-", clock) for clock, a in zip(clocks, avrdude_clocks))
    if len(set(clocks)) > 1 and different != (name in KNOWN_CLOCK_DIFFERENCES):
        errors.append(f"{name}: the clock sources are {clocks}, avrdude has {''.join(avrdude_clocks)}")
    return errors


def compare_hv_device(name, part, signature, fuses, masks, lock_mask):
    """Returns the differences between a device for high voltage programming and avrdude."""
    memories = ["fuse"] if "fuse initval" in part or "fuse bitmask" in part else ["lfuse", "hfuse", "efuse"]
    library = {"signature": signature, "lock": lock_mask}
    avrdude = {"signature": [int(value, 0) for value in part["signature"].split()], "lock": [int(part["lock bitmask"], 0)]}
    for memory, fuse, mask in zip(memories, fuses, masks):
        library[memory] = [fuse, mask]
        exists = any(key.startswith(memory + " ") for key in part)
        # avrdude has no default for the AT90S2333.
        avrdude[memory] = [int(part.get(f"{memory} initval", str(fuse)), 0), int(part.get(f"{memory} bitmask", "0xff"), 0)] if exists else [0xFF, 0x00]
    different = {key for key in library if library[key] != avrdude[key]}
    known = {memory for device, memory in KNOWN_DIFFERENCES if device == name}
    return [f"{name}: {key} is {library[key]}, avrdude has {avrdude[key]}" for key in sorted(different ^ known)]


def read_instructions(path):
    """Returns the instructions in a VCD file as strings of 32 bits: the level of MOSI (O) at each rising edge of SCK (C)."""
    bits = ""
    mosi = ""
    for line in path.read_text().split("$enddefinitions $end")[1].splitlines():
        if line in ("0O", "1O"):
            mosi = line[0]
        elif line == "1C":
            bits += mosi
    return [bits[i : i + 32] for i in range(0, len(bits), 32)]


def matches(instruction, pattern):
    """Compares the fixed bits. The letters in a pattern are addresses, data and unused bits."""
    return len(instruction) == len(pattern) and all(p not in "01" or p == i for i, p in zip(instruction, pattern))


# The recordings of high voltage programming have no ISP instructions.
paths = {path.stem: path for path in REFERENCE_DIR.glob("*.vcd") if not path.stem.startswith("HighVoltage-")}
errors = []

devices = read_devices()
parts = {part: read_avrdude(part) for part in {part for part, _ in EXPECTED.values()} | devices.keys()}

for name, library in devices.items():
    part = parts[name]
    avrdude = [int(value, 0) for value in part["signature"].split() + [part["flash size"], part.get("flash page_size", "0")]]
    if library != avrdude:
        errors.append(f"{name}: signature, flash size and page size are {library}, avrdude has {avrdude}")

hv_devices = read_hv_devices()
isp_fuses = read_isp_fuses()
hv_memories = read_hv_memories()
for name in hv_devices.keys() - UNKNOWN_DEVICES:
    part = read_avrdude(name)
    errors += compare_hv_device(name, part, *hv_devices[name])
    errors += compare_memories(name, part, hv_memories[name])
    errors += compare_isp_fuses(name, *isp_fuses[name])

for name in sorted(paths.keys() ^ EXPECTED.keys()):
    errors.append(f"{name}: the reference file or the entry in EXPECTED is missing")

for name in sorted(paths.keys() & EXPECTED.keys()):
    part, expected = EXPECTED[name]
    instructions = [i for i in read_instructions(paths[name]) if i != POLL]
    if len(instructions) != len(expected):
        errors.append(f"{name}: {len(instructions)} instructions, expected {len(expected)}")
    for instruction, expected_name in zip(instructions, expected):
        pattern = re.sub("[.-]", "", parts[part][expected_name])
        if not matches(instruction, pattern):
            errors.append(f"{name}: {instruction} is not '{expected_name}' ({pattern})")

if errors:
    sys.exit("\n".join(f"[ERROR] {error}" for error in errors))
print(f"The instructions, {len(devices)} devices for ISP and {len(hv_devices) - len(UNKNOWN_DEVICES)} devices for high voltage programming match avrdude.")
