#!/bin/bash
#
# Regression test: records the pins of every library function and compares them
# with the VCD files in test/reference.
# Usage: ./test/run.sh           Compare with the reference files.
#        ./test/run.sh --update  Replace the reference files.
#
# Copyright Marc Ketel
# SPDX-License-Identifier: Apache-2.0
set -e

TEST_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
OUTPUT_DIR="$(mktemp -d)"
trap 'rm -r "$OUTPUT_DIR"' EXIT

mkdir "$OUTPUT_DIR/vcd"
gcc -Wall -Wextra -Werror -I"$TEST_DIR" -I"$TEST_DIR/../include" -o "$OUTPUT_DIR/test" "$TEST_DIR/test.c"
"$OUTPUT_DIR/test" "$OUTPUT_DIR/vcd"
gcc -Wall -Wextra -Werror -I"$TEST_DIR/high-voltage" -I"$TEST_DIR/../include" -o "$OUTPUT_DIR/high-voltage" "$TEST_DIR/high-voltage/test.c"
"$OUTPUT_DIR/high-voltage" "$OUTPUT_DIR/vcd"

# The library also compiles with a single device.
for device in AT90S1200 ATMEGA48; do
    gcc -Wall -Wextra -Werror -fsyntax-only -I"$TEST_DIR" -D"AVR_ISP_PROGRAMMER_$device" "$TEST_DIR/../include/AvrIspProgrammer.h"
done

if [ "$1" = "--update" ]; then
    cp "$OUTPUT_DIR/vcd/"*.vcd "$TEST_DIR/reference/"
    echo "Reference files updated."
elif diff -rq "$TEST_DIR/reference" "$OUTPUT_DIR/vcd"; then
    echo "All recordings are equal to the reference files."
else
    echo "[ERROR] The pins behave differently from the reference files."
    exit 1
fi
