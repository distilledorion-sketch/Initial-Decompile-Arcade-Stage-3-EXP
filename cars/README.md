# Cars as they appear

| File | What it is |
| --- | --- |
| [car_drawn.h](car_drawn.h), [car_drawn.cpp](car_drawn.cpp) | From the published car (`CarSnapshot`) to the parts on the screen: place, wheels, lamps, pop-up lights, tuning parts |
| [assembly.h](assembly.h), [assembly.cpp](assembly.cpp) | From the choices on the card to the models: parts, paint, gloss, reflections, number plate. The whole story is in [ASSEMBLY.md](ASSEMBLY.md) |
| [shadow.h](shadow.h), [shadow.cpp](shadow.cpp) | The shadow under a car: an invisible volume |
| [viewer.h](viewer.h), [viewer.cpp](viewer.cpp) | The developers' car viewer, from the hidden menu |
| [headlights.h](headlights.h), [headlights.cpp](headlights.cpp) | The headlights' light on the road and on the walls |
| [street_lights.h](street_lights.h), [street_lights.cpp](street_lights.cpp) | The nearest lamps beside the road, and the tunnel's light on the car |

Tyre smoke, spray and skid marks are in [effects](../effects), headlight switching in [rules/lights](../rules/lights.h).

## What the driving code shows you, and how

| You see | It comes from |
| --- | --- |
| Front wheels turned | the steering, up to 42 degrees at full lock (`CarSnapshot::front_wheels`) |
| Wheels moving up and down | the suspension of each corner. The calipers move along and steer, but do not roll |
| Wheels rolling | the rolling angle per wheel; the wheel on the other side is the same model turned round, so it rolls backwards |
| Discs glowing | the brake heat, one byte per wheel |
| Body leaning and diving | the car's pitch and roll, worked out by the physics from the suspension. Nothing is added for show |
| Brake lights | bit 0 of `lights`: the rear lamp exists twice, dark and lit, and a rear wing can have a lamp of its own |
| The car standing on a slope | it is lifted along the road's own direction by the height of its axles, 27 to 33 centimetres |

- The model is drawn 2 centimetres lower than the car really is, and the wheels 2 centimetres higher than the model, so the wheels are right and the
  body sits a little lower.
- **Pop-up headlights** take 40 updates, two thirds of a second. Seven cars have them: the Trueno AE86, the MR2, the 180SX, the three RX-7s and the first
  Roadster. They open between 41 and 73 degrees; the Trueno's turn the furthest. The part changes from the shut one to the moving one as soon as the switch
  is turned.
- **Tuning parts** come in up to six versions per place, packed three bits each into one word. A part's number is the place's first number plus the version.
- Tuned wheels stand further out: the model's own track plus an extra per front and rear part.
- The Evo VI has a rear wing of its own for one colour. The Cappuccino and the first Roadster push the muffler 4 centimetres back behind one rear bumper, and the
  Celica moves two mufflers to fit its standard one.

## Headlights

The graphics chip has no lights that reach the ground. So the game lays a flat, bright mesh on the road in front of the car, corner by corner, 10 centimetres above
the surface, 7 by 15 metres around a point 1.5 metres ahead (the mesh's own units are not known). For the walls it follows a ray from the lamps to every corner of a second mesh,
16.7 metres ahead. Where the ray meets a wall, the corner is put 15 centimetres in front of it; elsewhere it is black, which means invisible.
Both use the same road queries as the physics. **The light on the walls is finished but never used:** no car in the program gets the object for it (`iLightObjWall`; its constructors `0C0D5380`, `0C0D55A0` are referred to by nothing).

## Other lights on the car

- On two night courses (called `uh2` and `vh3` in the program) the car is lit by the four nearest of 31 or 10 lamps. Nothing
  creates `vh3`, a newer version of Happogahara; the one that is used lights the two nearest ([../scenery](../scenery/README.md)).
- In Tsuchisaka's tunnel an orange light fades in once all four wheels are on the tunnel's road (surface code 7), twice as bright in one of the
  course's two versions (? night).

## Oddities of the original, kept

- The second extra layer of a car looks at the light switch instead of the lamps, so its pop-up lights are in the wrong place while they close.
- The four nearest lamps are switched on by the wrong numbers: the lamps moved to the four places are always the first four. (?) It works because nobody
  switches a lamp off again.
- If a corner of the light on the road falls off the edge of the course, the triangle's remaining corners are skipped and stay where they were.

## Shadows of lamps, finished and never used

The routines that build the shadow exist twice. One takes light from far away, like the sun: every corner is moved the same way. The other takes **a light at one point** and moves every corner straight away from it, so the shadow spreads
(`cast_shadow_of_lamp` in [shadow.h](shadow.h), original `0C1DB380`, `0C1DA5C0`, `0C1DA9A0`, `0C1DADE0`, `0C1DB220`). Nothing calls it: no street lamp and no headlight throws a shadow in this game. `verify/cars_shadow_test.cpp` compares both.

## Left out

- What some of the 212 places look like (17, 106, 198, 205 to 208). It takes the model files to see.

## Is the car there yet?

[ready.h](ready.h), [ready.cpp](ready.cpp): a car's files arrive one by one. Every update the scene asks the car, and when shape, list of parts and pictures are there, the car puts itself together: every part in its normal
place, two numbers of the paint, the clothes of its owner. **A file that cannot be read is not reported:** the car looks as if it were still loading: both places that ask `GACar::CheckLoadBG` by name (`ACar::finish_car`, and the ranking's car in `0C02C000.txt`) only ask whether the answer is 1. Whether the scene then waits for ever depends on the scene, not looked at for each (?). Compared in
`verify/screen_updates_test.cpp`.

Only mentioned: `0C025980` loads the two shapes of the shadow, and those of an AE86 (`sdwtoy_ae86t`) for a car without its own; `0C02A920` sets how much of each wheel is seen; `0C19B240` gives a car the light of the
course: the light from everywhere (`0C0354E0`), two lights that turn with the camera, three with a direction and four spotlights (`0C035540` adds one of them); `0C035520` reads how much daylight the car gets ([shade](../scenery/shade.h)); `0C191260` is one more
number of its paint; `0C037720` closes the car viewer. `0C0257A0` asks for the list of parts, at once or in the background; `0C026200` and `0C025F60` put the parts in order and keep a copy of the list; `0C034DA0` and `0C034E00` set the paint; `0C191320` is one of its
numbers; `0C0365C0` and `0C0E21C0` write a player's name on the number plate ([assembly.h](assembly.h)); `0C0D5320` gives the same place to all copies of the picture on the paint; `0C02A9E0` is the scale of a car, always 1.
Lights of a night race: `0C0633C0` and `0C063B60` switch on the
lamps of the first and the second car and let them fall on the road and on the other car (`0C063420` and `0C063BE0` hand a lamp to a car). `0C063D60` makes one more spotlight, half as bright, 60 to 100 metres, 60 degrees wide, for road and
cars, like the one of the recorded scenes (`light_scene` in [../attract/scenes.h](../attract/scenes.h)).
