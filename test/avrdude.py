#!/usr/bin/env python3
"""
Compares the instructions in the reference files with the instruction patterns of avrdude, a second opinion next to the datasheets.
Usage: ./test/avrdude.py

Copyright Marc Ketel
SPDX-License-Identifier: Apache-2.0
"""

import re
import subprocess
import sys
from pathlib import Path

REFERENCE_DIR = Path(__file__).parent / "reference"

# Poll RDY/~BSY (2545T, page 300, Table 28-17 "Serial programming instruction set"). avrdude has no pattern for this instruction.
POLL = f"{0xF0000000:032b}"

WRITE_FUSES = ["lfuse write", "hfuse write", "efuse write"]
READ_SIGNATURE = ["signature read"] * 3

# The avrdude part and the expected instructions of each reference file, without the polls.
EXPECTED = {
    "ChipErase": ("m48", ["chip_erase"]),
    "EnableSerialProgramming": ("m48", ["pgm_enable"]),
    "EnableSerialProgramming-no-target": ("m48", ["pgm_enable"] * 16),
    "EnableSerialProgramming-retry": ("m48", ["pgm_enable"] * 2),
    # The ATmega48 does not have this instruction.
    "LoadExtendedAddress": ("m2560", ["flash load_ext_addr"]),
    "LoadProgramMemoryPage": ("m48", ["flash loadpage_lo", "flash loadpage_hi"]),
    "ProgrammingSequence": (
        "m48",
        ["pgm_enable"]
        + READ_SIGNATURE
        + ["chip_erase"]
        + ["flash loadpage_lo", "flash loadpage_hi"] * 2
        + ["flash writepage"]
        + ["flash read_lo", "flash read_hi"] * 2
        + WRITE_FUSES
        + ["lock write"],
    ),
    "ReadCalibrationByte": ("m48", ["calibration read"]),
    "ReadFuseBits": ("m48", ["lfuse read", "hfuse read", "efuse read"]),
    "ReadLockBits": ("m48", ["lock read"]),
    "ReadProgramMemory": ("m48", ["flash read_lo", "flash read_hi"]),
    "ReadSignature": ("m48", READ_SIGNATURE),
    "WriteFuseBits": ("m48", WRITE_FUSES),
    "WriteLockBits": ("m48", ["lock write"]),
    "WriteMemoryPage": ("m48", ["flash writepage"]),
}


def read_patterns(part):
    """Returns the patterns of a part, for example {"lfuse read": "0101000000000000xxxxxxxxoooooooo"}."""
    result = subprocess.run(["avrdude", "-p", f"{part}/S"], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, check=True)
    patterns = {}
    memory = ""
    for line in result.stdout.splitlines():
        if match := re.match(r'\s*memory "(\w+)"', line):
            memory = match[1] + " "
        elif match := re.match(r'\s*(\w+)\s*= "([01xaio.-]+)";', line):
            patterns[memory + match[1]] = re.sub("[.-]", "", match[2])
    return patterns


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


patterns = {part: read_patterns(part) for part in ("m48", "m2560")}
paths = {path.stem: path for path in REFERENCE_DIR.glob("*.vcd")}
errors = []

for name in sorted(paths.keys() ^ EXPECTED.keys()):
    errors.append(f"{name}: the reference file or the entry in EXPECTED is missing")

for name in sorted(paths.keys() & EXPECTED.keys()):
    part, expected = EXPECTED[name]
    instructions = [i for i in read_instructions(paths[name]) if i != POLL]
    if len(instructions) != len(expected):
        errors.append(f"{name}: {len(instructions)} instructions, expected {len(expected)}")
    for instruction, expected_name in zip(instructions, expected):
        pattern = patterns[part][expected_name]
        if not matches(instruction, pattern):
            errors.append(f"{name}: {instruction} is not '{expected_name}' ({pattern})")

if errors:
    sys.exit("\n".join(f"[ERROR] {error}" for error in errors))
print("All instructions match the patterns of avrdude.")
