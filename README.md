<p align="center"><img src="icon.png" width="160" alt="SH-4AGE"></p>

<h1 align="center">SH-4AGE</h1>

<p align="center">Initial D Arcade Stage 1, 2 and 3, decompiled to C++ and playable on Windows.</p>

<p align="center"><b><a href="https://github.com/distilledorion-sketch/SH-4AGE/releases/latest/download/SH-4AGE.zip">Download for Windows</a></b> &nbsp;·&nbsp; <b><a href="https://github.com/distilledorion-sketch/SH-4AGE/releases/download/v1.2/SH-4AGE-linux.tar.gz">Linux (version 1.2)</a></b></p>

![Stage 3, 21:9](screenshots/stage3_race.jpg)

| Stage 1 | Stage 2 | Stage 3 |
| --- | --- | --- |
| ![Stage 1](screenshots/stage1_film.jpg) | ![Stage 2](screenshots/stage2_film.jpg) | ![Stage 3](screenshots/stage3_film.jpg) |
| ![Stage 1, race](screenshots/stage1_race.jpg) | ![Stage 2, race](screenshots/stage2_race.jpg) | ![Start screen](screenshots/start_screen.jpg) |

## What it is

SH-4AGE is a decompiler and a program for the three Initial D games of Sega's NAOMI 2 arcade board. It turns your own discs into readable C++, compiles it, and the games run from that code. The name is the board's processor, the SH-4, and the engine of the AE86, the 4A-GE.

- `source.zip` on the [release page](https://github.com/distilledorion-sketch/SH-4AGE/releases/latest) is the source of version 2: the decompiler with its names and notes, and the program.
- [`program`](program) is the source of version 1.2 for Windows and Linux, which translates the games while they run.
- [`stage3`](stage3/README.md) explains what Stage 3 does and why, in readable C++ with a page for each part: physics, rivals, rules, story, cards, cameras, sound, and what lies unused on the disc.

## The decompiled games

After the first start the C++ of the games is in `make\source\new`:

| Folder | What it is |
| --- | --- |
| `stage1`, `stage2`, `stage3` | the three games |
| `stage4`, `stage5`, `stage6` | their test menus |

- Routines, structures, variables and fixed data have names that say what they hold
- Remarks say what a routine does and where the three games differ
- Together more than 900,000 lines
- The code is made from your discs on your PC. The download holds the decompiler, the names and the remarks

## Features

**The games**
- Stage 1, Stage 2 and Stage 3 (export versions), from switching on to game over
- No BIOS: the program does the board's start-up itself, with a start-up animation of its own
- Coins or free play, the Initial D card with your car and progress, one for each game
- Sega's test menu and the developers' menu that is still in all three games

**Picture**
- 480 to 2880 lines
- 4:3, 16:9, 21:9 or stretched. In the wide ones the numbers, the map and the dial move to the edges, and races, replays and the opening films fill the screen
- Frame rates from 60 to 1000, the same as the screen, or unlimited. The pictures in between are worked out; the game itself keeps its own speed
- Field of view from 80 to 140 %, greater view distance
- Texture upscaling 2x and 4x, texture packs, 16x filtering
- Resolution that lowers itself when the graphics card cannot keep up

**Two players**
- Two PCs linked like two cabinets, with the games' own linked play
- Over the local network, or over Steam with a code or a random opponent

**Controls**
- Keyboard, pad and steering wheel with force feedback; every key and button can be changed
- Settings for everything while the game runs (F1)

| The menu, F1 | The start-up animation |
| --- | --- |
| ![The menu, F1](screenshots/menu.jpg) | ![The start-up animation](screenshots/intro.jpg) |

## What you need

- Windows 10 (1903 or newer) or Windows 11, 64 bit, and a graphics card with Direct3D 11
- For version 1.2 on Linux: a 64 bit Linux from 2024 or newer (glibc 2.38, for example Ubuntu 24.04, Fedora 39, Debian 13), SDL 2, and a graphics card and driver with Vulkan 1.3
- About 2 GB of space for all three games
- Your own copies of the games:

| Game | Disc | Key chip | Set |
| --- | --- | --- | --- |
| Stage 1 | `gds-0025a.chd` | `317-0343-com.pic` | `initdexp` |
| Stage 2 | `gds-0027.chd` | `317-0357-exp.pic` | `initdv2e` |
| Stage 3 | `gds-0033.chd` | `317-0384-com.pic` | `initdv3e` |

A `.gdi` with its tracks works too, and the `.pic` can stay inside its `.zip`.

## Starting

1. Download [SH-4AGE.zip](https://github.com/distilledorion-sketch/SH-4AGE/releases/latest/download/SH-4AGE.zip) and unpack it into a new folder.
2. Start `SH-4AGE.exe` and press Enter. Windows may warn about an unknown program, because it is not signed: "More info", "Run anyway".
3. Choose the folder your games are in. All three are found at once, also in folders inside it. They are decompiled and compiled once, which takes about 20 minutes for all three and longer on a slow PC.
4. Left / Right chooses the game, Enter starts it.

Cards and settings of version 1 are not taken over.

| | Keyboard | Pad |
| --- | --- | --- |
| Steer | Left / Right | left stick |
| Accelerator, OK | Up | right trigger |
| Brake, back | Down | left trigger |
| Shift up / down | X / Z | RB / LB |
| Change view | C | Y |
| Start | Enter | Start |
| Insert coin | 5 | Back |
| Put your card in | K | D-pad up |
| Test / service button | F2 / F3 | |
| Menu | F1 | right stick click |
| Full screen | F11 | |
| Leave the game | Esc | |

## Building

Version 2: Visual Studio with "Desktop development with C++". Unpack `source.zip` and run `build.bat`.

Version 1.2, Windows and Linux: `program\build.bat` and `program/build.sh`.

## How it works

The games are SH-4 programs. On the first start the decompiler reads them from your disc, works out routines, structures and types, and writes them as C++. A small compiler in the download turns that into the PC's own code. The rest of the board, with its graphics chip, sound chip, card reader and wheel board, comes from [Flycast](https://github.com/flyinghead/flycast) 2.7, changed for these three games.

The games run at 59.79 steps a second, as on the board. Every setting for the picture changes only what is drawn, never how a car drives.

## Not tried yet

- A steering wheel of real hardware
- A Steam match between two accounts, and two separate PCs on one network

## Licence

The program is free software under the GNU General Public License, version 2 ([LICENSE](LICENSE)). The libraries in `program/hardware/core/deps` have their own licences beside them.

An unofficial fan project, not connected with SEGA, Kodansha or Shuichi Shigeno. Initial D and the games belong to their owners.
