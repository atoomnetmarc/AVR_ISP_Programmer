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


paths = {path.stem: path for path in REFERENCE_DIR.glob("*.vcd")}
errors = []

devices = read_devices()
parts = {part: read_avrdude(part) for part in {part for part, _ in EXPECTED.values()} | devices.keys()}

for name, library in devices.items():
    part = parts[name]
    avrdude = [int(value, 0) for value in part["signature"].split() + [part["flash size"], part.get("flash page_size", "0")]]
    if library != avrdude:
        errors.append(f"{name}: signature, flash size and page size are {library}, avrdude has {avrdude}")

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
print(f"The instructions and {len(devices)} devices match avrdude.")
