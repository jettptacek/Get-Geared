#!/usr/bin/env bash
#
# Build the Retro68 cross-compiler toolchain (one-time, ~20-40 min).
#
# Prerequisites (run once, needs sudo). NOTE: ruby is required -- without it
# the Multiversal Toolbox headers are silently skipped and no Mac app can build.
#   sudo apt update && sudo apt install -y cmake bison flex texinfo ruby \
#     libgmp-dev libmpfr-dev libmpc-dev libboost-all-dev
#
# Assumes the Retro68 sources are cloned (with submodules) at $RETRO68_SRC.
#   git clone --recurse-submodules https://github.com/autc04/Retro68.git ~/Retro68
#
set -euo pipefail

RETRO68_SRC="${RETRO68_SRC:-$HOME/Retro68}"
RETRO68_BUILD="${RETRO68_BUILD:-$HOME/Retro68-build}"

if [ ! -x "$RETRO68_SRC/build-toolchain.bash" ]; then
    echo "Retro68 sources not found at: $RETRO68_SRC" >&2
    echo "Clone them first:" >&2
    echo "  git clone --recurse-submodules https://github.com/autc04/Retro68.git $RETRO68_SRC" >&2
    exit 1
fi

mkdir -p "$RETRO68_BUILD"
cd "$RETRO68_BUILD"

# Builds binutils + gcc for m68k-apple-macos (and powerpc) into ./toolchain.
"$RETRO68_SRC/build-toolchain.bash"

echo
echo "Toolchain built at: $RETRO68_BUILD/toolchain"
echo "Now build the app:   ./build-mac.sh"
