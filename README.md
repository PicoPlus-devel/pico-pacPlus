# pico-pacPlus

## Introduction

**pico-pacPlus** is an Odyssey 2 / VideoPac (G7000) emulator for RP2040- and RP2350-based microcontrollers. It is based on the [O2EM](https://sourceforge.net/projects/o2em/) emulator core by Daniel Boris and Andre de la Rocha and the [O2EM2](https://music.mzis.net/bin/o2em2/) enhancements by LABBE Corentin, integrated with the video, audio, menu, and SD card framework from [pico-infonesPlus](https://github.com/PicoPlus-devel/pico-infonesPlus). Besides HDMI, LCD screens are supported, starting with the [Fruit Jam Touch Deck](#fruit-jam-touch-deck) and the [PicoPocket handhelds](#picopocket-and-picopocket-royale).

| | |
|-----|-----|
| <img alt="Screenshot 2026-07-02 16-31-27" src="https://github.com/user-attachments/assets/f056ad3d-8a29-4955-9451-97eaac7ffc91" /> | <img alt="Screenshot 2026-07-02 16-31-46" src="https://github.com/user-attachments/assets/4cf6b178-cedf-438a-b2be-506193192d8e" /> |

> [!IMPORTANT]
> Both RP2040 (Pico 1) and RP2350 (Pico 2 and variants) boards are supported. RP2350 is recommended: a few games show minor visual glitches on RP2040.

This project is part of a family of Raspberry Pi Pico emulator projects:

- NES: [pico-infonesPlus](https://github.com/PicoPlus-devel/pico-infonesPlus)
- Sega Master System / Game Gear: [pico-smsplus](https://github.com/PicoPlus-devel/pico-smsplus)
- Game Boy / Game Boy Color: [pico-peanutGB](https://github.com/PicoPlus-devel/pico-peanutGB)
- Sega Mega Drive / Genesis: [pico-genesisPlus](https://github.com/PicoPlus-devel/pico-genesisPlus)
- PC Engine / TurboGrafx-16: [pico-pcePlus](https://github.com/PicoPlus-devel/pico-pcePlus)
- Multi-emulator bundle for the [Adafruit Fruit Jam](https://www.adafruit.com/product/6200): [retroJam](https://github.com/PicoPlus-devel/retroJam)

## Screenshots

Boards with an RP2350 have a [graphical menu](#graphical-menu-rp2350), boards with an RP2040 have a text menu.

| RP2040 | RP2350 |
|:--:|:--:|
| <img src="assets/screenshots/list_rp2040.png" width="400" alt="RP2040: the list of games as text, with Alien Invaders - Plus selected"> | <img src="assets/screenshots/list_rp2350.png" width="400" alt="RP2350: the list of games, with the box art and details of Alien Invaders - Plus beside it"> |
| Game list | Game list with box art |
| <img src="assets/screenshots/settings_rp2040.png" width="400" alt="RP2040: the settings menu during a game"> | <img src="assets/screenshots/settings_rp2350.png" width="400" alt="RP2350: the settings menu over a running game"> |
| Settings during a game | Settings over the running game |
| <img src="assets/screenshots/splash_rp2040.png" width="400" alt="RP2040: the splash screen with the credits"> | <img src="assets/screenshots/splash_rp2350.png" width="400" alt="RP2350: the splash screen, with a television and a Videopac"> |
| Splash screen | Splash screen |

***

<a id="setup-overview"></a>

## Getting started

1. **Choose a configuration.** [Possible configurations](#possible-configurations) lists the supported boards, with the file name for each and a link to its setup instructions.
2. **Flash the emulator.** Download the `.uf2` for your configuration from the [Releases](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest) page; the table at the end of that page gives the file name for each board. Hold BOOTSEL, connect the board over USB, and copy the `.uf2` onto the `RP2350` drive that appears; on an RP2040 board, the drive is named `RPI-RP2`.
3. **Prepare the SD card.** Format a microSD card as FAT32 (recommended) or exFAT and copy the games (`.bin`) to `/roms/O2E`. Subfolders are supported. Copy the BIOS of the Odyssey 2 to `/bios/o2rom.bin`; without it, no game starts (see [BIOS](#bios)). The games and the BIOS are not part of this project, and holding the rights to them is the user's responsibility.
4. **Add metadata (optional).** The metadata pack adds box art and information about the games; see [Metadata](#metadata).
5. **Play.** Insert the card, connect a controller or a USB keyboard and power on the board. In the menu, **UP** and **DOWN** choose a game, **A** starts it, **START** shows information about it, and **SELECT** opens the settings menu. During a game, **SELECT** + **START** opens the settings menu, which also has the entry to quit the game.

***

## What it emulates

- **Odyssey 2 / VideoPac cartridges** — Standard Odyssey 2 and Philips VideoPac cartridge dumps (`.bin`) are loaded directly from the SD card.
- **Dual joystick ports with auto-mirroring** — Odyssey 2 games freely choose which port to read (for example, *K.C. Munchkin!* reads port 1, *Alien Invaders* reads port 2). When only one USB gamepad is connected, the emulator automatically mirrors input to both emulated ports so all games work with a single controller. With two USB gamepads connected, each controls its own port for two-player games.
- **USB keyboard passthrough** — The Odyssey 2 had a built-in membrane keyboard and many games (particularly the educational titles) require keyboard input. A connected USB keyboard is mapped directly onto the Odyssey 2 keyboard matrix.
- **BIOS** — The Odyssey 2 BIOS (`o2rom.bin`) is loaded from `/bios/` on the SD card. See [BIOS](#bios) below.

***

## Hardware requirements

The emulator runs on both RP2040 and RP2350 boards:

- **RP2040 boards (Pico 1 / Pico W / Waveshare RP2040 boards / etc.)** — Fully supported. Because there is no PSRAM, the selected ROM is first written to flash on launch, which triggers a reboot; startup takes a few seconds. Some titles exhibit minor visual glitches.
- **RP2350 boards (Pico 2 / Pico 2 W / Waveshare RP2350 boards / Adafruit Metro RP2350 / Adafruit Fruit Jam / etc.)** — Recommended. On boards equipped with PSRAM the ROM is loaded straight into PSRAM and started immediately, without the reboot-and-write step.

For board-by-board wiring, supported display modes, and which UF2 file to flash, refer to the [pico-infonesPlus documentation](https://github.com/PicoPlus-devel/pico-infonesPlus#setup). The PCB designs and their 3D-printed cases are described under [Custom PCBs](#custom-pcbs) below. The set of supported boards and their pinouts is identical between the two projects — only the firmware (`.uf2` file) differs.

This includes the [Olimex RP2040-PICO-PC](https://www.olimex.com/Products/MicroPython/PICO/RP2040-PICO-PC/) with a Raspberry Pi Pico 2, which plays sound through HDMI and its audio jack at the same time; see [Olimex RP2040-PICO-PC](https://github.com/PicoPlus-devel/pico-infonesPlus#olimex-rp2040-pico-pc).

The [Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3) is supported as well. It has PSRAM on the board, and up to two NES or SNES controllers and a Wii Classic controller connect to its I/O header; see [Pico Computer 3](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3). Support for this board is new, and its pin assignment may still change.

The [PCB for the Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero), designed by Liu Szuping ([szuping](https://github.com/szuping)), is supported as well. Video goes through the HDMI port of the PCB, and sound through HDMI, or through the audio jack with *External Audio* in the settings menu. Up to two NES or SNES controllers connect to the controller ports of the PCB, or Bluetooth controllers through an ESP32 module running [BlueRetro](https://github.com/darthcloud/blueretro) in its socket. PSRAM is optional and has to be soldered onto the RP2350-PiZero. The PCB design is not yet available.

The Adafruit Fruit Jam can also be used with the [Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) display instead of a monitor; see [Fruit Jam Touch Deck](#fruit-jam-touch-deck).

The emulator also runs on the PicoPocket and PicoPocket Royale handhelds, with their own display, buttons and speaker; see [PicoPocket and PicoPocket Royale](#picopocket-and-picopocket-royale).

### Possible configurations

The binaries are on the [Releases](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest) page.

| Configuration | Binary | Setup |
| --- | --- | --- |
| Adafruit Fruit Jam | `picoPacPlus_AdafruitFruitJam_arm_piousb.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#adafruit-fruit-jam) |
| Adafruit Fruit Jam with the Fruit Jam Touch Deck 2.8" | `picoPacPlus_AdafruitFruitJamTouchDeck_arm_piousb.uf2` | [Fruit Jam Touch Deck](#fruit-jam-touch-deck) |
| Adafruit Metro RP2350 | `picoPacPlus_AdafruitMetroRP2350_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#adafruit-metro-rp2350) |
| Adafruit DVI Breakout and microSD breakout on a breadboard, or the [PicoNES PCB](#picones-pcb), with a Raspberry Pi Pico 2, Pico 2 W or Pimoroni Pico Plus 2 | `picoPacPlus_AdafruitDVISD_pico2_arm.uf2` | [Breadboard](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-with-adafruit-hardware-and-breadboard), [PCB](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2) |
| Adafruit DVI Breakout and microSD breakout on a breadboard, or the [PicoNES PCB](#picones-pcb), with a Raspberry Pi Pico | `picoPacPlus_AdafruitDVISD_pico_arm.uf2` | [Breadboard](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-with-adafruit-hardware-and-breadboard), [PCB](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2) |
| Adafruit DVI Breakout and microSD breakout on a breadboard, or the [PicoNES PCB](#picones-pcb), with a Raspberry Pi Pico W | `picoPacPlus_AdafruitDVISD_pico_w_arm.uf2` | [Breadboard](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-with-adafruit-hardware-and-breadboard), [PCB](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2) |
| Pimoroni Pico DV Demo Base with a Raspberry Pi Pico 2, Pico 2 W or Pimoroni Pico Plus 2 | `picoPacPlus_PimoroniDVI_pico2_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-for-pimoroni-pico-dv-demo-base) |
| Pimoroni Pico DV Demo Base with a Raspberry Pi Pico or Pico W | `picoPacPlus_PimoroniDVI_pico_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-for-pimoroni-pico-dv-demo-base) |
| Adafruit Feather RP2040 with DVI Output Port and a microSD reader | `picoPacPlus_AdafruitFeatherDVI_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#adafruit-feather-rp2040-with-dvi-hdmi-output-port-setup) |
| Waveshare RP2350-PiZero | `picoPacPlus_WaveShareRP2350PiZero_arm_piousb.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#waveshare-rp2040rp2350-pizero-development-board) |
| PCB for the Waveshare RP2350-PiZero, designed by Liu Szuping | `picoPacPlus_WaveShareRP2350PiZeroLiuPCB_arm_piousb.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) |
| Waveshare RP2040-PiZero | `picoPacPlus_WaveShareRP2040PiZero_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#waveshare-rp2040rp2350-pizero-development-board) |
| Waveshare RP2350-Zero on the [PicoNES Mini PCB](#picones-mini-pcb) | `picoPacPlus_WaveShareRP2350ZeroWithPCB_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2040rp2350-zero) |
| Waveshare RP2040-Zero on the [PicoNES Mini PCB](#picones-mini-pcb) | `picoPacPlus_WaveShareRP2040ZeroWithPCB_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2040rp2350-zero) |
| Waveshare RP2350-USB-A on the [PicoNES Micro PCB](#picones-micro-pcb) | `picoPacPlus_WaveShare2350USBA_arm_piousb.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-usb-a) |
| PicoPocket and PicoPocket Royale handhelds with a Raspberry Pi Pico 2 | `picoPacPlus_PicoPocket_arm.uf2` | [PicoPocket](#picopocket-and-picopocket-royale) |
| PicoPocket and PicoPocket Royale handhelds with a Raspberry Pi Pico | `picoPacPlus_PicoPocketRP2040_arm.uf2` | [PicoPocket](#picopocket-and-picopocket-royale) |
| Olimex RP2040-PICO-PC with a Raspberry Pi Pico 2 | `picoPacPlus_OlimexPicoPC_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#olimex-rp2040-pico-pc) |
| Pico Computer 3 | `picoPacPlus_PicoComputer3_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3) |
| SpotPear HDMI with a Raspberry Pi Pico 2 or Pico 2 W | `picoPacPlus_SpotpearHDMI_pico2_arm.uf2` | [Spotpear](https://spotpear.com/index/product/detail/id/1207.html) |
| SpotPear HDMI with a Raspberry Pi Pico | `picoPacPlus_SpotpearHDMI_pico_arm.uf2` | [Spotpear](https://spotpear.com/index/product/detail/id/1207.html) |
| Murmulator M1 with a Raspberry Pi Pico 2 or Pico 2 W | `picoPacPlus_MurmulatorM1_pico2_arm.uf2` | [murmulator.ru](https://murmulator.ru) |
| Murmulator M1 with a Raspberry Pi Pico | `picoPacPlus_MurmulatorM1_pico_arm.uf2` | [murmulator.ru](https://murmulator.ru) |
| Murmulator M2 | `picoPacPlus_MurmulatorM2_arm.uf2` | [murmulator.ru](https://murmulator.ru) |

### PSRAM

Some boards support up to 8 MB of PSRAM. When PSRAM is detected the emulator uses it automatically, giving much faster game startup (no flash-and-reboot step).

| Board | PSRAM Included |
|:--|:--|
| [Waveshare RP2350-PiZero](https://www.waveshare.com/rp2350-pizero.htm) | No — optional, must be soldered |
| [Adafruit Metro RP2350 with PSRAM](https://www.adafruit.com/product/6267) | Yes — pre-installed |
| [Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2) | Yes — pre-installed |
| [Adafruit Fruit Jam](https://www.adafruit.com/product/6200) | Yes — pre-installed |
| [Olimex RP2040-PICO-PC](https://www.olimex.com/Products/MicroPython/PICO/RP2040-PICO-PC/) with a Pico 2 | No — optional (chip select on GPIO 8) |
| [Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3) | Yes — pre-installed |
| [PCB for the Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) | No — optional, must be soldered onto the RP2350-PiZero |
| [PicoPocket and PicoPocket Royale](#picopocket-and-picopocket-royale) | No |

***

## Custom PCBs

Four community PCB designs turn a supported board and its breakouts into a small console. Nothing changes in the firmware: flash the binary for that configuration. Parts lists, ordering instructions, assembly notes, the pin assignment, the 3D-printed cases and the older design versions are described in the [PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md). The Gerber files are attached to every [release](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest) of this project.

| Design | Picture | Controller ports | Board it carries | Build | Designed by |
| --- | --- | --- | --- | --- | --- |
| [PicoNES v2.6](#picones-pcb) | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.6_assembled.jpg" width="240" alt="PicoNES v2.6 with a Pimoroni Pico Plus 2"><br><sub>See note</sub> | 2 × NES | Pico, Pico W, Pico 2, Pico 2 W or Pimoroni Pico Plus 2 | `-c2` | [John Edgar Park](https://twitter.com/johnedgarpark) |
| [PicoNES v2.8](#picones-pcb) | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.8s_assembled.jpg" width="240" alt="PicoNES v2.8 with SNES controller ports"><br><sub>See note</sub> | 2 × SNES | Pico, Pico W, Pico 2, Pico 2 W or Pimoroni Pico Plus 2 | `-c2` | [John Edgar Park](https://twitter.com/johnedgarpark) |
| [PicoNES Mini](#picones-mini-pcb) | <img src="https://github.com/user-attachments/assets/13933b1d-af00-402e-a0a0-8456de4a82da" width="240" alt="PicoNES Mini"> | 2 × NES | Waveshare RP2040-Zero or RP2350-Zero | `-c6` | [Gavin Knight](https://github.com/DynaMight1124) |
| [PicoNES Micro](#picones-micro-pcb) | <img src="https://github.com/user-attachments/assets/59c8a31b-dc3e-47b0-8ffb-89e1eab2a75b" width="240" alt="PicoNES Micro"> | None, USB controller only | Waveshare RP2350-USB-A | `-c9` | [Gavin Knight](https://github.com/DynaMight1124) |

> [!NOTE]
> The PicoNES v2.6 and v2.8 are shown with a Pimoroni Pico Plus 2. A Raspberry Pi Pico, Pico W, Pico 2 or Pico 2 W can also be fitted.

A fifth design, the [PCB for the Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) by Liu Szuping, is supported by the emulator, but the design is not yet available.

| <img src="assets/WaveShareRP2350PiZeroLiuPCB_top.jpg" width="380" alt="The PCB seen from above, with the RP2350-PiZero, the ESP32 module, two NES and two SNES controller ports"> | <img src="assets/WaveShareRP2350PiZeroLiuPCB_inuse.jpg" width="380" alt="The PCB in use, with a DualShock 4 controller"> |
|:--:|:--:|
| <img src="assets/WaveShareRP2350PiZeroLiuPCB_side.jpg" width="380" alt="The PCB seen from the side"> | <img src="assets/WaveShareRP2350PiZeroLiuPCB_front.jpg" width="380" alt="The front of the PCB, with its HDMI port below the RP2350-PiZero"> |

> [!NOTE]
> Sellers on AliExpress have copied the PicoNES design and sell ready-made boards. For questions about those, contact the seller.

### PicoNES PCB

The PicoNES PCB carries the microcontroller board, the DVI and microSD breakouts and two controller ports. It comes in two versions, which differ only in the controller ports: **v2.6** with NES controller ports and **v2.8** with SNES controller ports.

A Pico, Pico W, Pico 2 or Pico 2 W can be soldered flat onto the PCB or mounted on male pin headers. A [Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2?variant=42092668289107) must be mounted on pin headers, because the SP/CE connector on its back prevents it from lying flat. Optional female socket headers, soldered into the PCB, let the board be plugged in and swapped without desoldering. An RP2040 Pico works, but see [Hardware requirements](#hardware-requirements) for what it gives up.

Controllers on the two GPIO controller ports:

- **v2.8:** original SNES controllers plug in directly.
- **v2.6:** NES controllers plug in directly. An original NES controller has no Button3; see [Button mapping](#button-mapping). A SNES controller works as well, but needs a [SNES-to-NES adapter cable](https://github.com/PicoPlus-devel/pico-snesPlus/blob/main/snestonescontroller.md), one per port.

Two controllers give a two-player setup. A USB controller for player 1 and a controller in either port for player 2 works as well.

The parts lists and assembly notes are in the PCB README: [PicoNES v2.6](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-v26-nes-controller-ports) and [PicoNES v2.8](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-v28-snes-controller-ports).

| NES controller ports (v2.6) | SNES controller ports (v2.8) |
| --------------------------- | ---------------------------- |
| <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.6_assembled.jpg" width="400" alt="PicoNES v2.6 with NES controller ports"> | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.8s_assembled.jpg" width="400" alt="PicoNES v2.8 with SNES controller ports"> |

#### Which binary to flash

- Pico 2, Pico 2 W **and** Pimoroni Pico Plus 2 — `picoPacPlus_AdafruitDVISD_pico2_arm.uf2`
- Original Pico — `picoPacPlus_AdafruitDVISD_pico_arm.uf2`
- Pico W — `picoPacPlus_AdafruitDVISD_pico_w_arm.uf2`

The Pimoroni Pico Plus 2 needs no separate build. Its PSRAM is detected at boot, so a game starts as soon as it is selected, without the flash-and-reboot step; see [PSRAM](#psram).

#### 3D printed case

Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)) designed an NES-like case for the v2.6 PCB: [thingiverse.com/thing:6689537](https://www.thingiverse.com/thing:6689537). It does not fit the v2.8 PCB. Two top covers are available, one with a button that presses the BOOTSEL button for firmware updates and one without. All parts are shown in the [PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#3d-printed-case). For questions about the case, please contact the designer on the Thingiverse page.

> [!IMPORTANT]
> If the Pico is mounted with male headers, download the **latest** top cover. Headers raise the Pico, and only the newest cover leaves room for the USB cable — the older ones assume a Pico soldered flat onto the PCB.

| Top cover | Base |
| --------- | ---- |
| <img src="https://github.com/user-attachments/assets/c6205db3-580e-41e9-83e4-66c9534c6519" width="380" alt="Top cover"> | <img src="https://github.com/user-attachments/assets/256bbd1b-b6db-485d-a59c-fd22fd017887" width="380" alt="Base with the PCB fitted"> |

### PicoNES Mini PCB

The PicoNES Mini, by Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)), is a smaller PCB for a Waveshare RP2350-Zero or RP2040-Zero, with two NES controller ports. It uses cheaper components that are harder to solder, and is recommended only for builders with good soldering skills.

Flash `picoPacPlus_WaveShareRP2350ZeroWithPCB_arm.uf2` for the RP2350-Zero, or `picoPacPlus_WaveShareRP2040ZeroWithPCB_arm.uf2` for the RP2040-Zero. The RP2350-Zero is the better choice — see [Hardware requirements](#hardware-requirements).

The parts list and build instructions are in the [Instructables guide, step 1](https://www.instructables.com/PicoNES-RaspberryPi-Pico-Based-NES-Emulator/#step1). See also [PicoNES Mini](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-mini-waveshare-rp2040-zero--rp2350-zero) in the PCB README. The 3D-printed case is available on [Thingiverse](https://www.thingiverse.com/thing:7041536).

<img src="https://github.com/user-attachments/assets/732384bd-062d-43ca-97cb-a16a39607c41" width="480" alt="PicoNES Mini in its 3D-printed case">

### PicoNES Micro PCB

The PicoNES Micro, by Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)), is a very small PCB for the Waveshare RP2350-USB-A, for one player with a USB controller. It uses 0603-size SMD components and requires micro-soldering skills.

Flash `picoPacPlus_WaveShare2350USBA_arm_piousb.uf2`. The game controller plugs into the USB-A port; the USB-C port is for power and for flashing the firmware.

The parts list, build instructions and case are in the [Instructables guide, steps 2 and 3](https://www.instructables.com/PicoNES-RaspberryPi-Pico-Based-NES-Emulator/#step2). See also [PicoNES Micro](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-micro-waveshare-rp2350-usb-a) in the PCB README.

<img src="https://github.com/user-attachments/assets/1d6051f2-1393-40e1-aad0-e39ffb7717a0" width="480" alt="PicoNES Micro in its 3D-printed case">

***

## Fruit Jam Touch Deck

<img src="assets/TouchDeck.jpg" width="400" alt="The Fruit Jam Touch Deck 2.8-inch display (Rev A) on a Fruit Jam">

The [Adafruit Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) is a 320x240 display that plugs onto the Fruit Jam and is used instead of a monitor. There is no HDMI output. Flash `picoPacPlus_AdafruitFruitJamTouchDeck_arm_piousb.uf2` instead of the Fruit Jam binary.

- The picture fills the display.
- Screen Mode, Scanline Type, Display Mode, External Audio and Overscan fix in menu are not offered: the display has no scanlines and no overscan, and sound always comes from the speaker or the headphone jack of the Fruit Jam. SELECT + UP/DOWN has no effect.
- The touch screen and the buttons of the Touch Deck are not used.
- The USB-C port of the Fruit Jam appears on a computer as a serial port that carries the emulator's log messages, and in [USB drive mode](#usb-drive-mode) also as a drive.

## PicoPocket and PicoPocket Royale

| PicoPocket | PicoPocket Royale |
|:--|:--|
| <img src="assets/PicoPocket.jpg" height="320" alt="A PicoPocket handheld"> | <img src="assets/PicoPocketRoyale.jpg" height="320" alt="A PicoPocket Royale with the pico-infonesPlus menu on its display"> |
| Photo: [Megazoid](https://github.com/Megazoids-Hut) | Photo: [Gavin Knight](https://github.com/DynaMight1124) |

The [PicoPocket](https://github.com/Megazoids-Hut/PicoPocket) and the [PicoPocket Royale](https://github.com/Megazoids-Hut/PicoPocket-Royale) are handhelds by Megazoid's Hut, built around a Raspberry Pi Pico or Pico 2, with a 320x240 display, a D-pad, four buttons, a speaker and a microSD card slot. The PicoPocket is also described on [Hackster.io](https://www.hackster.io/megazoid/picopocket-cb00f7). The file depends on the board inside the handheld, not on the model: `picoPacPlus_PicoPocket_arm.uf2` for a Pico 2 (RP2350), or `picoPacPlus_PicoPocketRP2040_arm.uf2` for a Pico (RP2040).

- **Buttons:** as on a NES controller, B is Button1 and A is Button2; there is no Button3. X (top left) is SELECT and Y (top right) is START, so X + Y opens the settings menu.
- **Colors:** the display of the PicoPocket (2 inch) needs its colors inverted, the display of the PicoPocket Royale (2.8 inch) does not. Colors are not inverted by default. If the picture looks like a photographic negative, set **Invert Colors** in the settings menu to ON. The choice is stored in `/lcd.txt` on the SD card and applies to every emulator and to [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader). The file can also be written on a computer: the line `INVERT=1` inverts the colors, `INVERT=0` does not.
- The picture fills the display, as on the [Fruit Jam Touch Deck](#fruit-jam-touch-deck).
- **Sound:** through the speaker, and on the PicoPocket Royale also through the headphone jack. *Volume* in the settings menu, or START + LEFT/RIGHT during a game, sets the level.
- **No PSRAM:** the selected game is written to flash before it starts.

Support for these handhelds was contributed by Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)).

***

## BIOS

The emulator requires the Odyssey 2 BIOS to run. The BIOS is not distributed with the emulator; it must be supplied by the user.

### Placement

- Create a `/bios/` folder in the root of the SD card.
- Place the Odyssey 2 BIOS file there, named exactly `o2rom.bin`.

> [!NOTE]
> Without `/bios/o2rom.bin` on the SD card, games will fail to load.

***

## Metadata

The emulator can display box art and a short text description for each ROM when a metadata pack is present on the SD card. With the pack installed, pressing **START** on a ROM in the file browser displays its metadata; the screensaver also shows random box art.

A metadata pack can be downloaded from the [releases page](https://github.com/PicoPlus-devel/pico-pacPlus/releases) and extracted to the root of the SD card. It has box art and a description for all 164 games and versions in the No-Intro lists of the Odyssey 2 and the Videopac+. It is installed under:

```
/metadata/O2E/
├── images/   (box art, named by ROM CRC32)
└── descr/    (text descriptions, named by ROM CRC32)
```

On RP2350 boards the box art and details are also shown beside the list of games. The menu keeps the checksums of the games it has read in `/Metadata/O2E/romcrc.dat` (64.5 KB), so a game is read only once. The file can be deleted at any time; it is then created again.

| RP2040 | RP2350 |
|:--:|:--:|
| <img src="assets/screenshots/info_rp2040.png" width="400" alt="RP2040: box art, details and the start of the description of Alien Invaders - Plus"> | <img src="assets/screenshots/info_rp2350.png" width="400" alt="RP2350: box art, details and the description of Alien Invaders - Plus"> |
| Information screen | Information screen with a description that scrolls |

***

## Controls

The emulator presents the Odyssey 2 joystick + keyboard mapping on any connected USB controller, NES controller (directly wired), or Wii Classic Controller (via I²C). Supported USB devices include Sony DualShock 4 / DualSense, Sega Genesis Mini 1 and 2, PlayStation Classic, USB keyboards, and XInput-compatible controllers (Xbox 360, Xbox One, 8BitDo, and similar).

> [!NOTE]
> There is some input lag when using USB controllers.

### Legacy controllers

- One or two original NES controllers. In some configurations, soldering is required.
- Wii Classic Controller: supported on Adafruit Feather RP2040, WaveShare RP2040/RP2350-PiZero, Adafruit Metro RP2350, Adafruit Fruit Jam and Pico Computer 3 boards.

### Button mapping

|         | (S)NES | Genesis   | XInput | DualShock/Sense | Wii Classic |
| ------- | ------ | --------- | ------ | --------------- | ----------- |
| Button1 | B      | A         | A      | X               | B           |
| Button2 | A      | B         | B      | Circle          | A           |
| Button3 | X (SNES only) | C  | Y      | Triangle        | X           |
| Select  | Select | Mode or C | Select | Select          | Select      |

> [!NOTE]
> An original NES controller has no Button3. Everything reachable with it can also be reached from the settings menu.

A **SNES controller wired to a NES controller port** uses the same buttons as the table above: Button1 is B and Button2 is A. Before v0.3 those pads were read positionally, so physical B acted as Button2, physical Y as Button1, and physical A did nothing at all. SNES→NES adapter cables with conversion logic inside report NES buttons in NES order and are unaffected.

### Menu

Gamepad:

- **UP/DOWN**: next / previous item
- **LEFT/RIGHT**: next / previous page
- **Button2**: open folder / flash and start game
- **Button1**: back to parent folder
- **Button3**: open the [recently played list](#recently-played-games)
- **START**: show [metadata](#metadata) and box art (when available)
- **SELECT**: open the settings menu (screen mode, scanlines, framerate display, the colors of the menu, the overscan fix for the menus, [USB drive mode](#usb-drive-mode), board-specific settings)

**Overscan fix in menu** is meant for TVs that cut off the edges of the picture: **Rows** leaves the top and bottom text rows of the menus blank, **Rows & columns** also leaves the first and last columns blank. The effect is shown while the setting is changed, and it applies to the menus only, not to the game picture. On RP2040 boards the color palette is shown only while one of the two menu color entries is selected, which leaves room for more entries on one page. In the text menu of RP2040 boards, SELECT on any setting jumps straight to the SAVE/CANCEL/DEFAULT row, and changes are only applied when **SAVE** is selected. The [graphical menu](#graphical-menu-rp2350) saves them when the settings are closed.

**Reboot** in the settings menu restarts the board. During a game the button must be pressed twice, because progress that has not been saved is lost. The entry is not present when running under pico-bootLoader, where **Return to boot loader** does the same.

**System info** in the settings menu, on RP2350 boards with the graphical menu, shows the version, the board the program was built for (its name and `HW_CONFIG` number), a QR code that links to this repository, and the available space and size of the SD card, the flash memory, the internal SRAM and, when it is fitted, PSRAM. The available flash memory is the room for a game, whether or not a game is stored there.

USB keyboard:

- **Cursor keys**: Up / Down / Left / Right
- **Z**: back to parent folder
- **X**: open folder / flash and start a game
- **C**: open the [recently played list](#recently-played-games)
- **S**: show [metadata](#metadata) and box art (when available)
- **A**: SELECT

### Graphical menu (RP2350)

![The graphical menu: list of games, game information, settings during a game and splash screen](assets/screenshots/menu.png)

On RP2350 boards the menu is graphical. RP2040 boards have a text menu with the same functions and the same buttons.

- The list shows the box art and details of the selected game. This requires the [metadata pack](#metadata); without it a QR code with the download link of the pack is shown. With **Box art in list** in the settings menu turned off, the list uses the full width of the screen; START still shows the game information.
- The settings, the screens opened from them and messages open in a panel. During a game, the game remains visible around and through the panel.
- Changed settings are saved when the settings are closed, also when that is done with an entry such as *Quit game*. **UNDO** takes back the changes made since the settings were opened, and **DEFAULT** restores the default values; SELECT goes to these two buttons. A change that restarts the board asks for confirmation first.
- The colors are selected with **Theme** in the settings menu: *Dark*, *Light* or *NES grey*. RP2040 boards have *Menu Font Color* and *Menu Font Back Color* instead.
- The picture of the splash screen shows a game playing on the television: a title screen and a few seconds of the game, repeated for as long as the splash screen is shown.
- A short tune is played with the splash screen, and the line under the title ends in a firework on its last chord. After that the title changes color. The menu then opens as a circle from the firework. On HDMI and DVI the tune starts 4 seconds after the video signal, because a monitor needs a few seconds before it shows a picture. Any button closes the splash screen and ends the tune. The tune can be turned off with **Startup tune** in the settings menu.
- With **Button clicks** in the settings menu, a short click is heard when a button is pressed in the menu. It is off by default.

### Recently played games

The menu keeps a list of the **last 20 games you started**, most recent first. Open it with **Button3** in the menu, or with the **Recently played** entry at the top of the settings menu. That entry is only there when the settings menu is opened from the menu — a game cannot be started from inside a running game.

> [!NOTE]
> On an original 3-button Genesis Mini controller, C acts as SELECT and opens the settings menu instead. Take the **Recently played** entry there.

In the list:

| Button | Action |
| ------ | ------ |
| UP/DOWN | Select a game. |
| Button2 | Start the highlighted game. |
| Button1 | Close the list and return to the menu. |
| SELECT | Remove the highlighted game from the list. Asks for confirmation first. This only removes the entry, the ROM on the SD card is left alone. |
| START | Show [metadata](#metadata) and box art (when available). |

Games are added to the list automatically when you start them, so nothing has to be enabled. Starting a game that is already in the list moves it back to the top. The list closes by itself after a minute without input.

The list is kept in **`/recent_O2E.txt`** in the root of the SD card, as plain text with one game per line. It survives a reboot and can be read, edited or deleted on a PC. Deleting the file simply empties the list, and a damaged file is treated as an empty list — unlike the settings file, nothing else is reset. Each emulator running under [pico-bootLoader](#running-under-pico-bootloader) keeps its own list.

If a game was moved, renamed or deleted on the SD card in the meantime, the list says so instead of starting it. Use SELECT to remove such an entry.

> [!NOTE]
> On boards without PSRAM, starting a game from the list still writes to flash and reboots, exactly as starting it from the file browser does. Nothing is cached between launches. See [PSRAM](#psram).

### USB drive mode

USB drive mode presents the SD card to a computer as a USB mass storage device, so games can be added or removed without taking the card out of the console. Connect the console to the computer, open the settings menu with SELECT from the menu and choose **USB drive mode**. The card appears on the computer as a removable drive.

The entry is only offered when the settings menu is opened from the menu. It is not available while a game is running: the running game holds its save files open and its rom is mapped out of flash, and letting the computer rewrite the card underneath that would corrupt both.

When you are finished, eject the drive on the computer. The console notices this and leaves USB drive mode by itself. Pressing Button1 on the console leaves as well, for when no computer is attached. If no computer connects within 20 seconds, the console leaves USB drive mode by itself. The rom list is re-read on the way out, so files added from the computer appear without having to restart.

> [!NOTE]
> Transfers are slow. The console is a USB full-speed device and reaches the card a sector at a time over SPI, so copying is far slower than reading the card in a card reader. USB drive mode is meant for adding or replacing a few games. For filling a card, or for copying a large amount of data, take the card out and use a card reader.

Behaviour depends on where controllers are connected on your board.

| Board | Behaviour |
| ----- | --------- |
| Controllers on a separate USB port (boards built with PIO USB, such as the Fruit Jam) | The console's own USB port is free, so controllers keep working and the screen stays on. The menu returns to the rom list when you are done. |
| Controllers on the console's own USB port | That port is the one connected to the computer, so a USB controller cannot be used while the card is mounted. Press Button1 on a controller in the NES controller port, or eject the drive on the computer. The console restarts afterwards. |
| RP2040 boards | As above, and the screen is switched off for as long as the card is mounted. These boards cannot drive the video output while the computer is reading the card. The menu explains this first and lets you go back without mounting anything. |

On the Fruit Jam with the [Touch Deck](#fruit-jam-touch-deck) (HW_CONFIG 19), the USB-C port is also the serial port for log messages. Entering and leaving USB drive mode disconnects and reconnects the port for about a second, as the drive is added to it and removed again.

> [!CAUTION]
> Eject the drive on the computer rather than pressing Button1. Ejecting makes the computer write out anything it still had cached, and the console leaves USB drive mode on its own once it has. Pressing Button1 while the computer still has the drive open can leave files on the card incomplete.

### In game

Gamepad:

- **SELECT + START**: open the settings menu — quit back to the SD card menu, or adjust settings and resume.
- **SELECT + UP / SELECT + DOWN**: switch screen modes. No effect on the [Fruit Jam Touch Deck](#fruit-jam-touch-deck).
- **START + Button2**: toggle framerate display
- **Pimoroni Pico DV Demo Base only** — SELECT + LEFT: switch audio output to the speakers on the line-out jack.
- **Fruit Jam, Olimex RP2040-PICO-PC and PicoPocket** — START + LEFT/RIGHT: adjust the volume of the speaker or audio jack, as *Volume* in the settings menu does.
- **Fruit Jam only**:
  - SELECT + UP: toggle scanlines. Not with the Touch Deck, which has no scanlines.
  - Pushbutton 2 (on board) or SELECT + RIGHT: toggle VU meter on/off

USB keyboard in-game:

- **Cursor keys**: Up / Down / Left / Right
- **A**: SELECT
- **S**: START
- **Z**: Button1
- **X**: Button2
- All letter keys, number keys, and supported special keys are passed through to the Odyssey 2 keyboard matrix (letters A–Z, digits 0–9, Space, Enter, Minus, Equals, Period, Slash, and numpad `+ / *`), so keyboard-driven games are fully playable.

***

## Running under pico-bootLoader

Instead of flashing this emulator as the only application on your board, you can install it under [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader). The bootloader turns an RP2350 board into a multi-system console: on power-on it shows a menu from which you pick an emulator or game, which is then launched straight from the SD card. Any reset or power cycle brings you back to that menu, so you no longer have to reconnect the board to a computer to switch systems.

Alongside pico-pacPlus, the bootloader can run the NES, SNES, Game Boy / Game Boy Color, Sega Master System / Game Gear, Sega Mega Drive / Genesis and PC Engine emulators, plus native *Doom* and *Duke Nukem 3D* ports.

**You do not have to build anything.** The bootloader's releases page provides a prebuilt bootloader UF2 for each supported board plus `pico-bootLoader_sdcard.zip`, an SD card archive containing ready-to-use emulator builds. In short:

1. Flash the bootloader UF2 for your board via BOOTSEL.
2. Unpack `pico-bootLoader_sdcard.zip` onto a FAT32 or exFAT SD card.
3. Copy your cartridge dumps to `/roms/O2E` and the Odyssey 2 BIOS to `/bios/o2rom.bin`, exactly as for a standalone install. The BIOS is not included in the archive — see [BIOS](#bios).
4. Insert the card and power on.

> [!NOTE]
> pico-bootLoader requires an **RP2350** board; RP2040 boards are not supported, because the flash layout and UF2 checks are RP2350-specific. See the bootloader's own readme for the current list of supported boards and for the SD card layout.

When the emulator runs under the bootloader, the settings menu gains an extra **Return to boot loader** entry that takes you back to the picker.

Each emulator installed under the bootloader keeps its own settings file and its own [recently played list](#recently-played-games), so they never overwrite each other's.

If you do want to build the emulator for the bootloader yourself, use the `-b` flag described in [Building from source](#building-from-source). Those builds are relinked to the application partition at `0x10080000` and are written to the `releases_bl` folder instead of `releases`. Note that the binaries on this project's releases page are standalone builds and will **not** work under the bootloader.

***

## Building from source

### Prerequisites

- The [Raspberry Pi Pico SDK](https://github.com/raspberrypi/pico-sdk), with the `PICO_SDK_PATH` environment variable set.
- CMake 3.13 or later.
- The ARM GCC toolchain (and, for RISC-V builds, the RISC-V toolchain in `$PICO_SDK_PATH/toolchain/RISCV_RPI_2_0_0_2/bin`).
- `picotool` on the `PATH`.

### Clone and build

```bash
git clone --recurse-submodules https://github.com/PicoPlus-devel/pico-pacPlus.git
cd pico-pacPlus
chmod +x pico_shared/bld.sh buildAll.sh
```

Run `./buildAll.sh` to build every supported configuration and collect the resulting UF2 files in the `releases/` folder. Copy the `.uf2` matching your board to your Pico via BOOTSEL.

To build a single configuration, use `./bld.sh` (a thin wrapper around `pico_shared/bld.sh`):

```
Usage: ./bld.sh [-d] [-2 | -r] [-w] [-u] [-m] [-D] [-e] [-b] [-t path to toolchain] [-p nprocessors] [-c <hwconfig>]
Options:
  -d: build in DEBUG configuration
  -2: build for Pico 2 board (RP2350)
  -r: build for Pico 2 board (RP2350) with riscv core
  -u: enable PIO USB support (RP2350 only)
  -w: build for Pico_w or Pico2_w
  -m: run cmake only, do not build the project
  -e: use the pico-extras based I2S audio driver (default: legacy custom driver)
  -b: (RP2350 only, must also use -2) build for the resident emuLoader bootloader; relinks the
      image to the application partition at 0x10080000 instead of 0x10000000 and copies the
      resulting UF2 to releases_bl instead of releases
  -D: Force DVI over HSTX
  -c <hwconfig>: specify the hardware configuration
     1: Pimoroni Pico DV Demo Base (Default)
     2: Breadboard with Adafruit DVI Breakout Board and MicroSD card breakout board / Custom PCB
     3: Adafruit Feather RP2040 DVI
     4: Waveshare RP2040-PiZero
     5: Adafruit Metro RP2350
     6: Waveshare RP2040-Zero/RP2350-Zero with custom PCB
     7: WaveShare RP2350-PiZero (PIO USB enabled)
     8: Adafruit Fruit Jam (PIO USB enabled)
     9: WaveShare RP2350-USBA (PIO USB enabled)
     10: Spotpear HDMI board
     12: Murmulator M1
     13: Murmulator M2 (RP2350 only)
     14: Adafruit Feather RP2350 with TLV320DAC3100 I2S DAC, SD card breakout and PIO USB
     15: Olimex RP2040-PICO-PC with a Pico 2 (RP2350 only)
     17: Pico Computer 3 (PC3): HSTX video, I2S audio, USB hub (RP2350 only)
     18: Waveshare RP2350-PiZero on a PCB designed by Liu Szuping: HSTX video, I2S audio, BlueRetro - PIO USB enabled, -u implied.
     19: Adafruit Fruit Jam with the Fruit Jam Touch Deck 2.8" (ILI9341 LCD). Console over USB - PIO USB enabled, -u implied.
```

When using Visual Studio Code, choose the Release or the RelWithDebInfo build variant.

> [!WARNING]
> The emulator overclocks the Pico (to 252 MHz on most configurations) to reach full speed. Overclocking can reduce the Pico's lifespan. Use this software at your own risk — I take no responsibility for any damage to your Pico or connected peripherals, including damage caused by incorrect wiring or voltages.

***

## Flashing

1. Hold the **BOOTSEL** button on the Pico while connecting it to a computer via USB.
2. The board mounts as a USB mass-storage device.
3. Copy the appropriate `.uf2` file to the device.
4. The board reboots automatically and starts the emulator.

***

## License

- **O2EM / O2EM2 emulator core**: [Clarified Artistic License](o2em2-1.51/LICENSE.TXT)
- **pico_shared**: GNU GPLv3
- **pico_lib (DVI driver)**: MIT License
- **tusb_xinput**: MIT License
- **pico_hdmi**: Unlicense license
***

## Credits

### Emulation core and framework

- [O2EM](https://sourceforge.net/projects/o2em/) — original Odyssey 2 emulator by [Daniel Boris](https://sourceforge.net/projects/o2em/), continued by [Andre de la Rocha](https://sourceforge.net/projects/o2em/).
- [O2EM2](https://music.mzis.net/bin/o2em2/) — enhanced O2EM fork by [LABBE Corentin](https://music.mzis.net/).
- [pico-infonesPlus](https://github.com/PicoPlus-devel/pico-infonesPlus) — shared video, audio, menu, and SD card infrastructure, by Frank Hoedemakers.
- Pico port, SD card support, menu system, and platform integration by [@fhoedemakers](https://github.com/fhoedemakers).

### Video and display

- [PicoDVI](https://github.com/Wren6991/PicoDVI) — DVI output library by Wren6991.
- [pico_lib](https://github.com/shuichitakano/pico_lib) — PicoDVI driver by [Shuichi Takano](https://github.com/shuichitakano).
- [pico_hdmi](https://github.com/fliperama86/pico_hdmi) — HSTX HDMI/DVI driver with audio by [fliperama86](https://github.com/fliperama86).

### Storage

- [pico_fatfs](https://github.com/elehobica/pico_fatfs) — FatFs SD card driver by [elehobica](https://github.com/elehobica).

### USB and controllers

- [TinyUSB](https://github.com/hathach/tinyusb) — USB host stack.
- [Pico-PIO-USB](https://github.com/sekigon-gonnoc/Pico-PIO-USB) — software USB host implementation on PIO, by [sekigon-gonnoc](https://github.com/sekigon-gonnoc), used to expose a second USB port for controllers.
- [tusb_XInput](https://github.com/Ryzee119/tusb_XInput) — XInput controller driver by [Ryzee119](https://github.com/Ryzee119).
- NES gamepad and Wii Classic Controller support contributed by [PaintYourDragon](https://github.com/PaintYourDragon) and [Adafruit](https://github.com/adafruit).

### Hardware and assets

- PCB design by [John Edgar Park](https://twitter.com/johnedgarpark).
- Additional PCB design and 3D-printable case by [Gavin Knight (DynaMight1124)](https://github.com/DynaMight1124).
- Metadata box art sourced from [odyssey2.info](https://odyssey2.info), and since v0.8.1 also from [libretro-thumbnails](https://github.com/libretro-thumbnails). The names and checksums of the games come from [No-Intro](https://no-intro.org/) by way of [libretro-database](https://github.com/libretro/libretro-database). The descriptions added in v0.8.1 were written with the assistance of AI, with [IGDB](https://www.igdb.com/) as the main source of the facts.
- The games were added to the metadata pack with `tools/mkmetadata.py`. A description is at the top of that file.
- Olimex RP2040-PICO-PC support, including sound through its audio jack, by [DnCraptor](https://github.com/DnCraptor).
- Pico Computer 3 support by [javavi](https://github.com/javavi).
- PCB design for the Waveshare RP2350-PiZero by Liu Szuping ([szuping](https://github.com/szuping)).

### Contributions and assistance

- [Anthropic Claude Opus](https://www.anthropic.com/claude/opus) assisted with the Pico port of the O2EM emulator core, general code optimizations, the graphical menu with the picture and the tune of its splash screen, the tool that extends the metadata pack, and the documentation.
