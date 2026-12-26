# From the first credit to GAME OVER

| File | Covers |
| --- | --- |
| [session.h](session.h), [session.cpp](session.cpp) | Which part of the game follows which, and how a challenger breaks in |
| [selection_flow.h](selection_flow.h), [selection_flow.cpp](selection_flow.cpp) | How the menus follow each other, and the map of all of them |
| [starts.h](starts.h), [starts.cpp](starts.cpp), [STARTS.md](STARTS.md) | What every screen starts with: clock, tune, cursor, and what it tells the other cabinet |
| [race_part.h](race_part.h), [race_part.cpp](race_part.cpp) | Loading, race, result: the screen that a race is, for all game modes |
| [turns.h](turns.h), [turns.cpp](turns.cpp) | The few lines underneath: how one part closes and the next one opens |
| [lists.h](lists.h), [lists.cpp](lists.cpp) | How those lists lie in memory, for reading a memory dump |

The order of the scenes inside a game is elsewhere: story and Bunta Challenge in [../story/rivals.cpp](../story/rivals.cpp), time attack in
[../time_attack](../time_attack/README.md), two players in [../versus](../versus/README.md).

## The layers

```
attract ─► play ─► pause of 5 updates ─► attract
           │
           ├─ Awaiting    ten seconds for a second player (only with a certain setting of linked cabinets)
           ├─ Single      Select1: card, maker, car, transmission  ─►  Select2: game mode  ─►  story, time attack or Bunta Challenge
           ├─ Interrupt   "a challenger has come"
           └─ Link        a race against each other
```

A part only says "I am finished". The part above looks at the switches in `versus/versus.h` and decides. So there is no plan of a play anywhere;
it follows from these few rules:

- **Single ends** when its game is over: GAME OVER, unless the player wants a race against the other cabinet. A challenger goes there directly. Whoever was
  challenged first sees "Interrupt", and the game notes what he was doing.
- **Link ends:** whoever no longer accepts challenges is out. Whoever still does goes back to the computer.
- **After an interruption the game goes on where it was.** The game keeps how far you had come: nothing, car, game mode, race chosen, race loaded. In the
  story that means you meet the same opponent again, with his introduction. A time attack and the Bunta Challenge start from their course menu.
- **You can be challenged** in the menus and up to the opponent's introduction, not while the race loads or runs (`kMayBeChallenged`).
- **There is no way from one game mode to another.** When story, time attack or Bunta Challenge ends, the play ends.

**One machine for all of it.** The whole program is a list of parts of which one is on, a part can be such a list again, and so on down to a single menu page ([turns.h](turns.h)). Once per update the part that is on
gets its turn: it is opened if it is not open yet, runs, and is closed if it has said "finished"; then the next one in the list is on, and after the last the first. Whoever wants another order changes the number before
that. A list on which nothing is on simply does nothing. There are two versions of this machine with the same rules, `LSeqList` (`0C023480`, `0C023500`) and the parts of a play (`0C075D60`, `0C0759C0`); the second knows
"the next one, whatever it is" for a negative number. Sega's words for the methods of a part are Init, Exec and Exit.

**News from the link.** Every part also has six methods for what happens between the cabinets: the link is ready; opening a session worked or not; shall this cabinet join a session the other one has opened; joining
worked or not; the session is over; a command has come. The program passes them on (`0C0305E0`, `0C030620`, `0C030660`, `0C0306A0`, `0C0306E0`, `0C030720`) to the part that is on, and that one to its own part (`0C057100`,
`0C057140`, `0C057160`, `0C057180`, `0C0571A0`, `0C0571C0`). Most parts do nothing with them (`0C075DE0`, `0C051420`, `0C051460`, `0C051480`) and answer the question with no (`0C075E20`). The part `Awaiting`, ten seconds for a second
player, listens to one of them: with two cabinets in the session the race for two follows, otherwise a game for one, with a session of its own (`0C031200`, `0C1640A0`).

## The menus

A selection consists of steps, a step of menus. `kMenus` in [selection_flow.cpp](selection_flow.cpp) is the whole map with every jump.

| Selection | Steps | Used |
| --- | --- | --- |
| First | lobby 0 to 2 (linked cabinets), card reader 3 (if there is one), maker 4, car 5, transmission 6, colour 7, card check 8 | Select1 |
| Mode | 9 | Select2 |
| Rival | 10: course, opponent | the story, every time you change the opponent |
| TwoPlayers | 3 to 8, then 10 with nothing in it | the host of a race against each other: a challenger is asked before he has a car |

- A step loads all pictures of its menus at once. That is why the steps are what they are.
- **With a second player waiting** there is no tuning course, no name and no buying a card: only maker, car, transmission.
- **Step 12 is left over** (`iSelMainAfter`, `0C11A780`). It would sell a card after the race to somebody who has played without one, with name entry and saving. It is made by the
  routine at `0C11A620` (not among the pages: no call and no pointer in the program leads to it), so nothing creates this selection, and the story's scene for it (`BuyCard`) is never reached either.

## Oddities of the original

- **A jump inside a step goes the long way round.** To see whether a menu wants another menu of its own step, the original compares the step with the number of the
  *running menu* instead of the number of its own step. They differ nearly always, so the step is closed, its pictures are loaded again, and it opens
  with the wanted menu. Where they happen to agree (from the second lobby screen to the challenge), it lands in the wrong menu, the first lobby screen,
  which then asks for the right one.
- In the version for two players the maker menu's jump points to a menu that does not exist. The maker menu never jumps.
- The choice kept during an interruption does not include the opponent. (?) Nothing seems to change him meanwhile.
- A cabinet can tell the other one "he is still buying a card" (`CARD`), but the menus for two players have no such screen.
- `Unnamed0`, the first part of a play, leads to Awaiting but nothing starts it.

## Left out

`race_begin` (`0C061B00`) only builds the race. Worth knowing: it lets the cars settle on the road for 60 updates before the first picture. How screens are closed is in
[STARTS.md](STARTS.md).

## Verification

| Test | Compares |
| --- | --- |
| `sequence_starts_test`, `sequence_race_part_test` | See [STARTS.md](STARTS.md) |
| `sequence_session_test` | Every "what comes next" with random switches, results and progress |
| `sequence_turns_test` | Lists of made-up parts that finish, change the part and change it again while they close; 5,000,000 updates |
| `sequence_menus_test` | Made-up selections with random requests, and the map: it runs the 20 original routines that open a step and the 4 that open a selection, with everything they call replaced, and checks menus, order and jumps |
