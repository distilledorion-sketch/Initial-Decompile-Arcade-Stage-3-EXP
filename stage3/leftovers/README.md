# The last routines without source

On 24 December 2026 a small program (not included) followed every call and every method table of the main program and found 191 routines that no source in this project defined: about
2,900 of 597,500 instructions, half a percent. This is what they are. The project's older figure, "2,148 unassigned addresses", counts something else: nearly all of those are labels inside
known routines, data or padding.

| Routines | What they are | Proof |
| ---: | --- | --- |
| 120 | Methods that do nothing: most are empty hooks of the start areas' classes, `0C03DA20` to `0C040AA0` | Run by `verify/leftovers_test.cpp` |
| 9 | Methods that return 1 | Same |
| 30 | Methods that take an object apart: put the base class's method table back, call its destructor, release the memory if asked | Same, with the routines each one calls |
| 7 | Small steps of screens: [small_methods.cpp](small_methods.cpp) | Compared update by update |
| 6 | One-liners: read or clear one field (`0C0EC0C0`, `0C18A7E0`, `0C0256A0`, `0C228D00`, `0C1190E0`), pass a call on (`0C22B300`) | Read only |
| 2 | Set a camera's pose: copy 52 bytes, set a flag (`0C09EFA0`, `0C09DB20`) | Read only |
| 2 | Print how much memory is free, for the developers (`0C22AFC0`, `0C22B020`) | Read only |
| 11 | The C++ runtime: comparing types, converting between classes, ending the program (`0C2240A0` to `0C225C60`) | Read only |
| 2 | Mathematics: a square root in software (`0C2213C0`), the core of the tangent (`0C1FA200`) | Read only |
| 1 | A write to a hardware register (`0C20C420`) | Read only |
| 1 | Not a routine: the clean-up end of `race_initialize_runtime` (`0C067808`) | Read only |

## Routines nothing refers to

A small program (not included) starts at the first instruction and follows every address in code and data. About 1,060 of the 6,600 routines are never reached: 68,000 instructions in the game's own part, one in
twelve. They never run. Most are ordinary: the compiler built short routines, constructors above all, into the places that use them and still left a copy. Some are leftovers of the development:

| What | Where |
| --- | --- |
| **A second road.** Triangles and squares instead of the strips the game uses now: find the piece under a point, height, slope, walls, a line of sight | `0C0C0840` to `0C0C1920` |
| **A third one**, smaller, now explained in [road/old_path.h](../road/old_path.h): load a road, take a point from it | `0C071B00`, `0C071FC0`, `0C072E40` |
| The old demo `ADemo`: Takumi against Ryosuke on Akina at night | `0C0445A0` to `0C046D00` ([attract/SHOW.md](../attract/SHOW.md)) |
| A newer Happogahara, `ACourse_VH_3` | `0C1A7C40`, `0C1A85A0` ([scenery](../scenery/README.md)) |
| Loading a camera application from a file, with an "advanced" one that keeps its own recording. A second tool for the cameras of the attract film, beside the one in [devtools](../devtools/README.md) | `0C0B8A60`, `0C0BE1C0`, `0C0BF120` |
| An earlier ranking page | `0C06CB60`, `0C06D720`, `0C06DAA0`, `0C06D580` |
| The distance to the rival as its own class of number, `iPolPlusMinus`; the race display draws it differently | `0C0DCF40`, `0C0DCE80` |
| A page with all rivals' faces | `0C111340`, `0C111DA0` |
| Making and reading sample cards of the older games, see [cards/old_formats.h](../cards/old_formats.h) | `0C167A80`, `0C0AFFE0` |
| A two-camera shake, turning with quaternions | `0C09F600`, `0C024C40`, `0C024EA0` |

## Routines that only pass a call on

They belong to parts that are explained elsewhere, have a source of their own in the project and hold nothing to explain. Listed so that nobody has to look again.

| Routines | What they do |
| --- | --- |
| `0C14E0A0`, `0C14E0C0`, `0C14E4E0`, `0C14E860`, `0C14E880`, `0C14E8A0`, `0C14E8C0`, `0C14E8E0`, `0C14E900` | A list in a developers' menu: line up and down, value up and down, find and print a line |
| `0C0818A0`, `0C081A60`, `0C07D0E0`, `0C07D1A0` | Two last screens of a time attack: wait until the card has been taken out; print the free memory at the end of a visit |
| `0C084740` | Loads the trees of a course: 40 bytes each |
| `0C087860`, `0C087980`, `0C075DA0`, `0C075DC0` | First and last step of a sequence of screens; empties a mode's list, asks for its last entry |
| `0C02E500`, `0C02E520`, `0C02E540` | What the show between games answers when somebody asks it about a game: always yes, a debug text, nothing |
| `0C0A3760`, `0C0ADA60`, `0C0D0400` | An empty step of a moving camera; a camera's matrix; sets one flag |
| `0C1920C0`, `0C192160`, `0C160020` | Names in the developers' list of saved cards; a line of their test program for the network |
| `0C021B02` | The end of the preparation of the memory heap (found as a routine only because of a jump into it) |

## From the seven small steps

- After losing to Bunta, START hurries his talk along. The screen closes by itself when he has finished.
- The game over picture after a Bunta race stays five seconds. START jumps to its last half second.
- A player's own choice of music in the options (setting 2) replaces the track the menu suggests.
