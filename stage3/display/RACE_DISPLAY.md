# What the race display tells you

`race_display` decides which numbers and signs are on the screen; [../rules/display.cpp](../rules/display.cpp) works out their values. Original: `0C0C96A0` for every
race, `0C0CAE20` against somebody, `0C0CEB20` in time attack, `0C0C8A80` for the start signal, `0C16C080` and `0C16BFA0` for what appears over it. Compared in
`verify/display_race_test.cpp`: every picture, number and sign in the same order. Which picture has which number is written there, not here. `race_display_setup.cpp`
(`0C064820`, `verify/display_setup_test.cpp`) chooses the dial, the times to beat and the picture beside the race: the course map, the cup of water, or nothing.

## Always

| On the screen | Rule |
| --- | --- |
| Time left | Whole seconds, at most 99. From 5 down the digits and the panel change. The part of a second is not shown, so you still have up to a second at 0 |
| Total time | Counts up, `9'59"999` |
| Section times | See below |
| Tachometer | One of four dials: up to 8,000, 9,000, 10,000 or 12,000 revolutions, chosen by car (table `0C2F4E48`). The AE86 Trueno gets the 12,000 dial from engine level 5 on, if it follows one of its first three tuning lists |
| Gear | Neutral is shown as first gear |
| Speed | km/h, without the part after the point |
| Signs | One result at a time: goal, else lost, won or time up. The sign for the wrong way blinks (`rules/rules.cpp`); on the screen it says REVERSE |

The card remembers which of **two displays** you like (`timedisp`). The large one has panels with all sections one below the other, and the running one counts up. The small one
puts only the last finished section in a corner. It also **says nothing about your opponent**: no names, no ADVANTAGE, no gap.

## Against somebody

The gap is in metres with one decimal, and has its own sign and digits when you are behind. It then also blinks: 50 updates on, 11 off. Less than 10 cm counts as level, 9,999.9 m
is the most. Names and gap appear 40 updates after the start signal begins, with the panels already in place.

The gap turns into dashes while the rival is hidden from your progress bar. That happens between two cabinets at night, when the driver behind you has switched off the headlights: the
game then takes away the number that would give the attack away.

## Time attack

- Left: the course record, the best time with your car, and your own best on this card, or dashes. Without a card your car's record is dashes too on the large display; the small one shows it anyway.
- After each section: the difference to the course record and to your own best at the same place. There are three verdicts, faster, slower and the same. Faster has its own sign and its own
  digits. The two rows stay until the next section is finished.
- On the small display the differences wait for a checkpoint sign. **Nothing we have read ever asks for that sign**, so they seem never to appear there.
- A new record shows only the greatest of: course record, record for your car, personal best.

Slips of the original, kept:

- A card that has been replaced by a new one hides your own times. On the large display it takes the cabinet's records with it, although their labels stay. On the small display the label of
  the missing time stays.
- Differences should stop at `9'59"000`. For your own best the large display looks at the wrong number, the difference to the course record. Nobody is that slow.

## Around the race

- **3, 2, 1, GO.** 60 updates each. A number starts at its normal size and slowly grows, GO starts at twice the size and fades in its last half second. The panels slide
  in from both sides during the first number.
- **The banner of the linked cabinets** slides in within 15 updates when you allow challenges, and out again when you do not. In a race between two cabinets it is missing.
- **Over WON, LOST and TIME UP** the game announces what the race changed: a level up or down between cabinets, a harder Bunta, or the streak that the cabinet's owner has set as the limit, with
  2,000 for each win beside it (points of what, we do not know). A step forward in the story waits three seconds if one of these is there, and then replaces it.

Left out: where things are, how digits are drawn (`0C0DC1E0`, `0C0DCB80`), and building and removing all of it (`0C0C7400`, `0C0C9F20`, `0C0CB4C0`, `0C16B640`).

# The course map

`course_map` (original `0C0C3240`, `0C0C2EC0`, `0C0C24C0`), compared in `verify/display_map_test.cpp` on random roads. It is there when the display option `navi` is 0.

The map is one picture of the whole course and a list of points along its road. The game shows a square cut out of that picture:

1. How far you are, 0 to 1, comes from the race (`rules/display.cpp`). The same fraction of the drawn road is where you are on the map. Distances on the picture need not match the real road,
   so the map is right at the start and the goal and may be a little ahead or behind in between.
2. That point is always the middle of the square. The square turns so that **the way you drive points up**. It turns with the straight pieces of the drawn road, not with your car: sliding or
   driving the wrong way does not turn it.
3. The square is bigger on the two circuits (44 percent of the picture) and smaller on long roads (down to 11 percent).
4. The rival is a dot. It is only drawn while it is within nine tenths of the way to the edge, and not at all while the rival is hidden (headlights off behind you at night, between two
   cabinets). In time attack there is no dot.
5. Driving the course the other way uses the same picture and the same road from the other end.

A slip: driving a course backwards, exactly 0 of the way is put at the goal instead of the start. It lasts until the car has moved.

`start_path_progress` (`0C03AA80`) is not part of this map: it is called by the scenery of some courses, to know in which stretch of the road you are.

# The maps of the lesson after a time attack

`advice_map`, compared in `verify/display_advice_test.cpp`. The advice itself is chosen in `story/screens_lesson.*`; this is what you see beside it.

**While you drive** (`0C190D00`, `0C190DC0`) the game records you in three chosen bends of the course (table `0C3390C4`): position, angles, accelerator and brake, 60 times a second. On course
0, a circuit, it is the same bend in each of the three laps. Nothing is recorded in between, so there is no complete recording of a time attack.

**Afterwards** (`0C18D140`, `0C18D6A0`):

| Mark | Meaning |
| --- | --- |
| On the course map | Every wall hit deeper than 1 cm (the limit is per course, table `0C2909A4`). The mark grows with the depth |
| In the three bends | The same hits, and places where you used the gutter, all of one size. Only what fits in the picture |
| Red line | You were braking, whatever your right foot did |
| Green line | No brake, and less than three quarters of the accelerator |
| Blue line | No brake, at least three quarters of the accelerator |
| Beside the total and each section | You were faster than your best time, by at least a thousandth of a second |

Slips of the original, kept and tested:

- **The hardest crashes are not marked and do not count.** A hit more than 37.5 cm deeper than the limit makes a mark that is too large. The game shrinks it, but then forgets to count it, and the
  next one overwrites it. The number of marks is also the number of mistakes that chooses the advice, so a driver who only crashes hard can be told that the run was clean.
- The recording of a bend holds 30 seconds. Longer, for example standing still there, and the line is read from behind the end of the recording and written over the end of its own list.

Left out: how places in the world become places on the pictures (`0C1900A0`, `0C190240`, `0C190820`; a bend is enlarged by the ratio of the two pictures' sizes), and the figures and texts.
