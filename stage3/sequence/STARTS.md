# How a screen starts and ends

[starts.cpp](starts.cpp) has this table as code, with a few more numbers. Where an opening has to think, it is a routine of its own:
[../story/opening.h](../story/opening.h) (the menus), [../time_attack/opening.h](../time_attack/opening.h), [../versus/opening.h](../versus/opening.h),
[race_part.h](race_part.h) (the four screens around a race). Names in capitals are the developers' own, from debug messages.

An empty field means that nothing changes: the clock, the tune and the sounds of the screen before simply go on.

| Opened by | Screen | Seconds | Tune | Cursor | Tells the other cabinet |
| --- | --- | --- | --- | --- | --- |
| **Before the race** | | | | | |
| `0C12C800` | maker |  |  | list of 7, depends |  |
| `0C12DC60` | car |  |  | list, depends |  |
| `0C124440` | transmission | 10 |  | list of 2, depends |  |
| `0C129CC0` | tuning course | 20 |  | list, depends |  |
| `0C1703C0` | D2S_SelColor | 40 |  | dial of 2, on the first |  |
| `0C126C20` | name | 60 |  |  |  |
| `0C100420` | buying a card | 20 |  |  |  |
| `0C1037E0` | replacing a used-up card | 20 |  |  |  |
| `0C105F20` | replacing an old version's card | 20 |  |  |  |
| `0C109A40` | what is on the card | 30 |  |  |  |
| `0C10E700` | the same after saving | 10 |  |  |  |
| `0C10EBC0` | the same after replacing | 10 |  |  |  |
| `0C1259C0` | game mode | 15 |  | dial of 3, on the first |  |
| **Story** | | | | | |
| `0C114B20` | course | 20 |  | list, on the first |  |
| `0C131AE0` | opponent | 15 |  | list, depends |  |
| `0C08FE00` | COURSE LOAD (VISIT) |  |  |  |  |
| `0C0EF620` | after a race: "Continue?" | 14 long ones |  | dial of 2, on the first |  |
| `0C0955E0` | game over |  |  |  |  |
| **Time attack** | | | | | |
| `0C07B7E0` | SELECT COURSE (TA) |  |  |  |  |
| `0C1375E0` | course, direction, weather | 20 | SELECT | list of 9, depends |  |
| `0C07C0A0` | COURSE LOAD (TA) |  |  |  |  |
| `0C18ACE0` | LECTURE | depends | RESULT |  |  |
| `0C059240` | NENTRYTA |  | RESULT |  |  |
| `0C07EE00` | RANKING (TA) |  | RESULT |  |  |
| `0C12F560` | PASSWORD (TA) | 30 |  |  |  |
| `0C07FDA0` | CONTINUE (TA) | 14 long ones |  | dial of 2, on the first |  |
| `0C081D60` | GAMEOVER (TA) |  |  |  |  |
| **Bunta Challenge** | | | | | |
| `0C183CE0` | HBuntaSelCrs | 20 | SELECT | list of 8, on the first |  |
| `0C1869C0` | COURSE LOAD (BUNTA) |  |  |  |  |
| `0C182C00` | what Bunta says before |  | BUNTA |  |  |
| `0C182760` | what Bunta says after his defeat |  | AFTER_L |  |  |
| `0C182A60` | what Bunta says after his win |  | AFTER_W |  |  |
| `0C189F80` | RESULT SP (BUNTA) |  | RESULT |  |  |
| `0C1884C0` | CONTINUE (BUNTA) | 14 long ones |  | dial of 2, on the first |  |
| `0C189A40` | GAMEOVER (BUNTA) |  |  |  |  |
| **Two cabinets** | | | | | |
| `0C16F2E0` | D2S: challenge him? | depends |  | dial of 2, on the first |  |
| `0C171E20` | D2S: accept challenges? | depends |  | dial of 2, on the first |  |
| `0C1763A0` | D2S_SelWait |  |  |  |  |
| `0C030920` | awaiting |  | TYPE |  |  |
| `0C0899A0` | SELECT COURSE (VERSUS) |  |  |  | `SLCT` |
| `0C089E40` | WAITING (VERSUS) |  |  |  | `WAIT` |
| `0C08A380` | ENEMY INFO (VERSUS) |  |  |  | `ENIN` |
| `0C139E80` | iSelVsWait | 15 |  |  |  |
| `0C08A8A0` | CONFIRM (VERSUS) |  |  |  | `CNFM` |
| `0C08B0E0` | COURSE LOAD (VERSUS) |  |  |  | `LD01` |
| `0C08C280` | SESSION CLOSE (VERSUS) |  |  |  | `SSNC` |
| `0C17A1A0` | LOSER WAIT |  |  |  |  |
| `0C178360` | CONTINUE (VERSUS) | 14 long ones |  | list of 2, on the first |  |
| `0C08C980` | game over (VERSUS) |  |  |  |  |

- **A second is not always a second.** In the menus the clock counts 80 updates as one second (`0C1926A0`), so 20 seconds last 27. "Continue?" after a race counts 60. Both start their
  clocks with the same routine, therefore "Continue?" begins at 14.
- **Every menu has a routine of its own for its duration** (`0C1926C0` to `0C192A20`), each with one number in it. Whoever wants to change a time changes one instruction.
- **A list** moves on while the wheel is turned. **A dial** gives every choice its own part of the wheel's travel; whoever wants the first choice holds the wheel straight.
- **"depends":** the maker and the car of the last game or of the card; the opponent whose turn it is; the car's own tuning courses and gearbox; the course raced last. The lesson lasts 15 seconds, or 20
  after a clean run. The two questions about a challenge last 15, or 3 with one setting of the test menu.
