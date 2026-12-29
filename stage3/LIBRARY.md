# The library: what is above `0C1C0000`

A bit more than a third of the program is not Initial D but what Sega, NEC and others delivered with the board. It says nothing about the game's rules, but it is what the game stands on. Many parts carry their own name and version in the image; the linker put code and texts in the same order, and that gives the borders. Names without a version text beside them are ours.

| From | Part | Named in the image as | Routines | Equal in the test | Instructions | Ran in the test | Called by the game itself | Can be reached |
| --- | --- | --- | ---: | ---: | ---: | ---: | ---: | ---: |
| `0C1C0000` | game tail and services | - | 182 | 182 | 28,031 | 27,658 | 122 | 182 |
| `0C1D1CE0` | disc and files | isofs.c, naomi_file.c | 50 | 50 | 2,329 | 2,252 | 5 | 38 |
| `0C1D37E0` | NAOMI2 LIBRARY | NAOMI2 LIBRARY Ver 0.02 SOFT1 R&D Build:Oct 30 2000 | 150 | 149 | 15,183 | 11,438 | 34 | 72 |
| `0C1DCC20` | NLOBJPUT | NLOBJPUT Ver 0.99 SOFT R&D1 Build:Nov 21 2001 | 189 | 189 | 21,573 | 18,848 | 3 | 5 |
| `0C1E7560` | libspr | libspr Ver 0.2, DNLSPRITE Ver 0.2 | 27 | 27 | 1,850 | 1,671 | 7 | 17 |
| `0C1E8810` | network board | - | 39 | 39 | 1,215 | 1,142 | 9 | 29 |
| `0C1E96C0` | libsnd | libsnd Ver.1.05 Build:Nov 21 2001 | 115 | 115 | 8,300 | 6,386 | 23 | 57 |
| `0C1EF680` | libintr | libintr Ver 1.051 | 24 | 24 | 447 | 447 | 3 | 18 |
| `0C1EFC40` | syMalloc (front), syTmr | syMallocOnShinobi Ver 1.00, syTmr Ver 1.04 | 20 | 20 | 452 | 452 | 8 | 13 |
| `0C1F0180` | syCache | syCache Ver 2.01 | 36 | 36 | 1,179 | 1,179 | 0 | 2 |
| `0C1F0F80` | syChain | syChain Ver 1.50 | 8 | 8 | 653 | 495 | 0 | 6 |
| `0C1F1B20` | syMalloc | syMalloc Ver 2.01 | 13 | 13 | 663 | 624 | 1 | 4 |
| `0C1F21E0` | syHw, syG2, syExtChk | syHw Ver 1.08, syExtChk Ver 2.04 | 36 | 36 | 2,239 | 1,727 | 5 | 14 |
| `0C1F3B00` | syInt, sySq, syMmu | syInt Ver 2.02, sySq Ver 1.50, syMmu Ver 1.50 | 18 | 18 | 726 | 726 | 0 | 10 |
| `0C1F43C0` | lines and sprites | - | 48 | 48 | 2,796 | 2,771 | 10 | 30 |
| `0C1F6000` | matrices | - | 77 | 77 | 1,527 | 1,518 | 37 | 49 |
| `0C1F6F80` | NAOMI LIBRARY | NAOMI LIBRARY Ver 0.8 AM R&D Build:Nov 21 2001 | 445 | 445 | 17,725 | 16,405 | 105 | 240 |
| `0C2034E0` | nlajamma | nlajamma Ver 1.01 | 120 | 120 | 9,956 | 8,948 | 5 | 94 |
| `0C209E00` | KamuiTL | KamuiTL Ver 1.10[R2] Build:Nov 13 2000 | 340 | 340 | 27,008 | 24,524 | 3 | 218 |
| `0C21E3C0` | zlib | inflate 1.1.3 Copyright 1995-1998 Mark Adler | 26 | 26 | 3,649 | 3,142 | 3 | 18 |
| `0C220BE0` | arithmetic (newlib libm) | - | 19 | 19 | 1,768 | 1,187 | 2 | 13 |
| `0C221E20` | gcc helpers | - | 127 | 127 | 6,881 | 6,366 | 7 | 39 |
| `0C226760` | C library (newlib) | - | 19 | 19 | 2,450 | 970 | 12 | 18 |
| `0C2281E0` | copies of class methods | - | 747 | 747 | 22,777 | 22,705 | 41 | 726 |
| | **all** | | 2875 | 2874 | 181,377 | 163,581 | 445 | 1912 |

"Can be reached" follows every call, and every address or table of addresses a routine mentions, from the game's own routines. It is generous: a routine counted here need not ever run. One that is not counted has nothing that leads to it.

## What each part does

