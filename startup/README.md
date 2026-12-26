# Startup, and the developer menu

`main_loop` (original `0C056D80`) is the outermost part of the game. Compared in `verify/startup_test.cpp`.

After switching on:

1. The card reader starts. A card left inside is announced with PLEASE GET CARD. If the reader fails, an operator's setting decides whether the
   cabinet stops there with CARD R/W ERROR or runs without cards.
2. The wheel motor tests itself for ten seconds: KICKBACK INITIALIZE.
3. From then on it runs whatever is on screen, 60 times a second.

With two cabinets linked, each watches the other's update counter. If it stands still for 30 seconds, the game starts over.

## Around the main loop

[program.h](program.h), [program.cpp](program.cpp): from switching on to the first picture.

1. The program (`0C0206E0`) takes 13 MB for models, reads the settings of the test menu and the best times, and notes which seat this cabinet is (`0C030560`).
2. It signs up at the link board with an empty packet of 720 bytes (`0C05A340`) and runs the loop (`0C021440`): buttons, everything on the screen, the exchange with the other
   cabinet, the picture. After every picture it waits for the board, and tells it the number of the update.
3. "Starting over" ends this loop. The program then begins again at step 2, so changed settings are only read after switching off or after the test menu.
4. The test button leaves the program: drawing stops, it counts to 16.5 million, waits for the board (`0C0218E0`), and gives the machine back to the system, whose test menu it is.

**The settings** are 36 bytes in the EEPROM, kept twice and marked "BHRA", revision 0. If both copies are bad, or belong to another game or revision, the factory settings are
written: normal difficulty, a card reader, no limit for wins in a row, never closing.

**The attract mode** begins (`0C04F7A0`, "seq jump A_GSEQ_ADVERTISE") by returning a card that is still in the reader. The whole program stands still under PLEASE GET CARD! or
CAN'T EJECT! until the reader is empty.

- Each table of methods of the attract mode has its own copy of "leave the sequence" (`0C04FAE0`).
- Constructors of the program: `0C020500`, `0C0212C0`. The hooks `0C020088`, `0C0200E0`, `0C020100`, `0C020140` around them belong to the runtime library and do nothing, except that the
  first stops the machine when the program ends, which it never does.

| What | Test | Largest run |
| --- | --- | --- |
| Loop, settings, beginning of the attract mode, pause before the test menu | `startup_program_test` | 200,000 runs with 699,816 pictures, 600,000 comparisons |

## The developer menu is still in the retail game

The program builds two things at startup: a menu of test screens, headed USER SEQUENCE, and the real game. It then selects the second one. Nothing
we have found ever selects the first, but all of its code is there:

| Entry | Entry | Entry |
| --- | --- | --- |
| Game (leaves the menu for the real game) | Car Viewer | Sound Test |
| Result Test | Sprite Viewer | Engine Test |
| Yama EngineTest | Camera Setting | Test Run |
| Card Test | Internet ranking | Versus Wait |
| Ending Test | Rival Won | Rival Scene Test |
| Rom Data Check | Equip Car | V3 Mode Select |
| Bunta Challenge Test | | |

- **Where the choice is made:** `0C056B80`, `mov #1,r5`, just before the call that selects a screen (`0C023500`). Number 0 is the menu, 1 is the game.
  This is read from the code. Nobody has tried it here, because this project does not run the game, and some screens may need files the
  disc no longer has.
- **Moving around** (`0C078F40`): down and up move, with repeat after a third of a second. START opens an entry and SHOT2 goes back. Inside a screen, START of
  the **second** joystick returns to the menu (`0C087880`). A cabinet has no such button, see [devtools](../devtools/README.md), which describes all the screens.
- **Rival Scene Test** has a page of its own (`0C154FC0`) to choose the rival, the scene (first meeting, lost, won, time up), your car, tuning course, colour and tuning,
  and everything the dialogue can react to: gap at the finish, number of hits, oil spin, blind attack, jump. Button 3 opens the details.
- **Internet ranking** is the screen that shows the record passwords ([records](../records/)). That is what they were for.

The original's own names for a card's contents survive in another leftover, a routine that prints a whole card (`0C1AC680`): `fsp bon mir sid bmp rsp muf whl pow stk` for the parts,
`steering`, `timedisp`, `tunedoff`, `navi`, `bgm`, `dr_level`, `vs_exp`, and so on.
