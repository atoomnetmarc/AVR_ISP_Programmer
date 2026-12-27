#!/bin/bash
#
# Size test: checks that a small program with the library fits in an ATmega48.
# Usage: ./test/size.sh
#
# Copyright Marc Ketel
# SPDX-License-Identifier: Apache-2.0
set -e

TEST_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUTPUT_DIR="$(mktemp -d)"
trap 'rm -r "$OUTPUT_DIR"' EXIT

# Use the compiler of the example project. Other GCC versions make other inlining choices.
cd "$TEST_DIR/../examples/ATmega48"
pio pkg install > "$OUTPUT_DIR/install.log"

for optimization in -Og -Os; do
    pio pkg exec -- avr-gcc -mmcu=atmega48 -DF_CPU=1000000L "$optimization" -Wl,--defsym=__TEXT_REGION_LENGTH__=4096 -Iinclude -I../../include -o "$OUTPUT_DIR/size.elf" "$TEST_DIR/size.c"
    pio pkg exec -- avr-size "$OUTPUT_DIR/size.elf"
done

echo "The program fits in the flash of an ATmega48."
