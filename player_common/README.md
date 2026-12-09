# Shared player metadata and titles

These identical GPL-3.0-or-later headers are used by UzePSG, UzeVBP, UzeGBP,
UzeWSP and UzePOKEY. The canonical copy is maintained in UzePSG; copies are
included in each repository so every player builds independently.

`vgm_metadata.h` reads any of the eleven GD3 fields through a supplied byte
reader. Track, game, system and composer fields therefore use the same bounds
checks and UTF-16LE-to-font conversion for every VGM sound chip. Empty or
invalid metadata lets the caller retain its filename fallback. No heap or
persistent buffer is allocated. The caller supplies an output buffer.

`title_scroll.h` is independent of file format. It uses an 18-column title,
a 120-frame initial hold, an eight-frame scroll interval and a three-space gap.
The player owns the four counter bytes and chooses AVR or SPI RAM for its title.
NSF/SID/SAP metadata adapters can also use this scroller without a GD3 parser.

The format reference is the [GD3 v1.00 specification](https://www.smspower.org/uploads/Music/gd3spec100.txt).

From UzePSG, synchronize or verify the other repositories with:

```sh
tools/sync-player-common.sh --write ../UzeVBP ../UzeGBP ../UzeWSP ../UzePOKEY
tools/sync-player-common.sh --check ../UzeVBP ../UzeGBP ../UzeWSP ../UzePOKEY
```

Only metadata decoding and presentation timing are shared. Chip registers,
command dispatch, cycle-sensitive mixing, SPI-stream ownership and memory
layout remain with the individual player.

Run the canonical metadata and scroll checks with `make -C default test-common`.
