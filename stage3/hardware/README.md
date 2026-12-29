# The cabinet around the game

| File | What it explains |
| --- | --- |
| [card_reader.h](card_reader.h), [card_reader.cpp](card_reader.cpp) | The serial line to the magnetic card reader: packets, checks, time limits, the thirteen commands, errors |
| [card_tests.h](card_tests.h), [card_tests.cpp](card_tests.cpp) | Starting the reader, the developers' "Card Test", and an endurance test of the whole cabinet |
| [files.h](files.h), [files.cpp](files.cpp) | How a file is found, and how it is loaded at once or little by little |
| [sound.h](sound.h), [sound.cpp](sound.cpp) | Effects, tunes and recordings: asking, fading, stopping, replacing |
| [low_level.h](low_level.h), [low_level.cpp](low_level.cpp) | Not the game but what it stands on: dividing whole numbers, how a thrown error finds the routine that catches it, what happens around an interrupt (the last read, not compared) |
| [network.h](network.h), [network.cpp](network.cpp) | The link board: how the cabinets find each other, and the exchange once per update |
| [cabinet.h](cabinet.h), [cabinet.cpp](cabinet.cpp) | Memory, the timer, the motor of the wheel, collecting the buttons |
| [diagnostics.h](diagnostics.h), [diagnostics.cpp](diagnostics.cpp) | A hidden code for the numbers of the boards, a page of loads, freezing the game, the check of the button board |

Each has a test `verify/hardware_*_test.cpp`. The hardware itself is replaced there: registers are listed at the end, not rewritten.

## The card reader

A page of diagnostics that is still in the program names everything: jobs (INIT, LOAD, READ ..), states of the line (WAIT_ACK, WAIT_STX ..) and results
(`NO CARD IN BOX`, `READERR T12` ..). Those names are Sega's.

**The line** runs at 9600 baud with 8 bits, even parity and one stop bit. A timer interrupt moves the bytes between two queues of 1,024 bytes and the port, so
the game never waits.

**A packet** is: start mark (2), length, opcode, three zero bytes, data, end mark (3), checksum. The length counts everything from itself to the end mark, and the checksum is
all of that combined with exclusive or. The answer has the same form. Its three bytes after the opcode are the results:

| Byte | Meaning |
| --- | --- |
| 1 | Bits 6 and 7: shutter (error, closed, open, moving). Bit 5: there are new cards in the box. Bits 0 to 4: 0 no card, 24 inside, 1 in the slot, anything else "other" |
| 2 | `0` fine, `1` read error, `2` write error, `3` stuck, `5` printing error, `Q` to `V` read error on one or two of the three tracks, a grave accent for the shutter |
| 3 | `0` fine, `2` disabled, `3` busy, `4` waiting for a card, `5` no card in the box |

**An exchange:** the program sends the packet, the reader acknowledges it (6), the program says "go ahead" (5), the reader answers. As long as it answers busy or waiting, the program says
"go ahead" again five times a second. A wrong checksum, a refusal (21) or silence costs one of five further tries; after that the port is opened again and the job has failed.

| Opcode | Job | Data | Patience |
| --- | --- | --- | --- |
| `10` | Initialize; with `1` a card inside is returned (?) | 1 | 2 s |
| `20` | Where is the card? | none | 0.1 s |
| `33` | Read. `0` first: read the stripe, `2`: only take the card in | 3 | 6 s |
| `40` | Cancel | none | 0.1 s |
| `53` | Write | 3 + 207 | 3 s |
| `78` | Print settings, always the same six digits | 6 | 0.1 s |
| `7A` | Teach the printer a letter of 24 x 24 dots | 1 + 72 | 0.2 s |
| `7C` | Print | 3 + text | 15 s |
| `80` | Return the card | none | 13 s |
| `A0` | Clean | none | 41 s |
| `B0` | New card from the box | 1 | 7.5 s |
| `C1` | Number of retries. Nothing asks for it | 1 | 0.1 s |
| `D0` | Shutter: `1` open, `0` close | 1 | 2 s |

