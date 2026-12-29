# Screens around a race

What a player can choose before a race, how long there is to choose, and what follows a win or a defeat.

| File | What it explains |
| --- | --- |
| [selection.cpp](selection.cpp) | The menus before a race: game mode, maker, car, transmission, tuning course, course, opponent |
| [opening.cpp](opening.cpp) | What each of these menus starts with: clock, first selection, what is left out |
| [selection_name.cpp](selection_name.cpp) | Typing a name |
| [screens_result.cpp](screens_result.cpp) | Section times, banking and counting the points, and the shop's counter for dress-up parts |
| [selection_colour.cpp](selection_colour.cpp) | The menu for a car's colour, when an older card has none |
| [screens_upgrade.cpp](screens_upgrade.cpp) | The pages that show a new tuning step or engine level, and the goal after it |
| [screens.cpp](screens.cpp) | The win and lose screens: what the opponent says, "Continue?", and which race is next |
| [screens_lesson.cpp](screens_lesson.cpp) | Which advice a time attack ends with |
| [ending.cpp](ending.cpp) | The course of the ending |
| [first_draft.cpp](first_draft.cpp) | Screens of an earlier plan for the story, in plain text. Nothing creates them |

The order of the story's scenes is in [rivals.cpp](rivals.cpp) (`next_scene`). The Bunta Challenge has [its own folder](../bunta/README.md).

## The way to a race

```
card reader ──► maker ──► car ──► transmission ──┬─ no card ────────────────► game mode
   │                                             └─ new card ► tuning course ► name ► saved ► game mode
   └─ old card ► the card's details ─────────────────────────────────────────► game mode
game mode ──► story: course ► opponent ► race      time attack: course ► race      Bunta Challenge: course ► race
```

The map of all menus and jumps is in [sequence](../sequence/README.md). The middle of this picture (card screens) is described with the cards. A cabinet without a card reader opens on the makers. Every menu works the same way: it fades in, you choose, the choice is
shown for two seconds, it fades out and names the next menu.

| Menu | Clock shows | Notes |
| --- | ---: | --- |
| Maker and car | 30 for both | If less than 10 is left after the maker, the car menu gets 10, but the brake no longer leads back |
| Transmission | 10 | |
| Tuning course | 20 | Skipped for the hidden car, which has only one |
| Name | 60 | |
| Game mode | 15 | |
| Course | 20 | Also in the Bunta Challenge |
| Opponent | 15 | |

## Worth knowing

- **Menu seconds are long.** The menus count 80 updates as one second, but there are 60 in a real one. A clock that shows 30 lasts 41 seconds.
  The clocks after a race are honest.
- **When a clock runs out, whatever is selected is taken.** Only the Bunta Challenge is an exception: without a card and 4,000 points you get
  a time attack instead.
- **START can replace the accelerator, VIEW CHANGE the brake.** The accelerator counts once it is a third of the way down (80 of 255), and has to
  come back below a fifth before it counts again.
- **The hidden Impreza has a code.** On the maker menu: pull the shift lever six times, push it twice, then hold the brake more than half
  down and press VIEW CHANGE. A sound confirms it, and Subaru offers one more car. Any other button starts the code again.
- **An empty name becomes SEGA, and so does a rude one.** The game keeps a list of 293 names in five languages or so, checked against the whole name only.
  `NAZ` and `EMMA` are on it, a rude word with one more letter is not. The code for Japanese names is still there, but this version has no keys for it.
- **Dress-up parts are shown on the car while "buy" is selected.** If the clock runs out, nothing is bought.
- **Everything is decided when the result screen opens.** The points are on the card, and the shop's offer is drawn, before the first number moves. Counting only shows it (`bank_points()`).
- After a race between two cabinets the loser sees no total time, even if he reached the goal. Against the computer he does.
- A pedal that is still held down when a screen opens does not count as a press (`start_pedals()`).
- **START speeds up the result screen** in two steps: once to stop the counting, once more to end the wait. Alone it takes six seconds.
- **Every opponent can be raced from the start**, in any order. Only three are held back: Keisuke's second race opens when all 28 are beaten,
  Takumi's after that, Bunta after Takumi. The menu starts on the first opponent you have not beaten, but on Shomaru, Tsuchisaka and snowy
  Akina a table is too short, and it starts from the top after every win.
- **A new tuning course costs the fitted parts, not the engine.** Changing it resets the parts and the shop's offers. The engine level stays.
- **The transmission menu starts on automatic after a change of car**, and choosing a maker nearly always counts as one: the original compares your
  old maker with a position on the screen instead of with the maker there.
- **What an opponent says depends on your record with him**: never met, lost before, beaten before; first win, win after defeats, win again;
  first defeat, another one, defeat after a win. There is a separate talk for running out of time while in front.
