# UzePSG — SN76489 / AY-3-8910 (YM2149) VGM Player for Uzebox

A lightweight **PSG VGM player** for **Uzebox** that emulates **up to 2× SN76489 and 2× AY-3-8910/YM2149 simultaneously**, streaming **.VGM** from **SPI RAM** while mixing audio in real time. The SD card is used only to **load/fill SPI RAM**, not for direct playback.

> **Status:** Working VGM player (dual-chip capable). **VGZ (gzip) not yet implemented**.

---

## Features

- **Chips supported (dual):** up to **2× SN76489** (3 tone + noise each) and **2× AY-3-8910/YM2149** (3 tone + shared noise + envelope each).
- **Auto-detect dual setups:** via VGM header bit-30 **and** observed writes (“seen” flags).
- **Real-time VGM parser:** SN (`0x50`), AY#0/AY#1 (`0xA0/0xA1`), waits (`0x61/0x62/0x63/0x70..0x7F`), end (`0x66`), fast skip for data blocks.
- **SPI-RAM streaming path** with small read-ahead cache; **all positions are file-relative** for reliable reloads.
- **Per-frame mixer** at Uzebox line rate with optional dual-mix autogain and light soft-knee to reduce clipping.
- File browser UI with bounded text, pause/play/FF, on-screen timer, master volume.
- Scrolling GD3 track titles, with filename fallback.
- Single padded `.uze` containing its bundled VGM; no separate runtime data file required.

## Systems this can play VGM for (PSG-only titles)

> Listed systems use **SN76489 family** or **AY-3-8910/YM2149 family** as their audio hardware.
> We **exclude** systems where the music requires another non-PSG chip (e.g., FM synths).

**SN76489 / 96 family**
- **Sega SG-1000 / SC-3000**
- **Sega Master System / Mark III** (PSG; **FM module off / not required**)
- **Sega Game Gear** (PSG core with stereo panning)
- **ColecoVision**
- **TI-99/4A**
- **BBC Micro (Model B / Master)**
- **IBM PCjr / Tandy 1000** (“Tandy 3-voice”, SN-compatible)

**AY-3-8910 / YM2149 family (incl. AY-3-8912/14)**
- **ZX Spectrum 128/+2/+3** (AY-3-8912)
- **Amstrad CPC 464/664/6128** (AY-3-8912)
- **MSX (base PSG)** — AY/YM PSG **without FM/SCC expansions**
- **Atari ST (ST/STF/STM)** (YM2149; base PSG-only titles)
- **Oric-1 / Atmos** (AY-3-8912)
- **Vectrex** (AY-3-8912)
- **Intellivision** (AY-3-8914)
- **Tatung Einstein** (AY-3-8910)
- **Amstrad PCW** (AY-3-8912)

*If a VGM uses only these PSGs (and optional dual instances), UzePSG can play it. VGMs that include other chips (e.g., Yamaha FM/OPN, custom DACs) are out of scope.*

## Requirements

- **Uzebox** with **≥64 KiB SPI RAM** (≥128 KiB recommended for larger VGMs)
- SD card (FAT) with **Petit FatFs**
- **AVR-GCC** toolchain compatible with Uzebox

## Building

Place the repository at `uzebox-master/demos/UzePSG/` and use the unmodified upstream Uzebox kernel with channel-free mixer support (commit `0d8af44` or later). The Makefile sets `NO_CHANNELS=1` for the custom mixer.

```sh
make -C default
```

A packrom build with `dependency=` support embeds `vgm/ST-WOD-1.VGM` after the padded program in `default/UzePSG.uze`. To choose another compatible source VGM:

```sh
make -C default BUNDLED_VGM=/path/to/song.vgm
```

## Usage

Copy only **`UZEPSG.UZE`** to the SD-card root and launch it. The bundled track plays automatically. No separate music or data files are required. The included track needs at least 128 KiB SPI RAM.

The file browser can also select optional uncompressed VGM files already on the SD card. Playback streams from SPI RAM after loading. Controls include pause/play/FF and master volume; the timer shows **MM:SS:ff**.

## Technical Notes

- **Mixer rate:** `262 × 60 = 15 720 Hz`.
- **Clocks:** Read from VGM header (bit-30 = dual). Zero clocks fall back to defaults.
- **Timing:** 44.1 kHz waits → 15.72 kHz samples with fixed-point carry; tempo scaling via `tempo_q8_8`.
- **Dual handling:** Header advertises; “seen” writes confirm; small autogain when multiple chips are active.
- **Amplitude law:** AY vs YM2149 tables; optional dual half-gain tables; soft-knee safety limiter.

## Roadmap

- **VGZ** (gzip) decompression
- Per-song gain suggestion from header
- Optional DC-block / alternate clip curves
- Playlists & UI polish

## License

**GPL-3.0**.

## Shared metadata and title display

The identical headers in [`player_common/`](player_common/README.md) are shared with UzePSG, UzeVBP, UzeGBP, UzeWSP and UzePOKEY. VGM files use the same bounds-checked GD3 reader; metadata-free files fall back to their selected filename. Titles use an 18-column field, a 120-frame initial hold, one step per eight frames, and a three-space wrap gap. The common code allocates no persistent text buffer; each player retains its own storage and audio path.

## Shared networking

Open the SD browser and press **R** to browse the player’s UNFS music mount.
Use UNTool to configure the saved Wi-Fi/account/TLS connection. Search includes
filenames, embedded GD3 metadata and curated server descriptions; for example,
`author:alice` or `game:demo`. Transfers pause audio and validate packet and file
checksums. Cancelling a partial download reloads the bundled fallback.

`make -C default PLAYER_NETWORK=0` omits networking and its UART buffers.
The default uses 115200 baud temporarily; `PLAYER_NETWORK_BAUD=9600` keeps the
saved baud. Build flags, the PCM backend, GD3 decoding, title scrolling and the
network browser are maintained together in [player_common](player_common/README.md).
Every repository includes its own copy and builds with the unmodified upstream
kernel. Deploy only the padded `.uze`; packrom appends its bundled data using
`dependency=`. No separate runtime data file is required.

## Keyboard, mouse and joypad input

Port 1 accepts a joypad or SNES/Hyperkin mouse. Port 2 accepts an Uzebox keyboard
interface, or a second joypad/mouse. Mouse buttons and movement work on either
port; a mouse on port 1 can be used with the keyboard on port 2.

- **Arrows:** move the pointer; **Enter/Space:** activate the pointed control.
- **O:** open the bundled/SD browser; **Escape:** close the browser or cancel.
- **N:** open Network from the SD browser. In Network, **S** opens search
  and **Page Up/Page Down** change pages. Type the query directly; **Enter**
  accepts, **Backspace/Delete** erases, and **Escape** restores the old query.
- Shift and Caps Lock work for text, including punctuation such as `author:`.

Keyboard polling runs once per VSync and cannot relatch the controller bus
between a mouse's standard and extended words. Mouse events use separate UI
bits so a click cannot also become joypad X/A. The input implementation and
decoder are shared in `player_common/player_input.*` and `player_keyboard.*`.
Only the single padded `.uze` is needed on the SD card.