**A job** begins with a Cancel, sent up to three times and then taken as done whatever comes back. Returning a card is only finished when the reader reports that the slot is empty, so
the game waits there for the player. After switching on the program waits two seconds, opens the shutter, lets the reader return a card that was left inside, and teaches the
printer twenty pictures: the stars.

**The shutter** is only moved if its sensor agrees with where it was put last. Otherwise the game shows the shutter error.

**Where the job stands** can be asked with `0C0B0BE0` (what to show); `0C0B0B80` forgets it, and `0C035760`, `0C0357A0` and `0C035A60` are the screen that asks for the cleaning card ([../attract/card_cleaning.h](../attract/card_cleaning.h)).

## Two test programs for the reader

- **Endurance test.** If bit 16 of the settings word (`0C04FCC0`, offset 12) is set, the program counts two minutes and then, on top of whatever is on the screen, exercises the motor of the
  wheel and the card reader for ever: it takes one new card, writes it, prints on it, opens and closes the shutter, reads it, and writes again. The counter on the screen is called
  `mechatest_cnt`. The attract film leaves the reader alone meanwhile. The settings are kept in the EEPROM of the cabinet; resetting them clears the bit, and nothing we found in this program sets it.
- **Card Test** is a screen of the [developer menu](../startup/README.md): READ, WRITE, PRINT with cards from the box or an inserted one, CLEANING, TEST (new card, write, print, read back, compare).

## Files

When the cabinet is switched on, the system copies the disc into the memory of the drive board (?); the game itself only reads that memory. **8 MB after the beginning of that memory an
ordinary ISO 9660 image starts.** The program calls it `/driveA`. It could have four such drives, but it only ever adds this one (`0C0566C0`).

- **A name** must begin with `/driveA/`, exactly like that. Names inside the image are looked up by the ISO 9660 library ("isofs"), which is not described here.
- **At once** (`load_file`): the program stops until it is done. Every name may also exist as `NAME.nz`, packed ([files](../files/README.md)); which of the two is asked for is up to the caller.
  A missing file is no error, the caller gets nothing. A packed one that cannot be unpacked is tried twice; then the background turns red and the game goes on without it.
- **Little by little** (`AFileLoader`): all waiting files share 64 KB per update, that is 3.75 MB a second. A packed file reads only an eighth of its share, 8 KB per update if it is alone.
  There are no priorities. Three files at the same time each take three times as long. The memory for a file is taken at the beginning, and whoever asked has to look whether it is there.
- **Wildcards** work only for the first match in every folder. After a miss the search builds a wrong name, and after several it writes over its own memory (`match_parts`). The
  developers' viewers used them. The loader of course paths (`0C0DE9A0`) searches in the same way, but with complete names: it puts `.bin` behind the name it is given and asks the same finder.

For somebody who wants to replace a file: size and place come from the image's own directory, nothing is checked, and a plain file is accepted
wherever the code first asks for the plain name (all effects and tunes do).

## Sound

The original's name for this part is `iSndMgr`. Three kinds of sound, each with its own rules:

| Kind | Files | How it works |
| --- | --- | --- |
| Effects | `sound/pack/PACK20` to `PACK25` | Loaded as whole banks. `PACK20` is always there, the others change with the screen |
| Tunes | `sound/pack/`, 39 of them | Notes for the sound chip ("MIDI"), one at a time: `TYPE`, `SELECT`, `RESULT`, and one for nearly every rival, for example `KEISUKE` |
| Streams | `sound/stream/`, 18 of them | Recordings read from the board's memory while they play: 13 songs, `WIN`, `LOSE`, `TIMEUP`, the credits, the logo |

- **Changing the set** (`change_sounds`): attract film, menus, result, race and ending each have a list of banks. Asking for the set that is there already does nothing at all, not even
  stop the music.