- **The first race against Bunta is free.** Beat Takumi's second race and it starts at once, without a "Continue?".
- **The ending does not ask whether you beat Bunta**, only that you reached the goal. After it the session is over.
- **After "Continue?" the next choice has a default too.** If the clock runs out on "same opponent or another", you get the race on offer.
  While the game waits for coins, START runs the clock down, but only after three seconds.
- **Time attack advice is a list of checks**, and you hear the first that applies. If you ran out of time: a six-speed car never taken into
  sixth, slow hands on the wheel, more than 5% of the race on neither pedal, too many wall hits, too little braking, too much braking, or "try
  another course". If you finished with more than a few hard wall hits, it is about walls. If not, praise, or the section that cost the most.
  A seventh piece of advice, about changing down, is written but can never appear.
- **Six-speed advice is left out on Happogahara, Irohazaka and Shomaru.**

Not here: drawing, fades, music lists and the credit counter. The names of the menus are partly the developers' own (`iSelMaker`, `iSelOptCrs`).

## How the menus open

All clocks, tunes and cursors are in [../sequence/STARTS.md](../sequence/STARTS.md). In [opening.h](opening.h) is what has to be worked out:

- **Maker:** begins at the maker of the car on the card or of the last game; its 30 seconds are shared with the car menu. (`0C1339A0` turns the maker's number into itself: a table of 0 to 6.)
- **Transmission:** the cursor stands on the one used last.
- **Tuning course:** if the course is only being changed (`0C31CE44` = 1), the menu remembers the old one.
- **Name:** if only the name is changed (`0C31CE44` = 2), the old one is typed already and the cursor waits on "end".
- **Game mode** works out an entry price for the Bunta Challenge, 1,000 points, 2,000 from level 10, 4,000 from level 20, and a mark "has a time attack time". Nothing uses either.
- **Course:** nine entries, and ten in time attack mode. The tenth would be the attack on all courses, but the list has no picture and no course for it.
- **Saving** is the only screen that lets the clock run on; it fills it up if less than ten seconds are left.
- The pictures of a step's menus are loaded by `0C128BA0`, the three-dimensional parts of a menu are held by `0C1BAD40` and `0C1B8F60` (update), and `0C09BC00` puts a dial back to its beginning.

## The first draft

Eleven screens in the program belong to an earlier plan of the story. Each has a finished class, but only its own constructor knows it, and nobody calls that (`AVisitRivalAppear`, `AVisitRivalWon`, `AVisitRivalLost`, `AVisitConquestPass`,
`AVisitContinue`, `AVisitRivalChallenge1` to `3`, `AVisitActionSelect`, `AVisitEnding`, `AVisitBuyCard`). `next_scene` in [rivals.cpp](rivals.cpp) still has their order:

```
an opponent appears ─► race ─► result ─► "Conquest this pass." ─► "Rival Scene1" ─► "Continue?" ─ yes ─► "Buttle with this rival?" ─ yes ─► "Rival Scene3" ─► the next race
                                                                                    └ no ─► "Rival Scene2" ─► "Bought card..." ─► game over
```

- Most are one line of text and "(PUSH START TO NEXT)", and go on by themselves after five seconds. The opponent stands beside it as a figure from a model called `charascene`.
- The two questions are answered by turning the wheel: left is YES, right is NO, and straight ahead is on the border between them. They last ten and five seconds.
- "Rival Scene3" also writes "Rival Scene2" over its own line.
- The win and lose screens of that time (`0C091E20`, `0C092520`) already show the talks of today and end with START or with the talk; the lose screen still has "Rival Lose." in a corner.
- The ending was one line: "Presented by Katsuyasu Ando".

## Verification

| Test | Compares |
| --- | --- |
| `screens_selection_test` | Seven menus from opening to closing, wheel, pedals, code, times |
| `screens_opening_test` | Opening eight menus: 300,000 times, 2,400,000 comparisons |
| `story_first_draft_test` | The text screens, the figures and the two questions: 1,000,000 updates of each, 4,000,000 comparisons |
| `screens_after_race_test` | Win and lose screens from the first word to the next race |
| `screens_lesson_test` | The choice of advice |
| `screens_ending_test` | The ending, update by update |
| `screens_name_test` | Typing, erasing and finishing a name; the cursor's movement is left out |
| `screens_result_test` | The points screen with a made-up shop, and the counter for dress-up parts from its opening |
| `screens_upgrade_test` | The two upgrade pages with the game's own lists of parts, how they open and every update |
| `story_test`, `setup_test`, `garage_test` | Also the section times, the points and how they are banked when the result screen opens |

All of this one after the other, with what a real race on the disc's roads has left behind: `../tools/finish_drive.py` with the word `after` (`../tools/after_on_roads.cpp`).
