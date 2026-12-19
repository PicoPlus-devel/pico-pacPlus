# CHANGELOG

**v0.8** adds support for the Adafruit Fruit Jam Touch Deck and the PicoPocket handhelds, extends the volume setting to more boards, lets USB controllers recover by themselves when they briefly stop responding, and fixes a picture that could freeze on boards with a Raspberry Pi Pico (RP2040).

**pico-pacPlus** is a Magnavox Odyssey² / Philips VideoPac (G7000) emulator for RP2040 and RP2350 boards. Cartridge dumps are loaded straight from an SD card, video and audio go out over HDMI or DVI, and USB, directly wired NES/SNES and Wii Classic controllers all work — as does a USB keyboard, which many Odyssey² titles need. Besides HDMI, LCD screens are supported, starting with the Fruit Jam Touch Deck and the PicoPocket handhelds.

Release notes are below, newest first. [Binaries for every board configuration are at the end of this page](#downloads___).

# Getting started

1. Format an SD card as FAT32 (recommended) or exFAT and copy your cartridge dumps (`.bin`) to `/roms/O2E`. Subdirectories are supported.
2. Copy the Odyssey² BIOS to `/bios/o2rom.bin` on the same card. It is not distributed with the emulator and has to be supplied by you; without it, games fail to load.
3. Pick the `.uf2` for your board from the [table at the bottom of this page](#downloads___), hold **BOOTSEL** while connecting the board over USB, and copy the file to the drive that appears. The board reboots into the emulator by itself.
4. Optionally extract the [metadata pack](#downloads___) to the root of the card for box art and descriptions.

[Full setup instructions are in the readme](https://github.com/PicoPlus-devel/pico-pacPlus#setup-overview). For board-by-board wiring, display modes, PCB designs and 3D-printable cases, see the [pico-infonesPlus documentation](https://github.com/PicoPlus-devel/pico-infonesPlus#setup) — the supported boards and their pinouts are identical between the two projects, only the firmware differs.

> [!IMPORTANT]
> Both RP2040 (Pico 1) and RP2350 (Pico 2 and variants) boards are supported. RP2350 is recommended: a few games show minor visual glitches on RP2040.

> [!NOTE]
> Upgrading from an earlier version only means flashing the new `.uf2`. When updating to v0.6 the settings return to their defaults once; after that your screen mode, colours and other preferences carry over again.


# v0.8

## What's new

- **Adafruit Fruit Jam Touch Deck.** The emulator now runs on an Adafruit Fruit Jam with the [Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) display instead of a monitor. Sound comes from the speaker or the headphone jack of the Fruit Jam. See [Fruit Jam Touch Deck](https://github.com/PicoPlus-devel/pico-pacPlus#fruit-jam-touch-deck).
- **PicoPocket and PicoPocket Royale.** The emulator now runs on these handhelds, with a Raspberry Pi Pico 2 or a Raspberry Pi Pico, using their own display, buttons and speaker. If the colors look wrong, switch on Invert Colors in the settings menu. See [PicoPocket and PicoPocket Royale](https://github.com/PicoPlus-devel/pico-pacPlus/blob/main/README.md#picopocket-and-picopocket-royale).
- **USB controllers.** A USB controller that briefly stopped responding stayed unresponsive until it was plugged in again. It now recovers by itself.
- **Volume.** *Fruit Jam Volume Control* in the settings menu is now called *Volume* and also sets the level of the PicoPocket handhelds and the audio jack of the Olimex RP2040-PICO-PC. A short tune plays while it is selected, so you can hear the level. START + LEFT/RIGHT changes it during a game, as on the Fruit Jam.

## Fixes

- **Boards with a Raspberry Pi Pico (RP2040):** a fault in the video output could make the picture freeze. It was found in the Game Boy emulator, which uses the same video code.

# v0.7_bl

This version is built for [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader) only, and is included in its SD-card archive. It has no release of its own: without pico-bootLoader, keep using v0.7.

## What's new

- **Attract mode.** pico-bootLoader's new attract mode can now start the emulator with a random cartridge from `/roms/O2E`. Attract mode answers the cartridge's *SELECT GAME* prompt. Press any button to play that game yourself.

## Changes

- Built with Pico SDK 2.3.1. This leaves a little more memory free, about 0.4 KB.
- On boards with HSTX video and no PSRAM, a progress bar is now shown while a game is written to flash, instead of a blank screen.

# v0.7

## What's new

- **Pico Computer 3.** The emulator now runs on the [Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3): HDMI, sound through HDMI or the audio jack, USB controllers and a USB keyboard, PSRAM, and NES or SNES controllers and a Wii Classic controller on the I/O header. The pin assignment may still change. See [Pico Computer 3](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3) in the pico-infonesPlus readme. Thanks to javavi.
- **PCB for the Waveshare RP2350-PiZero.** The emulator now runs on a PCB for the Waveshare RP2350-PiZero, designed by szuping: HDMI, sound through HDMI or the audio jack, a USB controller on the PIO-USB port, NES and SNES controller ports, and a socket for an ESP32 module that connects Bluetooth controllers through [BlueRetro](https://github.com/darthcloud/blueretro). The PCB design is not yet available. See [PCB with Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) in the pico-infonesPlus readme.

## Changes

- **NES and SNES controllers on the controller ports are now read with the same timing as a real console**, on all boards. Thanks to javavi.
- Under pico-bootLoader, the settings menu entry that goes back to the bootloader is now called **Return to boot loader**.
- **Pico Computer 3** (updated 15 November 2026): the NES and SNES controllers on the I/O header moved to other pins. See [Pico Computer 3](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3) in the pico-infonesPlus readme for the new pins, and download `picoPacPlus_PicoComputer3_arm.uf2` again.

## Fixes

- **The picture no longer drops out in DVI mode.** On boards with HSTX video, with *Display Mode* set to DVI, the picture could randomly drop out.
- **No more flickering lines in DVI mode.** On boards with HSTX video, with *Display Mode* set to DVI, now and then a single line was shown shifted to the right for one frame.

# v0.6.2

## Changes

- **USB keyboard in the menus.** Enter selects and Esc goes back.

## Fixes

- **USB controllers and keyboards on the Adafruit Fruit Jam and other boards with PIO-USB are now found at every start.** On boards with an older RP2350 chip they were often not detected.

# v0.6.1

## What's new

- **PicoNES PCB with SNES controller ports.** PCB design v2.8, designed by John Edgar Park ([johnedgarpark](https://twitter.com/johnedgarpark)), has two SNES controller ports, so original SNES controllers plug in without an adapter cable. The Gerber file `pico_nesPCB_v2.8_SNES_PORTS.zip` is attached below. See [Custom PCBs](https://github.com/PicoPlus-devel/pico-pacPlus#custom-pcbs) in the readme.
- All PCB designs, with parts lists and pictures, are now described in the [PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md), and the Gerber files of the PicoNES, PicoNES Mini and PicoNES Micro are attached to the release.

The binaries are the same as in v0.6.

# v0.6

After updating, all settings return to their defaults once.

## What's new

- **Olimex RP2040-PICO-PC.** The emulator now runs on the [Olimex RP2040-PICO-PC](https://www.olimex.com/Products/MicroPython/PICO/RP2040-PICO-PC/) with a Raspberry Pi Pico 2: HDMI, sound through HDMI and the audio jack, a USB controller on the USB-A port and a NES or SNES controller on the UEXT connector. See [Olimex RP2040-PICO-PC](https://github.com/PicoPlus-devel/pico-infonesPlus#olimex-rp2040-pico-pc) in the pico-infonesPlus readme. Contributed by [DnCraptor](https://github.com/DnCraptor).

## Fixes

- **The Controller Test screen is now closed by holding SELECT + UP** for 2 seconds. SELECT + START conflicted with some 8BitDo wireless controllers.
- **The B button of the AliExpress SNES USB controller works without pressing Y first.**

# v0.5

## What's new

- **USB drive mode.** The SD card can be shown on a computer as a USB drive, so games can be added or removed without taking the card out. Choose **USB drive mode** in the settings menu, opened from the menu (not during a game). Eject the drive on the computer when finished. On boards where controllers share the USB port with the computer, use a controller on the NES port. On RP2040 boards the screen stays off while the card is mounted and the console restarts afterwards. See [USB drive mode](https://github.com/PicoPlus-devel/pico-pacPlus#usb-drive-mode).
- **Overscan fix in menu.** A new setting for TVs that cut off the edges of the screen. It leaves the top and bottom rows of the menus blank, and optionally the first and last columns as well. The change is shown right away in the settings menu.
- **More options on one page in the settings menu.** The color palette is now only shown while one of the menu color options is selected, which leaves room for more options on screen.
- **Quicker saving in the settings menu.** Press SELECT on any setting to jump straight to the SAVE/CANCEL/DEFAULT row.

## Fixes

- **Controller test screen** shows the controller outline and the list of controllers correctly again.

# v0.4

A maintenance release. It brings the shared menu and support code up to date; the emulator itself is unchanged. Upgrading is only a matter of flashing the new `.uf2` — your settings, saves and save states on the SD card are untouched.

## Fixes

- **DVI-only monitors show a picture again.** With **Display Mode** set to DVI, some older screens that accept DVI but not HDMI stayed black. They work again.
- **Clone Pico boards no longer crash at start-up.** Boards fitted with a cheaper flash chip than a genuine Raspberry Pi Pico could hang on power-on. The chip is now recognised and driven at a speed it can handle. Genuine Picos are unaffected.
- **Steadier start-up.** The board lets its power settle before switching to the higher clock speed.

# v0.3

## New

**Recently played**

The menu now keeps a list of the **last 20 games you started**, newest first. Open it with **X** in the ROM browser — that is button 3 on any pad: X on a SNES controller, Y on XInput, Triangle on PlayStation, C on Genesis — or from the new **Recently played** entry at the top of the settings menu.

In the list, **A** starts the highlighted game, **SELECT** removes it from the list, **START** shows its box art, and **B** closes the list. The settings menu only offers the entry when it is opened from the ROM browser, not from inside a running game.

The list is plain text in `/recent_O2E.txt` in the SD card root, one line per game, so it survives a reboot and can be edited or deleted on a PC. A game that is no longer on the card is reported as missing when you try to start it and can be dropped with SELECT. A damaged or unreadable list simply comes up empty — unlike the settings file, nothing gets reset. Each emulator installed under [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader) keeps its own list.

**SNES controllers on a NES controller port use A and B**

A **SNES controller wired to a NES controller port** now uses its A and B buttons. Such a pad shifts out B and Y where a NES pad has A and B, so those were the two buttons that did anything, and physical A did nothing at all — in games, where B fired, and in the menu, where "choose" landed on B. Its four face buttons are now named rather than taken positionally: **A is the Odyssey² fire button**, and in the menu A chooses while B goes back, the same as on USB and Wii Classic pads. The Odyssey² joystick has only one action button, so X, Y, L and R have no equivalent and are ignored, as on those pads.

NES pads are unaffected, and so are SNES→NES adapter cables with conversion logic inside, which report NES buttons in NES order. The 12-button read is now confirmed against genuine SNES hardware, with a SNES controller port wired straight to the NES port GPIOs. Adapter *cables* are the thing to watch out for: several contain a converter, sometimes moulded into the plug, and then only 8 buttons can ever arrive.

## Fixes

**Controller Test**

- The screen now names the buttons of a GPIO-wired pad according to what is actually attached. It used to label them in SNES order unconditionally, which is wrong for a NES pad: a NES pad shifts out the same first bits with different meanings (bit 0 is A, not B, and bit 1 is B, not Y). A NES pad now gets NES names with its A/X/L/R cells blanked, and a SNES pad gets SNES names. A port that has not identified itself yet — an idle SNES pad, an empty port and an 8-bit adapter cable are indistinguishable on the wire — shows NES names but keeps A/X/L/R on screen, so pressing one of those switches it to SNES names.
- The screen also shows the **detected pad type** and, for the two GPIO ports, the **raw word the pad shifted out** (`Sent by pad: 0002 hex`), taken before any NES/SNES interpretation. This tells a button that never reaches the Pico apart from one that is decoded wrong.
- Leaving the Controller Test screen no longer drops into the screensaver. The settings menu's idle timeout mistook the "just came back from another screen" marker for a timestamp, so anything that opened a screen of its own looked like a minute of inactivity on return.

**Display (RP2040 / DVI boards)**

Line buffers queued for a scanline that a later margin change puts inside a blank margin are now retired instead of being stranded. Stranded buffers deadlocked both cores and left the display stuck on red lines. This is the failure the emulator already worked around by running with zero margins; the driver is now safe across the menu↔game transition regardless.

**Settings**

"Reset to defaults" no longer carries a stale scanline flag over from the loaded settings file.

## Developer

- The picoDVI line buffer pool can be sized independently with `-DDVI_N_LINE_BUFFERS=n` (default unchanged at 5). pico-pacPlus does not raise it — SRAM on the RP2040 line-streaming path is already at its ceiling.
- The HSTX debug dump reports HDMI audio underruns **per second** next to the cumulative count. The cumulative counter runs from boot and includes the ~11025/s produced while browsing ROMs, so it says nothing about whether underruns are still happening.
- `bld.sh` passes `$EXTRA_CMAKE_ARGS` through to cmake, so project-specific options can be set without changing the shared script.

## Known issues

- On boards without PSRAM, starting a game still writes to flash and reboots twice — once for the cartridge and once for the combined BIOS+ROM image — so launches are no quicker than in v0.2, including for a game you just played.
- A few titles show minor visual glitches on RP2040. RP2350 is recommended for best compatibility.
- Not all games have been tested; please register an issue when you encounter one.

## Use of AI

Parts of this release were developed with the help of [Anthropic Claude](https://www.anthropic.com/claude).


# v0.2

## New

**Controller Test**

The settings menu (SELECT) has a new **Controller Test** entry. Press a button on any controller and watch it light up on a drawing of a gamepad, with a list underneath of everything that is connected. Useful when a controller does not respond and you want to know whether it is the pad, the port, or the wiring. Hold SELECT+START for two seconds to go back.

**SNES controllers**

The port for directly wired controllers now accepts SNES controllers as well as NES ones. There is nothing to set: the emulator recognises which type is plugged in. NES controllers keep working exactly as before.

**Keyboard, mouse and gamepad together**

A USB mouse — or a wireless keyboard with a built-in touchpad, which counts as one — no longer takes up a controller slot. Keyboard, mouse and gamepad can all be connected at once without one of them being ignored.

**Xbox controllers**

The left thumbstick now works for movement, next to the d-pad.

**More buttons recognised**

Extra buttons on the DualShock 4 / DualSense, PlayStation Classic, Retro-bit Mega Drive Arcade pad, Wii Classic Controller and USB keyboards are now picked up. An Odyssey² joystick has only one action button, so you will mostly notice this in the new Controller Test screen.

## Fixes

**Sound**

- **HDMI (Pico 2 / RP2350 boards)**: fixed a brief audio dropout that returned every few seconds. Also fixed silent HDMI audio on televisions and monitors that are strict about the audio format — displays that stayed quiet before should now play sound.
- **Fruit Jam and Feather RP2350 with DAC**: fixed having no sound at all when a Wii Classic or SNES Classic Mini controller was already plugged in at power-on. That controller now also works from the moment the menu appears, instead of after a short delay.

**SD card and games**

- The game browser no longer gets stuck when the folder you last used is missing from the card; it returns to the root folder instead.
- More reliable SD card access, from an updated version of the SD card driver.
- On boards without PSRAM, starting a game can no longer erase the small area of flash memory where the board keeps its start-up settings.

**Stability**

- Fixed a rare crash caused by a memory alignment problem.
- Reduced the chance of the screen staying black at start-up on RP2040 boards.
- The status LEDs no longer cause problems when they fail to start.

## Playing several emulators on one board

pico-pacPlus can also run as part of [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader), which keeps several emulators — and a version of Doom — on a single RP2350 board and shows a menu at power-on to choose between them. From the settings menu you can return to that menu without touching the board. Those images are released together with pico-bootLoader; the downloads at the bottom of this page are the normal standalone versions.

The layout used for these combined installations changed in this release, so a bootable pico-pacPlus image and pico-bootLoader itself have to come from the same generation — do not mix a v0.1 image with a newer loader or the other way around. Building such an image also works again with the latest version of picotool.

## Known issues

- A few titles show minor visual glitches on RP2040. RP2350 is recommended for best compatibility.
- Not all games have been tested; please register an issue when you encounter one.

## Use of AI

Parts of this release were developed with the help of [Anthropic Claude](https://www.anthropic.com/claude).


# v0.1

First public release. There will be bugs. Please register an issue when you encounter one.

## Features

**Odyssey 2 / VideoPac**

- Standard Odyssey 2 and Philips VideoPac cartridge ROMs (`.bin`) are loaded directly from the SD card.
- Runs on RP2040 (Pico 1, Pico W, Waveshare RP2040 boards, and similar) and on RP2350 (Pico 2, Pico 2 W, Waveshare RP2350 boards, Adafruit Metro RP2350, Adafruit Fruit Jam, and similar).
- On boards without PSRAM the ROM is written to flash on launch, which triggers a short reboot; on PSRAM boards the ROM loads straight into PSRAM and starts immediately.

**BIOS**

- The Odyssey 2 BIOS is loaded from `/bios/o2rom.bin` on the SD card. Only this filename is recognised; the BIOS itself must be supplied by the user.

**Controllers**

- USB controllers including Sony DualShock 4 / DualSense, 8BitDo, XInput (Xbox 360 / Xbox One), Sega Genesis Mini 1 and 2, PlayStation Classic, and USB keyboards.
- Directly wired NES gamepads (one or two).
- Wii Classic Controller over I²C.
- Dual joystick ports with single-controller **auto-mirroring**: with one USB gamepad connected the emulator mirrors input to both emulated ports, so games that read port 1 (*K.C. Munchkin!*) and games that read port 2 (*Alien Invaders*) both work; with two USB gamepads connected each controls its own port for true two-player games.

**USB keyboard**

- Keyboard passthrough to the Odyssey 2 keyboard matrix: letters A–Z, digits 0–9, Space, Enter, Minus, Equals, Period, Slash, and numpad `+ / *`. Educational titles and other keyboard-driven games are fully playable.

**Audio**

- Odyssey 2 / VideoPac+ sound emulation.
- Optional I²S external audio output on supported boards (Pimoroni Pico DV Demo Base line-out, Fruit Jam speaker + jack, Adafruit Feather RP2350 + TLV320DAC3100).

**Display**

- HDMI output via HSTX on RP2350 boards and via PicoDVI on RP2040 boards.
- Screen mode switching, scanline effect, FPS overlay, VU meter (Fruit Jam).

**Metadata**

- Box art and short text descriptions are displayed in the file browser when a metadata pack is installed under `/metadata/O2E/`. The screensaver shows random box art.

## Known issues

- A few titles show minor visual glitches on RP2040. RP2350 is recommended for best compatibility.
- Not all games have been tested; please register an issue when you encounter one.

## Use of AI

The Pico port of the O2EM emulator core and general code optimizations were developed with the help of [Anthropic Claude Opus 4.6](https://www.anthropic.com/claude/opus).


<a name="downloads___"></a>
## Downloads by configuration

Binaries for each configuration are listed below. For board-by-board wiring, supported display modes, PCB designs, 3D-printable cases, and which UF2 file to flash, refer to the [pico-infonesPlus documentation](https://github.com/PicoPlus-devel/pico-infonesPlus#setup). The set of supported boards and their pinouts is identical between the two projects.

### Standalone boards

| Board | Binary |
|:--|:--|
| Adafruit Metro RP2350 | [picoPacPlus_AdafruitMetroRP2350_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_AdafruitMetroRP2350_arm.uf2) |
| Adafruit Fruit Jam | [picoPacPlus_AdafruitFruitJam_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_AdafruitFruitJam_arm_piousb.uf2) |
| Adafruit Fruit Jam with the Fruit Jam Touch Deck | [picoPacPlus_AdafruitFruitJamTouchDeck_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_AdafruitFruitJamTouchDeck_arm_piousb.uf2) |
| PicoPocket and PicoPocket Royale with a Pico 2 | [picoPacPlus_PicoPocket_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_PicoPocket_arm.uf2) |
| PicoPocket and PicoPocket Royale with a Pico | [picoPacPlus_PicoPocketRP2040_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_PicoPocketRP2040_arm.uf2) |
| Waveshare RP2350-PiZero | [picoPacPlus_WaveShareRP2350PiZero_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_WaveShareRP2350PiZero_arm_piousb.uf2) |
| Adafruit Feather RP2040 DVI | [picoPacPlus_AdafruitFeatherDVI_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_AdafruitFeatherDVI_arm.uf2) |
| Waveshare RP2040-PiZero | [picoPacPlus_WaveShareRP2040PiZero_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_WaveShareRP2040PiZero_arm.uf2) |

### Breadboard / Custom PCB

Adafruit DVI Breakout + MicroSD card breakout, or the custom PCB.

| Board | Binary |
|:--|:--|
| Pico | [picoPacPlus_AdafruitDVISD_pico_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_AdafruitDVISD_pico_arm.uf2) |
| Pico W | [picoPacPlus_AdafruitDVISD_pico_w_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_AdafruitDVISD_pico_w_arm.uf2) |
| Pico 2 / Pimoroni Pico Plus 2 | [picoPacPlus_AdafruitDVISD_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_AdafruitDVISD_pico2_arm.uf2) |

PCB with NES controller ports: [pico_nesPCB_v2.6.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/pico_nesPCB_v2.6.zip)

PCB with SNES controller ports: [pico_nesPCB_v2.8_SNES_PORTS.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/pico_nesPCB_v2.8_SNES_PORTS.zip)

### PCB Waveshare RP2040-Zero / RP2350-Zero (PCB required)

| Board | Binary |
|:--|:--|
| Waveshare RP2040-Zero | [picoPacPlus_WaveShareRP2040ZeroWithPCB_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_WaveShareRP2040ZeroWithPCB_arm.uf2) |
| Waveshare RP2350-Zero | [picoPacPlus_WaveShareRP2350ZeroWithPCB_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_WaveShareRP2350ZeroWithPCB_arm.uf2) |

PCB: [Gerber_PicoNES_Mini_PCB_v2.0.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/Gerber_PicoNES_Mini_PCB_v2.0.zip)

### PCB Waveshare RP2350-USBA (PCB required)

[Binary](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_WaveShare2350USBA_arm_piousb.uf2)

PCB: [Gerber_PicoNES_Micro_v1.2.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/Gerber_PicoNES_Micro_v1.2.zip)

### Pimoroni Pico DV Demo Base

| Board | Binary |
|:--|:--|
| Pico | [picoPacPlus_PimoroniDVI_pico_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_PimoroniDVI_pico_arm.uf2) |
| Pico 2 / Pimoroni Pico Plus 2 | [picoPacPlus_PimoroniDVI_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_PimoroniDVI_pico2_arm.uf2) |

### SpotPear HDMI

For more info about the SpotPear HDMI see https://spotpear.com/index/product/detail/id/1207.html and https://spotpear.com/index/study/detail/id/971.html.

| Board | Binary |
|:--|:--|
| Pico | [picoPacPlus_SpotpearHDMI_pico_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_SpotpearHDMI_pico_arm.uf2) |
| Pico 2 / Pico 2 W | [picoPacPlus_SpotpearHDMI_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_SpotpearHDMI_pico2_arm.uf2) |

### Murmulator M1

For more info about the Murmulator see https://murmulator.ru/.

| Board | Binary |
|:--|:--|
| Pico | [picoPacPlus_MurmulatorM1_pico_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_MurmulatorM1_pico_arm.uf2) |
| Pico 2 / Pico 2 W | [picoPacPlus_MurmulatorM1_pico2_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_MurmulatorM1_pico2_arm.uf2) |

### Murmulator M2

For more info about the Murmulator see https://murmulator.ru/.

| Board | Binary |
|:--|:--|
| Pico 2 / Pico 2 W | [picoPacPlus_MurmulatorM2_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_MurmulatorM2_arm.uf2) |

### Olimex RP2040-PICO-PC

| Board | Binary |
|:--|:--|
| Pico 2 | [picoPacPlus_OlimexPicoPC_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_OlimexPicoPC_arm.uf2) |

There is no Pico 2 W binary for this board.

### Pico Computer 3

For more info about the Pico Computer 3 see https://github.com/UKTailwind/Pico-Computer-3

| Board | Binary |
|:--|:--|
| Pico Computer 3 (PC3) | [picoPacPlus_PicoComputer3_arm.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_PicoComputer3_arm.uf2) |

### PCB Waveshare RP2350-PiZero

For more info about this PCB, designed by Liu Szuping, see [PCB with Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero). The PCB design is not yet available.

| Board | Binary |
|:--|:--|
| Waveshare RP2350-PiZero (*) | [picoPacPlus_WaveShareRP2350PiZeroLiuPCB_arm_piousb.uf2](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/picoPacPlus_WaveShareRP2350PiZeroLiuPCB_arm_piousb.uf2) |

This binary is only for the RP2350-PiZero on this PCB.

(*) If you fitted this board with PSRAM and it has a non-Winbond flash chip, apply the [flash_config fix](https://github.com/PicoPlus-devel/pico-infonesPlus#psram-with-a-non-winbond-flash-chip) before flashing the emulator.

### Other downloads

- Metadata: [O2EMetadata.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/O2EMetadata.zip)

Extract the zip file to the root folder of the SD card. Select a game in the menu and press START to show more information and box art. Works for most official released games. The screensaver shows floating random cover art.

- PCB Gerber files. Upload the zip file unchanged to a PCB manufacturer. See the [PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md) for parts lists and build instructions.
  - PicoNES v2.6, NES controller ports: [pico_nesPCB_v2.6.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/pico_nesPCB_v2.6.zip)
  - PicoNES v2.8, SNES controller ports: [pico_nesPCB_v2.8_SNES_PORTS.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/pico_nesPCB_v2.8_SNES_PORTS.zip)
  - PicoNES Mini (Waveshare RP2040-Zero / RP2350-Zero): [Gerber_PicoNES_Mini_PCB_v2.0.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/Gerber_PicoNES_Mini_PCB_v2.0.zip)
  - PicoNES Micro (Waveshare RP2350-USB-A): [Gerber_PicoNES_Micro_v1.2.zip](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/Gerber_PicoNES_Micro_v1.2.zip)