- **Polite effects:** a sound can be asked for "now", or politely. After a polite one, its bank ignores other polite ones for 10 to 29 updates, picked at random. That keeps bumps and voices from
  piling up.
- **Tunes** are started by a wish; they begin when loading is over, and their volume is then sent six times. Volume 0 is ignored: the old volume is sent instead.
- **Streams** fade by one step of 127 every update or slower. **A second fade does not end the first.** Both change the volume, and the older one wins until it has arrived. Fading back in too early
  therefore first finishes fading out.
- **One stream at a time.** Choosing one resets all eight ports. If the port of the last one had not been given back, the search for a free port could run past the end of its table.
- **Songs** are repeated from the beginning, except number 1 and number 13, which simply end.
- The race loads `PACK23` into two places. One is for the tyres; we found nobody who plays from the other (?).

## The link between the cabinets

[versus](../versus/README.md) describes what the cabinets tell each other. Below that there is a board with a small processor. The game carries its program (10 KB) and loads it into the board every time.

1. **SEAT NUMBER** in the test menu decides: 0 alone, 1 master, 2 slave. The program also knows 3, a cabinet that only listens and never sends. The menu does not offer it.
2. The board starts, and a few updates later it says how many cabinets it sees in the ring and which one this is. Up to 31 would fit; the game takes at most three.
3. For two seconds all cabinets exchange only a program number (`BBP-`) and a version with the country in it. The screen says CHECKING NETWORK NOW.
4. The greeting (`versus/cable.h`) has to succeed as well. **If anything fails, everything starts again, without end:** a cabinet set to seat 1 or 2 never starts alone.
5. From then on, once per update: own message out, everybody's messages in. A cabinet's own message comes back to it around the ring. If the board's counter stands still for 33 updates,
   the ring is broken, and the last good messages stay in use.

**A check that lets the wrong ones through:** the search notices cabinets with another program or another version, but the last test only looks whether the bit for "other version" is set and
then calls it a success. So a different version is always accepted, and a different program too if its version differs as well (`link_accepted`). Only later the country is compared
again, and then both show "Network Error!".

Who becomes host, joining and leaving are in `versus/session.h`. The routines from `0C160180` to `0C1618E0` are a text-only demo game of the link library (its classes are called
`ChaGame`, `ChaAdvertise` ..), left over: nothing calls any of the 78 routines from `0C1601A0` to `0C1618C0` or holds their address. The two at the ends are in use and not part of it: `0C160180` notes the board's record, `0C1618E0` makes the link manager.

## Memory, timer, wheel, buttons

- **Two heaps.** `LHeap` and `KLHeap` in the original. The main one lies behind the program, the second one takes 16 MB from `0D000000` and serves mostly things needed for a moment: headers, the unpacker, the sound driver on its way to the chip. Every piece
  costs 32 bytes extra, and the memory is always cleared. Pieces of a megabyte or more come from the beginning of a free piece, smaller ones from its end. Nothing is ever moved, so memory can
  fall to pieces, but released neighbours grow together again.
- **The timer** calls up to eight routines every three milliseconds (`0C14AAA0` sets how often). In this game: the card reader's line and the wheel motor's.
- **The motor** gets four bytes per command: command with the top bit set, two values of 7 bits, and a check. It answers with a position of 14 bits.
- **Buttons** are read once per picture. Whatever was pressed since the game last looked is kept, so a short press during a slow update is not lost.
- **If the button board is silent** for more than a second (after the first five), the cabinet shows COM. ERROR OCCURED BETWEEN NAOMI BD AND I/O BD. and stays there until it is switched off.

## What the program tells about itself

- **Every cabinet has a hidden code.** While nobody plays: hold the brake more than half way down, leave the accelerator alone, touch no button, and push the gear lever twice down, twice up, twice down, twice up. MAIN BD ID and
  DIMM BD ID, the numbers of the two boards, stay on the screen for ten seconds. A wrong push starts the code again (`0C075F20`).
