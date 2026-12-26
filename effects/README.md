# Effects

## Tyre smoke, spray, dust, skid marks and leaves

`tyre_effects` (original `0C066840`, `0C060860`, `0C0610C0`). Compared in `verify/tyre_effects_test.cpp`.

- **There are effects for one car only.** Seen from outside, it is your car. In the driver's view you could not see your own smoke, so the same four are used for the
  opponent's car instead, at a fifth of the size. The skid marks move over too, fainter on most courses.
- **Dry road:** the front wheels smoke under hard braking, the rear wheels in a slide. Strength is multiplied by a number per course, highest on Usui (1.5).
- **Wet road:** the rear wheels throw up spray above 22 km/h, except in tunnels (surface codes 6 and 7), where the road is dry. There are no skid marks in the rain.
- **Snow:** the same white cloud whenever a wheel would smoke, a bit denser from inside. The marks are worked out but always invisible.
- **Tsuchisaka on a dry day:** a wheel beside the road raises brown dust instead of smoke. Not at night.
- **Skid marks** need a strength above a threshold that differs per course: 30 on Happogahara, 100 on snowy Akina.
- **Leaves:** wheels on surface codes 1, 2 and 11 throw up leaves on every update (`0C06A540`), and your car's slipstream carries them along. The model is called `leaf`. See
  [../scenery/leaves.cpp](../scenery/leaves.cpp).

## What becomes of the smoke

`smoke` (original `0C13E240`, `0C13D800`, `0C13FC00`). Compared in `verify/smoke_test.cpp`.

- **A puff** leaves the wheel in two of every five updates, 24 a second, up to 10 cm to the side. There are 60 for the whole game. If they are used up, the wheel goes on without.
- It first **flies along with the car**, at about 91 percent of its speed for tyre smoke, 74 for spray and 70 for snow, and loses 2.35 percent of that in every update (snow loses none). Chance shakes it, spray twice as hard as smoke.
  Smoke and spray rise, snow falls.
- It starts with a radius of 10 cm (snow 5) and **grows** up to 2 metres (snow 1), faster behind a fast car. It lives up to 25 updates, less if the smoke is weak.
- **It is not drawn as a pile of pictures.** For each wheel the program lays a grid of 16 by 16 points over the part of the screen where its puffs are. The processor adds up at every point how much smoke
  lies in front of it, using a small stamp for the shape of a puff, and the graphics chip then draws one single sheet that is more or less transparent. That is why the smoke looks soft and costs the chip almost nothing.
- A puff that would be larger than 300 points on the screen is left out, so smoke never covers the camera.

- **Smoke of a wheel on the far side hangs behind the car, smoke of a near one in front of it.** The program takes the car as a rectangle of 2 by 4.2 metres and asks which of its sides face the camera ([smoke_drawn.cpp](smoke_drawn.cpp), original `0C140BC0`,
  `0C1401E0`; the choice between dry, wet and snow is in `0C13E960`). Then the whole sheet of that wheel is hung at the distance of its farthest puff instead of its nearest. Compared in `verify/smoke_drawn_test.cpp`, a million times.

Only mentioned: `0C13F9E0`, `0C13FBE0`, `0C140B80` and `0C17E040` give a wheel's smoke its settings and add it to the list.

`skid_marks` (original `0C150B80`, `0C151120`). Compared in `verify/skid_marks_test.cpp`.

- **A band 20 cm wide per wheel**, cut every five updates. Ten cuts are a piece, and 20 pieces are kept per mark, so the last 13 seconds or so stay on the road; then the oldest piece goes.
- **On dirt the band is brown** instead of black, while any wheel of *your* car is on a road code with 8 in it, even if the mark is your opponent's. The last cut of each piece stays black.
- Pieces are drawn up to 80 metres away.

## Glare

`glare` (original `0C0D36A0`). Compared in `verify/glare_test.cpp`. Night only.

