{{Gameinfo
|title          = UzePSG
|image          = Image:UzePSGScreen.png
|caption        = Multi-system PSG music player for Uzebox
|genres         =
|genre          = Music Player / Utility
|developers     =
|developer      = Lee Weber (D3thAdd3r)
|code licenses  =
|code license   = [[Image:Gplv3.png|GNU General Public License version 3]] <span style="color:red"><br/>or (at your option) any later version.</span>
|media licenses =
|media license  =
|engines        =
|engine         = Uzebox 3.0
|video modes    =
|video mode     = 3
|latest release =
|release date   = 9/28/25
|languages      =
|language       = English
}}

'''UzePSG''' is a multi-system programmable sound generator music player for the Uzebox.

It plays compatible VGM music using sound emulation for the SN76489 and AY-3-8910/YM2149 chip families.

These sound chips were used by systems including the Sega Master System, ColecoVision, IBM PCjr, Tandy 1000, ZX Spectrum, MSX, and Atari ST.

VGM files are loaded from an SD card into SPI expansion RAM and played using a custom sound synthesizer designed for the ATmega644.

No desktop conversion or writable music database is required. Compatible uncompressed VGM files can be copied directly to the SD card and selected from the built-in file browser.

==Current Features==

* Plays compatible PSG VGM music
* SN76489-compatible sound emulation
* AY-3-8910 and YM2149-compatible sound emulation
* Native approximately 15.72 kHz audio output
* Tone-channel synthesis
* Periodic and white-noise generation
* AY/YM tone and noise mixing
* AY/YM hardware-envelope support
* VGM clock detection
* VGM timing command support
* VGM loop playback
* Direct playback without desktop conversion
* FAT16 and FAT32 SD-card support
* Root-directory and subdirectory browsing
* Pause, play, and fast-forward controls
* Scrolling GD3 track titles, with filename fallback
* Bounded browser text and cleared previews
* Playback timer
* SNES controller support
* Super Mouse cursor support
* Automatic SPI RAM capacity detection
* Support for 128 KiB and larger SPI RAM configurations

==VGM Compatibility==

UzePSG is intended for uncompressed VGM files containing register writes for one of the supported PSG families.

Supported sound hardware includes:

* SN76489
* SN76489-compatible PSG variants
* AY-3-8910
* YM2149

Compatibility can depend on:

* VGM version
* Sound-chip clock information
* Commands used by the file
* Available SPI RAM
* File size
* Whether the song uses additional sound hardware
* Whether the file is compressed
* Hardware-specific behavior expected by the original system

The following are not currently supported by the attached source:

* Compressed VGZ playback
* Sound chips other than the supported PSG families
* Mixing SN76489 and AY/YM sound together within one song
* Game Gear stereo-positioning commands
* PCM or sample-based sound hardware
* Native tracker or computer music formats

The file browser may display files with a VGZ extension, but compressed VGZ data is not decompressed. VGZ files must first be converted or decompressed into ordinary VGM files.

VGM files containing commands for unsupported sound chips may not play correctly.

==Sound Chip Support==

===SN76489===

The SN76489 sound core provides:

* Three square-wave tone channels
* One noise channel
* Per-channel attenuation
* Periodic noise
* White noise
* Programmable tone and noise frequencies

This sound-chip family was commonly used in Sega, Coleco, IBM PCjr, Tandy, and other systems.

===AY-3-8910 and YM2149===

The AY/YM sound core provides:

* Three programmable tone channels
* Shared noise generation
* Independent tone and noise channel enabling
* Per-channel volume
* Hardware-envelope volume control
* Programmable envelope shapes and periods

This sound-chip family was commonly used in the ZX Spectrum 128, MSX, Atari ST, Amstrad CPC, and other computers and consoles.

Audio is generated at approximately 15.72 kHz, matching the normal Uzebox audio output rate.

==Controls==

* '''D-pad''' — Move the cursor
* '''R shoulder button''' — Move the cursor more slowly
* '''Super Mouse movement''' — Move the cursor
* '''Y''' — Activate the selected control
* '''Super Mouse left button''' — Activate the selected control
* '''START + SELECT + Y + B''' — Reset the Uzebox

The functional player controls include:

* Pause
* Play
* Fast-forward
* File browser

Fast-forward operates at approximately twice normal speed while its control is held.

The interface also contains controls reserved for previous, restart, next, volume, and preference functions. Some of these are incomplete in the attached source snapshot.

==Hardware Requirements==

* Uzebox with an ATmega644
* Uzenet-compatible SPI expansion RAM
  ** 128 KiB minimum
  ** Larger SPI RAM configurations support larger VGM files
* FAT16 or FAT32 SD card
* Uzebox bootloader or ISP programmer

The selected VGM file is loaded into SPI RAM before playback.

The maximum supported file size depends on the installed SPI RAM capacity. Larger expansion RAM configurations permit larger songs.

==SD Card Layout==

Copy only <code>UZEPSG.UZE</code> to the SD-card root. The padded ROM contains a bundled VGM through packrom's <code>dependency=</code> support and starts playing it automatically. No separate runtime music or data file is required.

Additional uncompressed VGM files may optionally be selected with the file browser. Files must fit in the detected SPI RAM after the player's reserved space.

==Building==

Place the project under:

<pre>
uzebox-master/demos/UzePSG/
</pre>

Navigate to:

<pre>
cd uzebox-master/demos/UzePSG/default
</pre>

===Default build===

<pre>
make
</pre>

Use the unmodified upstream Uzebox kernel with channel-free mixer support (commit 0d8af44 or later). The Makefile enables <code>NO_CHANNELS=1</code> for the custom mixer.

This builds the UzePSG program and packages it with <code>vgm/ST-WOD-1.VGM</code> as:

<pre>
UzePSG.uze
</pre>

===Clean build===

<pre>
make clean
make
</pre>

The resulting UzePSG.uze file can be copied to the SD card and launched using the Uzebox bootloader.

To embed another compatible VGM at build time, run <code>make BUNDLED_VGM=/path/to/song.vgm</code>. The VGM is an input to packaging; deploy only the resulting <code>UZEPSG.UZE</code>.

==Emulation==

UzePSG can be tested in emulators that support Uzebox SPI expansion RAM and SD-card access.

* [https://github.com/Jubatian/cuzebox CUzeBox]
* [https://github.com/weber21w/cuzebox-8266 CUzeBoxESP8266]

The configured emulated SPI RAM capacity determines the largest VGM file that can be loaded.

The emulated SD directory only needs <code>UZEPSG.UZE</code>; its bundled VGM is loaded from the same file.

==ROM==

[https://uzebox.org/forums/viewtopic.php?t=11750 Download UzePSG from the Uzebox forums]

==Source==

<!-- Add the UzePSG source repository link here. -->

==Credits==

* '''Lee Weber (D3thAdd3r)''' — UzePSG development and PSG sound emulation
* '''Alec Bourque''' — Uzebox kernel and original mixer infrastructure

==Development Notes==

UzePSG uses a custom sound mixer because the standard Uzebox audio channels cannot directly reproduce VGM register logs for the supported PSG hardware.

The player loads the selected VGM file into SPI expansion RAM and processes its register writes and timing commands during playback.

Rendering is reduced while the next audio buffer is generated, allowing PSG synthesis and the graphical player interface to operate together within the CPU and memory limits of the ATmega644.

[[Category:Applications]]
[[Category:Music]]
[[Category:Uzebox software]]
[[Category:Games licensed under the GNU GPL v3]]
[[Category:Free software]]
