# CHANGELOG

**v0.9** adds a graphical menu to the RP2350 boards, with the box art and details of the selected game beside the list, settings that open over the running game, three color themes and a splash screen with a tune. The metadata pack now covers more than three times as many games.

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


# v0.9

## What's new

Boards with an RP2350 (such as the Raspberry Pi Pico 2) have a new, graphical menu. The buttons work as before. Boards with an RP2040 keep the text menu.

- **Game list.** The box art, genre, year, developer and number of players of the selected game are shown beside the list. This needs the [metadata pack](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/O2EMetadata.zip) on the SD card; without it, a QR code leads to the download. With *Box art in list* turned off in the settings menu, the list uses the full width of the screen.
- **Game information.** START shows the box art with the full description, which can now be scrolled.
- **Settings.** The settings are grouped, with switches and sliders. During a game they open over the game, which remains visible behind them. The recently played games, the controller test, USB drive mode, messages and the progress screen have the same look.
- **Themes.** Choose Dark, Light or NES grey with Theme in the settings menu. This replaces the two settings for the text and background color; colors chosen before are no longer used.
- **Splash screen.** A new splash screen, with a game playing on the television, a short 8-bit tune and a small firework. *Startup tune* in the settings menu turns it off.
- **Button clicks.** The menu can click when a button is pressed. Turn it on with *Button clicks* in the settings menu.
- **No SAVE button.** The graphical menu saves changed settings when the settings are closed. *UNDO* takes the changes back, and *DEFAULT* restores the default values.

The [metadata pack](https://github.com/PicoPlus-devel/pico-pacPlus/releases/latest/download/O2EMetadata.zip) now has box art and a description for 164 games and versions, instead of 49. To get them, download the pack again and copy it over the old one on the SD card. This also works with the RP2040 boards.

The settings menu also has a new option *Reboot*, on all boards. *System info*, in the graphical menu, shows the version, the board configuration, the available space on the SD card, in flash memory, in SRAM and in PSRAM, and a QR code with the link to GitHub.

See [Graphical menu](https://github.com/PicoPlus-devel/pico-pacPlus/blob/main/README.md#graphical-menu-rp2350).

## Fixes

- **Xbox One and Xbox 360 controllers.** The menu showed the names of the A and B buttons the wrong way round.
- **RP2350 boards without PSRAM, such as a Raspberry Pi Pico 2, on HDMI:** games crashed after they were written to flash memory. This fault was introduced with the progress bar.
- **Quit game and Reset game** in the settings menu no longer react to LEFT and RIGHT, only to the play button. This applies to all boards.
- The message for a game that does not fit in flash memory showed wrong numbers.
- RP2040: on the game information screen, the texts of a game without box art were printed over each other.
- RP2040: the screen saver skips a picture that is too large for the memory. The emulator stopped on it before.
- PicoPocket: the speaker no longer pops when sound starts and stops.
- PicoPocket: the controller test in the settings menu shows the built-in buttons, and SELECT + UP leaves it. Before, it did not react and the board had to be switched off.
- PicoPocket with a Pico 2: the sound no longer drops out for a moment every few seconds.
- RP2350 boards: the sound of a game, or of a WAV file played in the menu, no longer has a very short gap every six seconds.
- RP2040: on the game information screen, the text beside the box art lines up with the text below it, and a description that is too long ends with "...".
- When the board was reset while it read the SD card, the card was sometimes not found until the next reset.

# v0.8

## What's new

- **Adafruit Fruit Jam Touch Deck.** The emulator now runs on an Adafruit Fruit Jam with the [Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) display instead of a monitor. Sound comes from the speaker or the headphone jack of the Fruit Jam. See [Fruit Jam Touch Deck](https://github.com/PicoPlus-devel/pico-pacPlus#fruit-jam-touch-deck).
- **PicoPocket and PicoPocket Royale.** The emulator now runs on these handhelds, with a Raspberry Pi Pico 2 or a Raspberry Pi Pico, using their own display, buttons and speaker. If the colors look wrong, switch on Invert Colors in the settings menu. See [PicoPocket and PicoPocket Royale](https://github.com/PicoPlus-devel/pico-pacPlus/blob/main/README.md#picopocket-and-picopocket-royale).
- **USB controllers.** A USB controller that briefly stopped responding stayed unresponsive until it was plugged in again. It now recovers by itself.
- **Volume.** *Fruit Jam Volume Control* in the settings menu is now called *Volume* and also sets the level of the PicoPocket handhelds and the audio jack of the Olimex RP2040-PICO-PC. A short tune plays while it is selected, so you can hear the level. START + LEFT/RIGHT changes it during a game, as on the Fruit Jam.
- Includes the changes of v0.7_bl (see [HISTORY.md](https://github.com/PicoPlus-devel/pico-pacPlus/blob/main/HISTORY.md)), which so far were only in pico-bootLoader's SD-card archive.

## Fixes

- **Boards with a Raspberry Pi Pico (RP2040):** a fault in the video output could make the picture freeze. It was found in the Game Boy emulator, which uses the same video code.

# previous changes

See [HISTORY.md](https://github.com/PicoPlus-devel/pico-pacPlus/blob/main/HISTORY.md)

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
