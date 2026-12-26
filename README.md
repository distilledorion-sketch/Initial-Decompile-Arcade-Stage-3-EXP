# How Initial D Arcade Stage 3 works

What the arcade game **Initial D Arcade Stage Ver.3** (Sega, NAOMI 2, GDS-0033) does and why, worked out from its program: one folder per part of the game, with the explanation beside the code,
in ordinary C++ with named fields and normal numbers.

- **No game files are here:** no program, disc, BIOS, key, picture, model, sound or music. To run the tests you need your own copy of the program.
- **It cannot be played or built into a game.** It is there to be read and checked.
- This is an unofficial fan project. It has nothing to do with Sega, Kodansha or Shuichi Shigeno. Initial D and all names belong to their owners.
- Names are ours unless a page says they are Sega's. `(?)` marks a guess.

**The rules of the game are readable and verified:** a race against the computer, the story and its screens, time attack, the Bunta Challenge, two linked cabinets, credits, the card, the cameras,
and what is shown in a race, around it and while nobody plays. So are the menus and panels as you see them, loading, models and textures, how a car is put together, and the machine around the
game. 147 tests compare it with the original program. What is not explained creates and deletes objects or never runs ([REST.md](REST.md)).
It is a description of the game, not a game that can be built and played. **New here? Read [TOUR.md](TOUR.md)**, which walks from the coin to the result. Or start with `update_race()` in [rules/race_flow.cpp](rules/race_flow.cpp)
for the order of events, or [race/race.cpp](race/race.cpp) for the physics.

| Part | What it explains | Original code |
| --- | --- | --- |
| [race](race/README.md) | The order of one update, car against car, falling off the road | `0C159920`, `0C157AE0`, `0C157880` |
| [rules](rules/README.md) | A race from standby to fade-out: phases, time limit, goal, gap, results, records, the race display, headlights | `0C05FDC0`, `0C05C4A0`, `0C0680C0`, `0C0654E0` and others |
| [story](story/README.md) | Opponents, weather, points, the dialogue language, what comes next. [Every screen before and after a race](story/SCREENS.md), endings, advice for beginners | `0C133CA0`, `0C0F6D40`, `0C08E400` and others |
| [sequence](sequence/README.md) | How the parts of a play follow each other, all menus and jumps, how a challenger breaks in, [with what every screen starts](sequence/STARTS.md) | see there |
| [credits](credits/README.md) | Paying, coins, "Continue?", GAME OVER | see there |
| [bunta](bunta/README.md) | The Bunta Challenge: courses, levels, how strong he gets | see there |
| [time_attack](time_attack/README.md) | Time attack from course choice to record | see there |
| [versus](versus/README.md) | Two cabinets: what they send, how their clocks stay together, winner stays, boost vote | see there |
| [cards](cards/README.md) | What is on a player's card, how it is packed, scrambled, renewed and refused, and what the cabinet remembers | see there |
| [garage](garage/README.md) | Tuning and dress-up parts after a race | `0C06FA00`, `0C071300` |
| [records](records/README.md) | The cabinet's rankings, and the passwords for Sega's ranking page | `0C032160`, `0C0DE100` |
| [controls](controls/README.md) | Force feedback: what the wheel does under your hands | `0C15A5E0` |
| [sound](sound/README.md) | Engine, turbo, blow-off, misfiring, tyre squeal | `0C0C4360`, `0C142120` |
| [effects](effects/README.md) | Tyre smoke, spray, dust, skid marks, glare of headlights, how smoke moves and is drawn, reflections on the paint, the sun in the lens, streaks behind tail lamps | `0C060860`, `0C0610C0`, `0C0D36A0`, `0C048A60` |
| [loading](loading/README.md) | Everything between the last menu and 3-2-1: pictures, order, the grid, number plates, the files of a course | `0C061B00`, `0C042700`, `0C0E49A0` |
| [models](models/README.md) | Model and texture files field by field, loading them, looking at a point, perspective | `0C1D5960`, `0C1D4C40`, `0C06C9C0` |
| [panels](panels/README.md) | Every flat page: results, garage, talks, questions, card, rankings, password, lesson; how numbers and text are put together | `0C0ECF60`, `0C116360`, `0C0F69E0`, `0C102F40` |
| [panels3d](panels3d/README.md) | The menus before a race as you see them: courses, opponents, cars, tuning courses, the name | `0C193740`, `0C194C60`, `0C196CE0`, `0C1B6020` |
| [display](display/README.md) | The race display, start signal and course map, the cup of water, and the glow around strong drivers | `0C0C96A0`, `0C0C3240`, `0C17D2A0`, `0C17B0A0` |
| [scenery](scenery/README.md) | Which pieces of a course are shown, day, night and rain, light and fog, trees, spectators, leaves, crows | `0C042700`, `0C1ACC40`, `0C17F7E0` |
| [leftovers](leftovers/README.md) | The last 191 routines that had no source anywhere, and what they turned out to be | see there |
| [hardware](hardware/README.md) | The machine around the game: card reader, disc files, sound, link between cabinets, buttons and lamps, tests | `0C0B09C0`, `0C04C980`, `0C04C860` |
| [LIBRARY.md](LIBRARY.md) | The third of the program that is not Initial D: Sega's, NEC's and other libraries, which is where and what for | |
| [UNUSED.md](UNUSED.md) | Everything unused on the disc and in the program, in one list | |
| [files](files/README.md) | File formats and names, with an unpacker for `.nz` files. What lies on the disc unused, and what is missing there | `0C04E480`, `0C04E220` |
| [startup](startup/README.md) | Switching on, the outermost loop, and the developer menu left in the game | `0C056D80` |
| [devtools](devtools/README.md) | The developers' own screens: the tool that made the replay cameras, pages of numbers, test screens | see there |
| [attract](attract/README.md) | What the cabinet shows while nobody plays, the other cabinet's race on the idle one, the first title, and how a game starts | `0C02CA00` |
| [driving](driving/README.md) | How the player's car steers, drifts and accelerates. Also [techniques, measured](driving/TECHNIQUES.md) | `0C15CEC0` |
| [rival](rival/README.md) | How computer opponents drive, and what makes them different | `0C15B0A0` |
| [camera](camera/README.md) | All cameras of a race and of replays, and what a replay records | see there |
| [cars](cars/README.md) | How a car is [put together from 212 places](cars/ASSEMBLY.md), painted, and drawn from its state: wheels, lamps, light on the road, shadow | see there |
| [contact](contact/README.md) | Wheels on the road, jumps, walls | `0C158200` |
| [road](road/README.md) | The course as a mesh, how points are found on it, and an older way that is still there | `0C022CE0`, `0C022D20` |