- **The game can be stopped picture by picture.** The outermost loop only runs an update if the word at `0C99A8C8` is not 0. A routine for it is still there (left stops and lets go, right moves on by one; `0C021860`), but nothing calls it.
  Setting the word to 0 by hand has the same effect; the picture then stands still.
- **A page of loads** (`0C021580`) shows the time, how long the processor and the graphics chip took, in percent of a sixtieth of a second, free memory and free texture memory, buttons and levers as numbers, the state of the sound driver. Nothing
  calls it either. Both are ordinary methods of the program (`AApplication`, entries +80 and +72 in its table).
- **After switching on** the button board says what it can do. At least two players and 13 buttons for each, and some levers, or the screen says DOES NOT FULFILL THE GAME SPECS and stays (`0C0573E0`; `0C0576C0` clears its notes before).

`hardware_diagnostics_test`: 3,000,000 updates, 6,375,000 comparisons; the code was entered 51,477 times.

## Registers

| Address | What is there | Used by |
| --- | --- | --- |
| `FFE80000` to `FFE80024` | The serial port with queue ("SCIF", SCSMR2 ..): card reader | `0C14A000`, `0C14A2A0`, `0C14A3C0` |
| `A05F7000` to `A05F7020` | The drive board: address, data, direct memory access | `0C200A60` (32 bytes at a time), `0C200A00` |
| `A05F7018` to `A05F7028` | The link board in the same slot: control, address, data, status | `0C1E8860` to `0C1E9600` |
| `A05F7404` to `A05F7418` | Direct memory access for both of them: memory address, length, direction, start, busy | the same |
| `0C98B870` and on | Not a register: how long each part of the button board has been silent | `0C057660` |

## Left out

- The ISO 9660 library, zlib, the sound chip's driver and the streaming underneath `prepare` and `begin`, and the interrupt routines: library code that decides nothing about the game.
- Creating and deleting the objects of the original.
- Choosing engine sounds for a race (`0C142580`, `0C142680`): two free slots, one for the engine, one for the turbo. See [sound](../sound/README.md).
- The memory with a battery is in [cards](../cards/README.md), force feedback in [controls](../controls/README.md).
- `D2S_Interrupt` (`0C16C460` to `0C16C8C0`), named "interrupt" in the older source, is no hardware routine but the screen shown when another player breaks in.

## Oddities of the original

- An empty box of new cards is reported with "this card cannot be used" if a card is asked for anyway (`ask_new_card`).
- A lost line during a shutter command never ends the job by itself; only the error handling above it does.
- An answer of the reader with length 0 would be stored without end. A real reader does not send one.
- In the Card Test, CLEANING runs the full test as well, because the step is not left. Both share one step counter.
- The steps the Card Test shows by name come from an older version: names 0 to 13 fit the first steps only, and from 14 on it prints from an empty address.
- Nothing asks for the reader's SETRETRY (`0C149EE0` would, but has no caller) and STOP, and no tune uses loading little by little, though all of it works.

## Small routines

They pass something on or keep a number. Nothing here changes what the files above say.

