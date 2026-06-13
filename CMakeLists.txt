cmake_minimum_required(VERSION 3.10)  # Retro68 needs >=3.9; 3.10 silences a deprecation warning

# Get Geared - a PvE auto-battler for the Macintosh SE (System 6.0.8).
# Built with the Retro68 cross-compiler. Configure with the Retro68
# m68k toolchain file (see build-mac.sh), which provides add_application().
project(GetGeared C)

# add_application() is defined by the Retro68 toolchain file. It produces
# GetGeared.bin (MacBinary), GetGeared.dsk (a mountable disk image), and
# GetGeared.APPL (the bare application) in the build directory.
add_application(GetGeared
    src/main.c
)
