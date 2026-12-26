# On the screen during a race

The numbers, signs, start signal, course map and advice map are in [RACE_DISPLAY.md](RACE_DISPLAY.md).

## The cup of water

`cup_of_water` (original `0C17D2A0`): the paper cup from the story, on your dashboard. Compared in `verify/cup_test.cpp`.

The player's display option (`navi` on the card, `0C31CE3E`) decides what is drawn beside the race (`0C064880`): 0 the course map, 2 the cup of water, anything else
nothing.

The water is a film of 60 pictures, 29 and 30 being level. What you do picks the scene:

| You | The water |
| --- | --- |
| Stand still | Level |
| Drive | Ripples, 14 updates per wave |
| Drive over a strip painted across the road (surface code 20) | Shakes, twice as fast and four times as far |
| Drop a wheel into the gutter | Tilts to one side and comes back within half a second |
| Touch a wall by less than 5 cm | Tilts a little further, for a third of a second |
| Hit a wall harder | Goes to the brim in a twelfth of a second, and spills |

It does not simulate water. Sliding, braking or cornering hard makes no difference: only walls, gutters and that one surface count.

[cup_and_glow.cpp](cup_and_glow.cpp) (original `0C17D020`) draws it, compared in `verify/display_cup_and_glow_test.cpp`: a million cups. The 60 positions of the water are 60 separate models, and six more are the drops that jump over the edge,
three on each side. Your cup and the other player's are two different ones.

## The glow around strong drivers

`aura` (original: part of `0C17B0A0`, compared in `verify/aura_test.cpp`). When two cabinets race, drivers above level 10 glow:

| Driver level | Aura |
| --- | --- |
| up to 10 | none |
| 11 to 20 | blue, growing with each level. Yours goes from 65 to 97 percent, your opponent's from 65 to 100 |
| 21, 22 | green |
| 23, 24 | crimson |
| 25, 26 | orange |
| 27 | red |
| 28 | yellow |
| 29 | purple |
| 30 | cyan |
| above 30 | white; from ten wins in a row on the linked cabinets a tenth pattern, which the files call `spa` |

`draw_glow` in [cup_and_glow.cpp](cup_and_glow.cpp) (original `0C17B900`) puts it into the picture: one flat picture per car that always faces the camera and stands behind the car, so you see it around the edges.

## In which order the picture of a race is made

[race_picture.h](race_picture.h) (original `0C069EC0`, `0C05B3E0`, `0C05B4C0`, `0C06A2E0`, `0C05B520`, `0C05B580`) is the list: cars and their shadows, the course, what is far away, leaves, smoke, skid marks, glare. What is transparent has to come after what lies behind it. Compared call by call in
`verify/display_race_picture_test.cpp`: a million pictures.

- **The mirror shows less:** the opponent, the course in simple pieces and his headlights. No smoke, no skid marks, no leaves. Its camera sits in the middle of your car, 80 centimetres up.
- **In the driver's view your car is not drawn, but its shadow is.**
- **The glare of headlights in the main view ends with the countdown.** While you drive, only the mirror shows it, so oncoming or following headlights do not blind you in the picture itself.
- Skid marks would disappear if a word of the race rose above 2 (`0C06BC80` can raise it), but no caller of that routine was found.
- At night a spotlight goes with your car, 5 metres above it.

Only mentioned: `0C061A60` draws the course's pieces at start and goal (the course's method 7), `0C0242C0` tells a view which part of the screen is its own, in squares of 32 pixels, `0C024240` and `0C024280` add something to the list of what a view draws, `0C0231A0` draws a view into a texture instead of the
screen. `0C05D120` and `0C05D200` open and close the output of the picture for six updates before a linked race (`ARaceEffect`). `0C068BE0` lights a lamp in the message to the other parts of the cabinet for 45 of every 60 updates while the race is in its countdown or being driven (phases 1 and 2 in rules/race_flow.h).
`0C16BF00` passes a number on to the picture of the driver's new level.
