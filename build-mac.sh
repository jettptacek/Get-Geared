#!/usr/bin/env bash
#
# Build the Get Geared Mac SE application using the Retro68 toolchain.
# Run setup-toolchain.sh first (one-time). Outputs GetGeared.dsk in build/,
# which you mount in Mini vMac (System 6.0.8) to run.
#
set -euo pipefail

RETRO68_BUILD="${RETRO68_BUILD:-$HOME/Retro68-build}"
TOOLCHAIN_FILE="$RETRO68_BUILD/toolchain/m68k-apple-macos/cmake/retro68.toolchain.cmake"

if [ ! -f "$TOOLCHAIN_FILE" ]; then
    echo "Retro68 m68k toolchain file not found at:" >&2
    echo "  $TOOLCHAIN_FILE" >&2
    echo "Build the toolchain first: ./setup-toolchain.sh" >&2
    echo "(If it built to a different path, set RETRO68_BUILD to point at it.)" >&2
    exit 1
fi

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
BUILD_DIR="$SCRIPT_DIR/build"

mkdir -p "$BUILD_DIR"
cd "$BUILD_DIR"
cmake "$SCRIPT_DIR" -DCMAKE_TOOLCHAIN_FILE="$TOOLCHAIN_FILE"
cmake --build . -- -j"$(nproc)"

echo
echo "Artifacts:"
ls -1 "$BUILD_DIR"/GetGeared.* 2>/dev/null || true
echo
echo "Mount GetGeared.dsk in Mini vMac running System 6.0.8 to launch it."
