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

To dump the ROM from a real SE via BlueSCSI, see
[docs/dumping-the-se-rom.md](docs/dumping-the-se-rom.md).

## Code layout

- **[engine/](engine/)** — the combat engine: discrete Beats, charge
  accumulation, the damage pipeline, mitigation. Portable C. `make test`.
- **[core/](core/)** — headless game logic: Stats, Gear/Affixes, Gems, Loadout,
  crafting Currency, loot, enemies, and the Run state machine. Portable C.
  `make test`. See [docs/core-architecture.md](docs/core-architecture.md).
- **[src/main.c](src/main.c)** — the Mac Toolbox app (currently the bring-up
  window). The UI layer that will drive the engine + core lives here.

## Status

- ✅ Toolbox "Hello, System 6" app builds to `GetGeared.dsk`
- ✅ Combat engine — built, tested (`engine/`, 7 assertions)
- ✅ Game-logic core — built, tested (`core/`, 75 assertions)
- ⏭️ Next: persist a Run (save/resume), then wire the core to Mac UI screens

Run all logic tests: `cd engine && make test` and `cd core && make test`.