- **game tail and services** (from `0C1C0000`): The last routines of the game itself, and its own layer on top of the libraries: starting the board, letters, fades, the 3D view, lists of particles, geometry built by hand, packed models. Not Sega's library in the strict sense.
- **disc and files** (from `0C1D1CE0`): A file system for the disc (ISO 9660, with the long names of Joliet), a store of read blocks, the log `naomi.log`, and a memory manager.
- **NAOMI2 LIBRARY** (from `0C1D37E0`): Drawing with the Naomi 2's own geometry chips: the CPU only hands over packets that say which model, which matrix, which light. **This is how the game draws everything.** The shadows of the cars are cut here too.
- **NLOBJPUT** (from `0C1DCC20`): Drawing the way the first Naomi did it: the CPU turns, lights and clips every corner itself. Written by hand in assembly. **Linked whole, never used:** from outside only five small routines are referred to, and none of them draws.
- **libspr** (from `0C1E7560`): Flat pictures (sprites) on the Naomi 2.
- **network board** (from `0C1E8810`): The link between cabinets: finding the board, the ring of messages.
- **libsnd** (from `0C1E96C0`): Sound: banks, channels, streams; talks to the sound processor through its memory.
- **libintr** (from `0C1EF680`): Who is called when the picture is finished, a transfer is done, and so on.
- **syMalloc (front), syTmr** (from `0C1EFC40`): Asking for memory; the free running clock of the processor and a timer that calls back.
- **syCache** (from `0C1F0180`): Writing the processor's cache back to memory, or forgetting it, so that other chips see the same.
- **syChain** (from `0C1F0F80`): The lists of routines behind every interrupt.
- **syMalloc** (from `0C1F1B20`): Memory in one list of free pieces, 32 bytes at a time.
- **syHw, syG2, syExtChk** (from `0C1F21E0`): Starting the board, transfers over the expansion bus, and a checker that prints all registers when a wrong address is used.
- **syInt, sySq, syMmu** (from `0C1F3B00`): Interrupt levels, the store queues, pages of memory.
- **lines and sprites** (from `0C1F43C0`): Lines with a width, cut at the edges of the screen, and flat pictures of the first Naomi's library.
- **matrices** (from `0C1F6000`): The matrix kept in the processor's second set of registers: turning, moving, scaling, multiplying; and arithmetic with directions. The game calls these most of all.
- **NAOMI LIBRARY** (from `0C1F6F80`): The general library: textures, palettes, debug letters, angles, projection, lights, fog, coins, the battery memory, the clock.
- **nlajamma** (from `0C2034E0`): The wheel, pedals, buttons and coin slots: talking to the I/O board (JVS).
- **KamuiTL** (from `0C209E00`): NEC's driver for the graphics chip: textures in video memory, lists of what is to be drawn, screen modes, waiting for the picture.
- **zlib** (from `0C21E3C0`): Unpacking compressed files. The public library zlib 1.1.3; its source is free, so read that rather than this.
- **arithmetic (newlib libm)** (from `0C220BE0`): sqrt, pow, atan2, sine and cosine of the C library, checked for wrong input.
- **gcc helpers** (from `0C221E20`): What the compiler itself needs: division, 64 bit numbers, fractions of 64 bits, `new` and `delete`, throwing errors.
- **C library (newlib)** (from `0C226760`): memcpy, strcmp, sprintf, qsort, malloc and the like. Public source, too.
- **copies of class methods** (from `0C2281E0`): Not a library: small methods of the game's own classes (copying, deleting), of which the compiler put one copy at the end.

## What reading it brought

- **The game never draws with the CPU.** `NLOBJPUT` holds several complete ways to turn, light and cut models corner by corner, 134 routines of it written by hand in assembly. They are linked in, but nothing leads to them: of the 189 routines there, only five are referred to from outside (`0C1DCC20`, `0C1DCC80`, `0C1DCE60`, `0C1DCEA0`, `0C1DD400`), and none of the five draws. Everything on the screen goes through the packets of the `NAOMI2 LIBRARY`.
- **How the unused part draws**, since it is a good picture of the first Naomi: every part of an object has a ball around it. A ball outside the picture is skipped. One wholly in front of the eye goes to a quick routine; one that may reach behind the eye goes to a slow one that looks at each triangle, notes in three bits which corners are behind (`corners_behind`) and cuts it into a triangle or a square. The finished corners are written straight into the store queue, 32 bytes at a time.
- **Lamps are chosen for every part, not for every corner** (`0C1E0380`): one bit for each lamp whose light can reach the ball. After that a corner only looks at those.
- **There is bump mapping in it** (`0C1E63C0`): the angle of the light against the surface as two bytes for the graphics chip. The game does not use it.
- **The shadows of the cars** are not done by the ready-made routine for shadow volumes (`0C1E17C0`) but by 0C1D9940, 0C1D9D20 and 0C1DA140, called from `draw_shadow_shape`.
- **A flaw of the library:** `0C1E7A00` looks into a register nobody has set if it is called with a third value of 1. The game's own two calls (through `0C1E7B80`) hand it 0, so it never shows.
- **Waiting for ever is meant.** Several routines go round without end when they are handed something broken: a strip of an unknown kind, a picture format there is none of (`0C1F8DC0`), a model that is damaged (`trap_56`, `trap_57`, `trap_58`). On a cabinet the watchdog then starts the board again (?).
- **Fractions of 64 bits are worked out by hand** (`0C222A00`, `0C222D00` and their neighbours): the game is built for fractions of 32 bits, and only `printf` and a few sums use the long ones.

## Not readable, and why

Everything else above `0C1C0000` that is a routine is in the pages. Left out are:

- `0C2223B8` and `0C2223E0`: division of whole numbers, with and without a sign. They keep one register across and hand the answer over in another place than usual. In the pages they are simply written `/`; the test runs the original of them in every routine that divides.
- `0C222080`: throws an error. It looks up who may catch it and jumps straight there, leaving all routines between. There is no way to write that as an ordinary routine. A call of it never comes back, and the pages say so by ending there.
- `0C1EF8A0` and its neighbours are read, but the two pieces `0C1F17F8` and `0C1F1AE0` are not routines: they save and restore all registers around an interrupt.
- `0C1DDC4A`, `0C1DE6DA` and `0C1F6798` are second halves of the routine before them, where another routine goes on.