| Where | Routines |
| --- | --- |
| Card reader's line | `0C149F00` is what the timer calls, `0C149FC0` works out the speed of the line, `0C149F80` waits two bits long after opening it (?), `0C14A240` clears an error of the port, `0C14A480` and `0C147F00` take the reader out of the timer's list. `0C14A6E0` prints both queues and all registers of the port, for the makers |
| Wheel motor | `0C15AD60` puts it into the timer's list, `0C15AD00` is what the timer calls. `0C159C40` sends the motor two on/off bytes with a 1 behind them (to `0C90168C`); `0C159C00` is the same with off and on, the `wake()` of controls/endurance.h. Neither asks for the position; what the two bytes switch cannot be seen in the program |
| Sound | `0C141F00` loads `PACK20`, the bank that is always there. `0C142D60` prepares a stream: file, volume, and its beginning, if that is in memory already. `0C142000` plays an effect from the second bank of the engine sound, if one is loaded: the hiss of the turbo when the driver lifts (`0C1424E0`, `blow_off` in [sound](../sound/engine_sound.h)). `0C1429E0`, `0C1432E0` and `0C14DDE0` describe the three kinds of sound after switching on, in a log that is empty in the finished program |
| Files | `0C04C1C0` makes the list of drives when it is asked for the first time, `0C04C4A0` takes that list apart and `0C04DCC0` clears the queue of waiting files when the program ends |
| Memory | `0C021A00` gives the main heap its piece of memory, `0C030520` clears away the program object at the end, which never comes |
| Link board | `0C161920` is the one manager of the link; `0C161960` tells it how long a message is (24 bytes more than its contents), `0C1619E0` starts everything again, `0C161C20` counts the cabinets, `0C161A60` (called through `0C05A3A0`) is the exchange once per update. `0C15F280`, `0C15F340`, `0C15F900`, `0C15F920` and `0C15FB20` give or set role, places and length of the messages, `0C15F980` and `0C15F9C0` empty them |
| While the link starts | `0C15FE80` notes a routine that is called in every update of the search: `0C057200`, which looks for the test button. Without it a cabinet that finds no partner could not even get into its test menu (?). `0C15FEC0` is empty |
| Link, on and off | `0C161D80` and `0C161E20` are the two states, `0C161D00` leads from on to off when the ring stands still. `0C161EC0` keeps the number of the last command from each cabinet. In every update NETWORK DISABLED or NETWORK ENABLED and a table of all cabinets are written (`0C161DC0`, `0C161E60`, `0C162EE0`), but only into a piece of memory at `0CAADC68` that nothing shows |
| Sessions | `0C1624E0` sets the second of the host's two clocks (`versus/session.h`), `0C163B80` passes on that this cabinet wants to join, `0C16D400` and `0C16D5C0` set and turn a flag of `versus/versus.h` |
| End of a session | `0C08C280`, `0C08C420`, `0C08C500` for two players: the host ends it when both have arrived. `0C187960`, `0C1879C0`, `0C187A20` (Bunta), `0C090EE0` (story) and `0C07D140` (time attack): the same at once, without waiting |
| Fatal errors | `0C1600C0` stops the program without a word. The link uses it for things that cannot happen, such as a fourth cabinet |
| Screens | `0C16C4A0` opens "a challenger has come": it loads one of six pictures `interrupt01` to `interrupt06`, the next one every time, and keeps the last picture of the game ([../versus/break_in.h](../versus/break_in.h)). `0C1536C0` loads the ending for the developers' Ending Test, `0C129000` moves one entry of a set of pictures |

**Doors.** These only call another routine, because the compiler needed one entry per class: `0C0E0C40` (starts a recording), `0C0E0D20`, `0C0E1320` (stop it); `0C11D340`, `0C11DDA0`, `0C11EEE0`, `0C11FB60`, `0C121F80` (a step of a selection, to `0C11B900`);
`0C1355C0`, `0C1355E0`, `0C135600`, `0C135880` (the menu before a race between two, to `0C137DA0`, `0C138040`, `0C1382A0`, `0C138C80`); `0C18A760`, `0C18A780`, `0C18A7A0` (to `0C06FA00`, `0C0709E0`, `0C070FA0`); `0C1A36C0`, `0C1A43A0` (to `0C19B060`);
`0C1141E0` (to `0C024100`), `0C14D8E0` (to `0C14B700`), `0C1951E0` (to `0C134760`), `0C195CA0` (to `0C194AE0`), `0C196BE0` (to `0C1B8FE0`), `0C19AC60` (to `0C1347A0`), `0C1A20A0` (to `0C03A2E0`).
