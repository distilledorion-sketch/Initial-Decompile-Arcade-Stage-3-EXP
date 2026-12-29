# Rules

What decides a race, from the first camera shot to the fade-out.

| File | What it explains |
| --- | --- |
| [race_flow.cpp](race_flow.cpp) | The order of one update, and the five phases: standby, countdown, race, finish, fade-out |
| [setup.cpp](setup.cpp) | The start: time limit by difficulty, extensions, counters |
| [rules.cpp](rules.cpp) | Position, time limit, checkpoints, goal, wrong way. Start with `update_rules()` at the bottom |
| [finish.cpp](finish.cpp) | The countdown, and what a result does to the card: wins, losses, Bunta levels, progress |
| [display.cpp](display.cpp) | The numbers on the race screen, and two things the game watches for on the side |
| [events.cpp](events.cpp) | Two events beside the race: the time extension sign, the blinking difference to the record. Compared in `screen_updates_test` |
| [lights.cpp](lights.cpp) | Headlights: who can switch them off, and how a dark car looks |
| [experience.cpp](experience.cpp) | Two-cabinet levels |
| [course_path.cpp](course_path.cpp) | Where on the course a car is |

## Worth knowing

- **Headlights.** At night, holding START for one second switches them off, or on again.
- **Blind attack.** Fall more than 5 m behind with the lights off, get past, pull 5 m clear, and win. The game keeps a flag for
  this, and rival dialogue has lines that depend on it. The hidden test menu calls it `BLIND`.
- **Takumi does it to you.** In your second race against him (rival 29), once he has stayed close for four seconds he drives a
  stretch in the middle of Tsuchisaka without lights ([lights.cpp](lights.cpp)). A car without lights is drawn only as bright as
  your own headlights make it: black when it is behind you, fully lit from 5 m in front.
- **Vanishing.** In a night race between two cabinets, a driver behind you with the lights off disappears from your progress bar.
- **Being in front when time runs out is not a win** in the story. It is recorded as a loss against that rival. Between two
  players, whoever is in front does win.
- **A loss makes the rival slower next time.** Wins and losses are kept per rival, up to 15 each.
- **GO comes one second before the countdown ends.** The accelerator works from a third of a second into standby.
- **Rivals react to how you drove:** how many times you jumped, whether you only brushed the walls, whether you were more
  than 25 m behind, and whether you hit oil with all four wheels and then a wall within two seconds.
- **Progress, 0 to 30,** adds three things worth up to ten each: courses cleared, your lowest Bunta level, and your best versus
  level divided by three. The first course is not counted.
- **The time limit reaching zero does not end the race.** It cuts the controls. If the car rolls over the next extension line or
  the goal first, the controls come back. Time is up when the car stops.
- **There is a five-second grace check that can never apply,** because the clock stops at zero.
- **In an all-course attack the time you have left goes with you** to the next course. Nothing in the game starts this attack ([time_attack](../time_attack/README.md)).
- **You start with seven extra seconds** against a rival you have beaten before. In the other modes rain gives the same seven.
- **Times** are exact to 1/6000 second. The game works out where between two updates the car crossed the line.
- **On Happogahara the side of the course is not checked everywhere.** To know where a car is, the game asks for every piece of the course's strip whether the car is inside it. Happogahara's strip has 50 edge
  points that are there twice, 25 on each side, 36 of them in the first 90 pieces. An edge between two equal points has no direction, the distance to it is not a number, and the game's question "is the car outside?" is answered
  with no. In a race it does no harm. No other course has such points.
- **Whole races were run on the real roads** in Sega's code and in this one, from the grid to the record on the card: `tools/finish_drive.py`, with a disc of one's own. With the word `phases` at the end the races also have
  Sega's own order of an update, standby, countdown, finish and fade-out; with the word `linked` two whole cabinets race each other; with the word `attack` the unused attack on four passes is driven;
  with the word `after` the result page, the shop and the screens behind it follow every race.
- **In a time attack the game asks at the goal where the rival is, and there is none.** For two seconds it reads his position from address `9A8`, where the console has its start-up chip. The answer is nonsense and
  the game goes on. A port that copies this crashes at the goal of every time attack.
  On a dry night the race itself also writes to the missing car, at address `E0`, in every update. On the console nothing happens, because that chip cannot be written; a port has to leave this out too.
- **Wrong way** needs both the car's movement and its nose to point backwards for more than a second.
- **Two-cabinet levels:** 100 points a level. Up to level 10 even a loss earns 2 points.

Drawing and sound are left out; the code marks where they are called. What two linked cabinets do differently in all five phases is in [versus/linked_race.cpp](../versus/linked_race.cpp).