- Every headlight that points at the camera gets a flare, if nothing stands between: no wall or road, no car within 1.5 metres of the line of sight, and not more than 100 metres away.
- The beam is narrow. A lamp turned 10 degrees away still shows 91 percent of its flare, 30 degrees 42 percent.
- **Only before the start, and in the mirror.** The switch for all this is on until the countdown begins; then the race turns it off for the main view (`0C05BBE0`), and only the mirror goes on showing it ([display](../display/README.md)). Nothing was found that turns
  it on again.
- **Headlights can blind you.** Looking almost straight into a lamp from less than 60 metres turns the screen white, more the closer it is, up to 56 percent. A car with its lights off has no
  flare and blinds nobody, which is part of the [blind attack](../driving/TECHNIQUES.md).
- When two cabinets race with [auras](../display/README.md), the white screen is left out.

Only mentioned: `0C0D29A0` loads the pictures of the flare (`/driveA/model/hilight/hilight`), `0C0D40A0` draws one.

## Reflections on the paint

`reflection` (original `0C048A60`, `0C048700`, `0C049320`, `0C0693C0`). Compared point by point in `verify/reflection_test.cpp`.

The shine on the cars is not a mirror of the scenery. In its debug texts the game calls it `envfake`:

- Around the car the game imagines **a box with four walls**: above, below, left and right. Each wall is a strip of 64 by 32 points from the disc, one set per course, one for day and one for night
  (`/driveA/envtex/..._t`, `_b`, `_l`, `_r`). A new picture of 64 by 32 points is put together from them, point by point, in every update.
- **The strips slide past at your speed along the road.** One full round takes 32 metres (700 / 21.6).
- **The course decides what is mirrored.** It holds four numbers for every point of the road: which strip belongs above, below, left and right just there. When one changes, the new strip comes in from the
  front with the movement, and goes out again if you turn round halfway.
- **What you see depends on the camera:** the picture is cut out of the box in the direction from the car to the camera, measured from the road, not from the car. So the shine does not turn with the car in a slide.
  The height of the camera counts only a tenth.
- **Both cars share one picture,** worked out for the car you are looking at. They get it in turn, so each is up to date 30 times a second. In the driver's view your own car gets none.
- **In the rain the reflections stand still.** Only on Tsuchisaka, in the tunnel, does your own car get new ones.

Replays and the demo use the same routines with a picture for each car (`0C04A5A0`, read only). The surroundings themselves are four small pictures, by day and by night, top and bottom
(`/driveA/envtex/`); `0C0497A0` gives them to every picture as soon as they are loaded.

## Flames from the exhaust

`backfire` (original `0C17C5E0`). Compared in `verify/backfire_test.cpp`.

- **Only the Lancer Evolution III has them**, and only with a different muffler and the misfiring system from its tuning list ([../sound](../sound/README.md)).
- While the engine misfires, a flame starts with one chance in five per update and lasts two updates, each with a length of its own, from a fifth to a bit more than normal. It lights the car orange.
- Your own car bangs with each flame. Your opponent's flames are silent. (`0C17C580` only hands the light of both flames to what it falls on.)

## The sun in the lens

`sun` (original `0C180C60`). Compared in `verify/sun_test.cpp`.

- **Only by day, in the dry.** Eleven pictures stand in a line through the middle of the screen when you look towards the sun, up to 78 degrees off. Straight ahead they are strongest.
- **The course knows from where the sun can be seen.** Each has a list with one entry per point of the road, about half of them on, so the flare goes out behind a hill or under trees without any test
  of what is in the way. It switches at once, without fading.
- The lists cover eight courses. For the ninth, snowy Akina, the program would read past their end (`0C337358`, `0C337378`: its list would be the address 1067, the first course's count). It does not come to that: the flare is only made by day in the dry (`0C17D560`), the Bunta Challenge is always at night and the records know snowy Akina only wet.

## Glowing tail lamps with streaks

See [LIGHT_TRAILS.md](LIGHT_TRAILS.md). Only mentioned: `0C181160` loads the pictures of the older version that nothing creates, `0C1814E0` asks whether a piece of its streak is large enough to be drawn.