**[ADDRESSES.md](ADDRESSES.md) finds the explanation when all you have is an address** in the program, from a debugger for example. **[CLASSES.md](CLASSES.md) lists the names Sega gave the program's 549 classes**, with their methods and the files here that explain them. **[SEGA_NAMES.md](SEGA_NAMES.md) has the method and file names Sega's programmers left in their messages**, and what follows from them. What only creates and connects things was
measured instead of written out: **[OBJECTS.md](OBJECTS.md) says what every object starts with, [OPENINGS.md](OPENINGS.md) what each part of the game loads and sets up when it opens** and what it lets go when it closes. **[DISCOVERIES.md](DISCOVERIES.md) collects what the code gives away about the game**, from hidden codes to bugs nobody noticed. [verify](verify/README.md) is how all of this is proven.

## What is not certain

- About 3,500 instructions of the game were read, but no test has reached them.
- The notes marked `(?)`. Most need a running cabinet, papers about the hardware, or the people who made the game.
- Drawing and sound were compared by what is asked of them, not by what is seen or heard.

## Running the tests

They need Linux (or WSL), python3, g++ and an x86 processor with FMA. `IMAGE` is your own copy of the main program, loaded at `0C020000`:

```
export IMAGE=/path/to/idas3_main_0C020000.bin PROG=/some/folder JOBS=8
python3 -B tools/all_tests.py build 9999
python3 -B tools/all_tests.py run 9999
```

The programs named `*_on_roads.cpp` in `tools` drive whole races in both codes. They also need an unpacked image of your own disc.