- **What the cabinets tell each other** is a word of four letters in every message ([../versus/link.h](../versus/link.h)): where the program is. The race itself has `LD02`, `LOAD`, `RSTB`, `RCTD`, `RMAI`,
  `RFIN`; the card menus `CARD`; the Sega logo `SLST`, `SLSY`, `SLED`; the first title `TL1S`, `TL1D`, `TL1G`; the film `DEMO`; the very first contact `FSTS`.

## Only the screens around a race have something to hand on

`race_part.h` keeps the result, `../story/rivals.cpp` and `session.cpp` decide what comes next. Every other screen has written its answer into the player's data long before it closes, and
closing only throws away what opening has made. That is why these are not written out:

| Closing | What else it does |
| --- | --- |
| Steps of a selection `0C120C40`, `0C121520`, `0C11CC00` | Nothing if they are closed already. The step with the card reader (`0C11CC00`) also lets the reader go |
| Buying a card `0C1030A0`, replacing it `0C1057E0`, maker `0C12D100`, car `0C12EE00`, saving `0C133180`, name for a record `0C059C00` | |
| The step after a card has been bought `0C123400` | Works once; a mark keeps it from doing it again |
| Time attack: ranking `0C07F520`, password `0C07FAC0` | |
| Two players: waiting `0C08A100`, opponent's data `0C08A620`, confirm `0C08ADE0`, "Continue?" `0C179CE0`, waiting for the loser `0C17A6A0`, game over `0C08CC20` | "Continue?" marks itself closed; opening looks at that mark |
| A story `0C08E900`, the pause before the first screen `0C030140`, `0C030220` | The pause sets `inviting` in the message to the other cabinet (byte 100) |
| A play's selection `0C133720`, its sub-sequences `0C1BC5E0`, a link between cabinets `0C055B40` | They end what is still running inside them |
| Awaiting `0C075CA0` | Sets the mark "finished" |

## Screens that only hold another one

They open one object, update it, and are over when it says so. The object is what is described elsewhere.

| Screen | Holds |
| --- | --- |
| Time attack: course `0C07BD60`, password `0C07FA40` | the course screen and the page with the password ([../time_attack/opening.h](../time_attack/opening.h)) |
| Story: selection `0C08EF60`, `0C08F100` | the menus of course and opponent |
| Returning the card: story `0C095180`, two players `0C08C680`, Bunta Challenge `0C189740` | `0C047E80`, [../cards/session.h](../cards/session.h) |
| Result against another player `0C1778A0`, `0C1778C0` | the result page `0C06FA00`, `0C0709E0` |
| A selection `0C133640`, `0C1336C0` | the list of steps. Before every update it notes where wheel and pedals were in the last one (`0C0D42C0`), so that a menu can tell a press from a held pedal |
| Records without a card: CHECK `0C07E2A0`, `0C07E500`, REGIST `0C07E780`, `0C07EB80` | nothing. They write a line for the developers and how much memory is free |

**News from the network** goes down the same way: whoever runs a list of screens hands it to the one that is on, unread. 34 routines do nothing else: `0C02E6A0`, `0C02E6E0`, `0C02E720`, `0C02E760`, `0C02E7A0`,
`0C02E7E0` (attract mode), `0C04FB00`, `0C04FB40`, `0C04FB80`, `0C04FBC0`, `0C04FC00`, `0C04FC40` (the game), `0C0514A0`, `0C0514E0`, `0C051520`, `0C051560`, `0C0515A0`, `0C0515E0` (a play), `0C055BA0`,
`0C055BE0`, `0C055C20`, `0C055C60`, `0C055CA0`, `0C055CE0` (two players), `0C076C20`, `0C076C60`, `0C076CA0`, `0C076CE0`, `0C076D20`, `0C076D60` (alone), `0C07B540`, `0C07B580` (time attack), `0C0895C0`, `0C089600`
(linked race). The code is `pass_on` in [race_part.h](race_part.h).

The page inside "waiting" and "enemy info" gets its darkness from `0C139E40`. `D2S_VersusEnemyInfo` (`0C17ABA0`, `0C17AC00`, `0C17AD00`), another page about the opponent, 15 seconds, is created by nobody. The selection of a play is
wrapped twice (`0C075920`, `0C075940`, `0C0759A0`, `0C075480`): the outer one leaves when the inner one asks for it.

The answer of the special result page is fetched with `0C082D00`, which also clears it. `0C07B160` is the place of one of its four records. `0C02E880` is the empty method that 13 screens share, and `0C02E560` and
`0C02E5A0` set and clear a mark in the message to the other cabinet while a still picture of the show is on; nothing we found reads it.
A guest tells the coordinator of the cabinets that he is gone (`0C163060`), and the coordinator finishes its state (`0C163AC0`); `0C161F20` and `0C161D60` empty and exchange what is updated with the link.

## Verification

| Test | Compares | Largest run |
| --- | --- | --- |
| `sequence_starts_test` | Opens every screen of the table with the original's routine; everything that would create pictures is replaced | 250,000 screens |
| `sequence_race_part_test` | The four screens around a race, and the 34 routines that pass news on to the element that is on | 1,000,000 races, 5,750,000 comparisons |
