# Time attack

`course_choice.{h,cpp}` holds the questions on the course screen, which races between two cabinets use as well. `time_attack.{h,cpp}` is everything a time attack decides outside the race itself. The race is the ordinary one in `rules/`, without a rival.
The rankings kept by the cabinet are in `records/`.

## From start to finish

Course select → loading → race → result → driving lesson → check → (register → ranking → password) → continue → card → game over.
`next_attack_screen()` has the exceptions:

- **Only new records are registered.** A run that ran out of time, or beat nothing, goes straight to the continue screen.
- **All-course attack:** Akagi, Akina, Happogahara and Irohazaka, one after the other, without a lesson between them. Running out of time on
  any of them ends it. There is no continue afterwards. **This mode looks unused:** the course menu has nine entries and none of them is
  number 9, which starts it, and no other place that sets it has turned up so far. Its rankings, result screen, time limits and race rules are there, **but it could not work any more**, see below.
  The second game had it: among the pictures of its menu, still on the disc but never loaded, is 四峠走破, "four passes run", with a price in points and the note that challengers are turned away meanwhile ([files](../files/README.md)).
- **A challenger on the linked cabinet ends a time attack**, on every screen that allows it (`challenge_accepted()` in `versus/`; the original asks
  before anything else).

## Why the attack on four passes could not be switched on

The parts are all there, but two joints are missing. Setting the course to 9 would not start it:

1. **The next pass is never named.** After each pass the game counts on and looks up the direction (`0C246CC4`: Akagi 0, Akina 0, Happogahara 1, Irohazaka 0), but it does not write the number of the course anywhere (`0C07B1E0`). The loading
   screen then works out which course to load from the 9 itself (`0C07C198`: 9 × 2 + night), every time. There is no course 9: the table of starting places ends with 8, and what stands behind it is something else.
2. **The race would get the wrong rules.** The race has a mode of its own for this attack (`kAllCourseAttack`): time that is left goes with you, one total, no fade in between, records only after Irohazaka. The time attack always asks for the
   ordinary mode (`0C07C8A0`). The only routine that asks for the other one, `HRaceBunta::Create`, is never called, and the loading screen in front of it does the same sum with 9.

The rules themselves are sound. With the course number put where the race looks for it (`0C31C9B8`) all four passes can be driven one after the other, in Sega's code and in this one: `tools/finish_drive.py ... attack`. You start with 60 seconds at
Akagi, 67 in the rain, at every difficulty; check points add 32 to 51 seconds each. The time you have left is added to the 60 of the next pass.

## Course, direction, weather, time of day

Three courses skip questions. Happogahara is always raced at night. Snowy Akina only asks for the direction and is always at night and wet. The
game remembers the last choice of a time attack until it is switched off (?), but a different course starts from uphill (?), dry, daytime.

## What counts as a record

Three checks, and any one of them is enough (`check_records()`):

1. a place in the cabinet's top ten for this course, direction and weather,
2. the best time on the cabinet with this car,
3. the player's own best, or his first.

Equal times lose: the older one stays in front. Night does not matter, it is only noted next to the time.

**Without a card nothing is checked.** The game has a name entry screen for players without a card, but it can never appear, because only a
record leads there.

A driver appears in the top ten once. If his better time is already in it, the new one is not entered and the screen says so. The cabinet
also keeps the section times of the course record and what the record holder's car looked like (`car_look()`).

## Points

1,000 for driving, 2,000 more for reaching the goal, 1,000 for a course record, 500 for the best time with this car, 500 for a personal best.
The program has separate prizes for every course and direction, but they are all the same.

## The card forgets section times

The card keeps the best time of all 36 combinations of course, direction and weather, but the section times of only eight of them: the eight
where the player last set a record or drove again. If a new record would push out the eighth, the result screen says which one is about to be
forgotten. Holding the brake and pressing VIEW refuses, and then the *new* section times are lost when the card is written.

## Rankings on the screen

`ranking_screens.{h,cpp}`. While nobody plays, the game shows the four tables of one course (dry, wet, both directions), 15 seconds each, and
then goes on with the title sequence. VIEW skips to the next table, and keeps the rankings on the screen for up to three minutes. Other buttons
turn to the best time of every car. After a time attack the player's own row blinks.

## How the screens open

[opening.h](opening.h), [opening.cpp](opening.cpp); clocks and tunes are in [../sequence/STARTS.md](../sequence/STARTS.md).

- **The course screen begins at the course raced last**, with its direction, weather and time of day, whoever played (`0C31CE50`). Two players always begin at Myogi, by day and dry.
- **The lesson** is left out after giving up, and stays 20 instead of 15 seconds after a clean run.
- **The own ranking** opens only for a run that is among the first ten and reached the goal.
- **The password** is shown only below a limit for each course (`0C261648`). Its page fades in, waits 30 seconds or for START or VIEW CHANGE, fades out and waits for five more black pictures.
- The page after all four courses exists twice, here and for the Bunta Challenge, down to the last instruction. No menu leads to either.

| What | Test | Largest run |
| --- | --- | --- |
| Opening five screens, the special result page | `time_attack_opening_test` | 400,000 times, 2,400,000 comparisons |
| The page with the password | `screen_updates_test` | 400,000 updates |

## Not here

Loading, sounds, positions of pictures, and the lesson after the race (`original_lecture_*` in an early, literal translation (not included)). The race display with the
gap to the record is in `rules/display.cpp`.
