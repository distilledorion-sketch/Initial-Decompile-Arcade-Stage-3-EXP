<p align="center"><img src="icon.png" width="160" alt="SH-4AGE"></p>

<h1 align="center">SH-4AGE</h1>

<p align="center">Initial D Arcade Stage 1, 2 and 3 on Windows and Linux, and how the games work inside.</p>

<p align="center"><b><a href="https://github.com/distilledorion-sketch/SH-4AGE/releases/latest/download/SH-4AGE.zip">Download for Windows</a></b> &nbsp;·&nbsp; <b><a href="https://github.com/distilledorion-sketch/SH-4AGE/releases/latest/download/SH-4AGE-linux.tar.gz">Download for Linux</a></b></p>

![Stage 3, 21:9](screenshots/stage3_race.jpg)

| Stage 1 | Stage 2 | Stage 3 |
| --- | --- | --- |
| ![Stage 1](screenshots/stage1_film.jpg) | ![Stage 2](screenshots/stage2_film.jpg) | ![Stage 3](screenshots/stage3_film.jpg) |
| ![Stage 1, race](screenshots/stage1_race.jpg) | ![Stage 2, race](screenshots/stage2_race.jpg) | ![Start screen](screenshots/start_screen.jpg) |

## What it is

SH-4AGE runs the three Initial D games of Sega's NAOMI 2 arcade board on a PC. The name is the board's processor, the SH-4, and the engine of the AE86, the 4A-GE.

- [`program`](program) is the source of the program for Windows and Linux: window, picture, sound, controls, saving, the second player, and the arcade board behind it.
- [`stage3`](stage3/README.md) explains what Stage 3 does and why, in readable C++ with a page for each part: physics, rivals, rules, story, cards, cameras, sound, and what lies unused on the disc.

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
- Windows and Linux speak the same language on the line

**Controls**
- Keyboard, pad and steering wheel with force feedback; every key and button can be changed
- Settings for everything while the game runs (F1)

| The menu, F1 | The start-up animation |
| --- | --- |
| ![The menu, F1](screenshots/menu.jpg) | ![The start-up animation](screenshots/intro.jpg) |

## What you need

- Windows 10 (1903 or newer) or Windows 11, 64 bit, and a graphics card with Direct3D 11
- Or a 64 bit Linux from 2024 or newer (glibc 2.38, for example Ubuntu 24.04, Fedora 39, Debian 13), SDL 2, and a graphics card and driver with Vulkan 1.3
- About 700 MB of space for all three games
- Your own copies of the games:

| Game | Disc | Key chip | Set |
| --- | --- | --- | --- |
| Stage 1 | `gds-0025a.chd` | `317-0343-com.pic` | `initdexp` |
| Stage 2 | `gds-0027.chd` | `317-0357-exp.pic` | `initdv2e` |
| Stage 3 | `gds-0033.chd` | `317-0384-com.pic` | `initdv3e` |

A `.gdi` with its tracks works too, and the `.pic` can stay inside its `.zip`.

## Starting

1. Download [SH-4AGE.zip](https://github.com/distilledorion-sketch/SH-4AGE/releases/latest/download/SH-4AGE.zip) for Windows or [SH-4AGE-linux.tar.gz](https://github.com/distilledorion-sketch/SH-4AGE/releases/latest/download/SH-4AGE-linux.tar.gz) for Linux and unpack it anywhere.
2. Start `SH-4AGE.exe` (Linux: `./SH-4AGE`) and press Enter. Windows may warn about an unknown program, because it is not signed: "More info", "Run anyway".
3. Choose the folder your games are in. All three are found at once, also in folders inside it. This happens once and takes about a minute.
4. Left / Right chooses the game, Enter starts it.

On Linux the folder is chosen with zenity or kdialog. Without them, drag it onto the window or run `./SH-4AGE --setup /path/to/your/files`.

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

Windows: Visual Studio with "Desktop development with C++" is all it takes. Run `program\build.bat`; it makes `program\build\IDAS_TEST.exe`, which can be started right there.

Linux: gcc 13, cmake, ninja, SDL 2 and DXVK 3.2.1 as a native library. `program/build.sh` says how and puts the result in `program/out`.

## How it works

The games are SH-4 programs. SH-4AGE reads them from your disc and translates them to the PC's processor while they run. The rest of the board, with its graphics chip, sound chip, card reader and wheel board, comes from [Flycast](https://github.com/flyinghead/flycast) 2.7, changed for these three games. On Linux, Direct3D comes from [DXVK](https://github.com/doitsujin/dxvk) and the window, sound and controls from SDL. Start-up, frame interpolation, wide pictures, the link between two cabinets, saving and the menus are in [`program/front`](program/front).

The games run at 59.79 steps a second, as on the board. Every setting for the picture changes only what is drawn, never how a car drives.

## Not tried yet

- A steering wheel and a pad of real hardware
- The Linux version with a graphics card: it was tested in Ubuntu 24.04 with a software driver, which draws the transparency settings "Per Triangle" and "Fastest" wrong; the default is right
- A Steam match between two accounts, two separate PCs on one network, and Windows and Linux finding each other by search

## Licence

The program is free software under the GNU General Public License, version 2 ([LICENSE](LICENSE)). The libraries in `program/hardware/core/deps` have their own licences beside them.

An unofficial fan project, not connected with SEGA, Kodansha or Shuichi Shigeno. Initial D and the games belong to their owners.
