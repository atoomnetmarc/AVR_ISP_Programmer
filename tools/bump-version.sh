#!/bin/bash
#
# Bump the calendar version (YYYY.MM.Micro) in library.json.
# In a new month, the version becomes the current YYYY.MM with Micro 1.
# In the same month, Micro goes up by 1. Idempotent: when the version already
# differs from the one in the last commit, it does nothing.
# Usage: ./tools/bump-version.sh
#
# Copyright Marc Ketel
# SPDX-License-Identifier: Apache-2.0
set -e

ROOT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
VERSION_FILE="$ROOT_DIR/library.json"

read_version() {
    sed -nE 's/.*"version": "([0-9]{4}\.[0-9]{2}\.[0-9]+)".*/\1/p' | head -n 1
}

CURRENT_PREFIX="$(date +%Y.%m)"
FILE_VERSION="$(read_version < "$VERSION_FILE")"

if [ -z "$FILE_VERSION" ]; then
    echo "[ERROR] Could not read the YYYY.MM.Micro version from $VERSION_FILE"
    exit 1
fi

COMMITTED_VERSION="$(git -C "$ROOT_DIR" show HEAD:./library.json | read_version)"

if [ "${FILE_VERSION%.*}" != "$CURRENT_PREFIX" ]; then
    NEW_VERSION="$CURRENT_PREFIX.1"
elif [ "$FILE_VERSION" = "$COMMITTED_VERSION" ]; then
    NEW_VERSION="$CURRENT_PREFIX.$((${FILE_VERSION##*.} + 1))"
else
    echo "Version already bumped since the last commit ($FILE_VERSION)."
    exit 0
fi

sed -i "s/\"version\": \"$FILE_VERSION\"/\"version\": \"$NEW_VERSION\"/" "$VERSION_FILE"

echo "Version bumped from $FILE_VERSION to $NEW_VERSION."
