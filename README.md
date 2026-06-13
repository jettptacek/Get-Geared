# Get Geared

A single-player, PvE auto-battler for the **Macintosh SE** (System 6.0.8). You
build a Diablo/PoE-style character by gearing up between encounters; combat
resolves automatically on a beat-based timeline.

- **Platform:** Macintosh SE, 68000, System 6.0.8, 512×342 1-bit display
- **Toolchain:** [Retro68](https://github.com/autc04/Retro68) (GCC cross-compiler)
- **Design:** see [CONTEXT.md](CONTEXT.md) (glossary) and [docs/adr/](docs/adr/) (decisions)

## Building

### 1. Prerequisites (one-time, needs sudo)

```bash
sudo apt update && sudo apt install -y cmake bison flex texinfo ruby \
  libgmp-dev libmpfr-dev libmpc-dev libboost-all-dev
```

### 2. Clone + build the Retro68 toolchain (one-time, ~20–40 min)

```bash
git clone --recurse-submodules https://github.com/autc04/Retro68.git ~/Retro68
./setup-toolchain.sh
```

### 3. Build the app

```bash
./build-mac.sh
```

This produces `build/GetGeared.dsk`, a disk image you mount in
[Mini vMac](https://www.gryphel.com/c/minivmac/) running System 6.0.8. (You must
supply your own Mac SE ROM and a System 6.0.8 disk image.) Copy the built
application to a floppy/HD image to run it on real SE hardware.

## Status

Bring-up: a Toolbox "Hello, System 6" app ([src/main.c](src/main.c)) that opens a
window and runs an event loop. Next: the deterministic combat engine.
