# Dumping the Macintosh SE ROM (for Mini vMac)

Mini vMac needs a ROM image (`vMac.ROM`) to emulate the Mac. The cleanest,
most legitimate source is to dump it from your own SE. This runbook covers the
**BlueSCSI** path, for an SE that boots System 6.0.8 from a SCSI hard drive.

The actual ROM read (CopyRoms) takes seconds — the work is moving files to and
from a 1987 machine with no USB/networking. With BlueSCSI, the disk images on
the SD card *are* the SE's hard drives, so you edit them from your PC.

## The round trip

```
PC: put CopyRoms onto a writable BlueSCSI volume
        |  (SD card into SE)
        v
SE: boot, run CopyRoms -> saves the ROM file onto that volume
        |  (SD card back into PC)
        v
PC: pull the ROM file out -> rename vMac.ROM -> place next to Mini vMac
```

## Gotcha: the scratch volume must be properly initialized

A raw HFS image won't mount on real hardware unless it has an Apple partition
map + driver. Easiest way to avoid that: let the **SE itself initialize** a
fresh blank image (it writes the correct structure), then reuse that volume as
your permanent transfer disk.

## Steps

### 1. Make a scratch transfer volume (one-time)

- On the SD card, add a second BlueSCSI image (~32 MB) on a **free SCSI ID**
  (not the boot drive's ID), named per the BlueSCSI image-naming convention
  (`HD<id>_512.hda` — confirm the exact format for your firmware on the
  [BlueSCSI wiki](https://github.com/BlueSCSI/BlueSCSI-v2/wiki)).
- Boot the SE. It sees an uninitialized disk and offers to **initialize** it —
  let it. You now have a writable Mac-formatted volume to reuse forever.

### 2. Put CopyRoms onto the volume (from WSL)

- Download **CopyRoms** from the Gryphel Mini vMac "extras" page. It arrives as
  MacBinary/StuffIt (it has a resource fork).
- Copy it into the image with forks intact, using `hfsutils` in WSL:

```bash
sudo apt install -y hfsutils         # one-time
hmount  HD<id>_512.hda               # mount the image
hcopy -m CopyRoms.bin :CopyRoms      # -m preserves the MacBinary forks
humount
```

(GUI alternative on Windows: HFSExplorer — but its HFS *write* support is
unreliable; prefer hfsutils.)

### 3. Run CopyRoms on the SE

- SD card back into the BlueSCSI, boot the SE, double-click **CopyRoms**, and
  save the ROM image onto the writable scratch volume. Shut down.

### 4. Extract the ROM (back in WSL)

```bash
hmount HD<id>_512.hda
hdir                                 # find the ROM file's name
hcopy -r ":The ROM File" vMac.ROM    # -r = raw data fork (ROM has no resource fork)
humount
```

- Place `vMac.ROM` next to your Mini vMac executable, matching the variant
  (SE ROM with the SE build, Plus ROM with the Plus build).

## Notes

- Pick scratch SCSI IDs that don't collide with the boot drive. If BlueSCSI
  *is* the boot drive, just add a second image file at another ID.
- The same transfer volume works in reverse for getting future builds onto the
  SE: `hcopy -m GetGeared.bin :GetGeared` into the image, then run it on the SE.
- Reaching the WSL build output from Windows:
  `\\wsl.localhost\<distro>\home\jptacek\github\Get-Geared\build\`
