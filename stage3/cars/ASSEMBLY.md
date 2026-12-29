# How a car is put together

[assembly.h](assembly.h), [assembly.cpp](assembly.cpp). The game's own class is `GACar`, which is itself a set of models (`AModel`); `ACar` adds what a race
needs. How a model looks inside: [../models](../models/README.md). How the parts are placed and moved while driving: [README.md](README.md).

## The files of a car

A car has a name such as `toyota_ae86t` and one for its shadow, `sdwtoy_ae86t` (`0C2EF410`). From these come

| File | What it is |
| --- | --- |
| `/driveA/model/car/NAME/NAME_pol.bin`, `.tbl` | All shapes: body, every version of every part, lamps, wheels. The program uses 39 to 99 per car |
| `/driveA/model/car/NAME/NAME_tex.bin`, `.tbl` | Their textures |
| `/driveA/parts/NAME.bin` | Where number plates, lamps, wheels and calipers go: 23 times scale, angles, position (`Mount` in [car_drawn.h](car_drawn.h)) |
| `/driveA/model/shadow/SHADOW/SHADOW_pol`, `_tex` | The shadow on the road ([shadow.h](shadow.h)) |
| `/driveA/model/numberplate/numberplate_pol`, `_tex` | The number plate and its ten digits, shared by all cars. The Cappuccino is a small car and gets the yellow one, `numberplate_y` |

A car without a name would become a Trueno AE86.

## The 212 places

The program does not ask for "model 37 of the file" but for a place, for example "version 2 of the muffler". A table per car (`0C33B250`) translates 212 places
into model numbers, -1 for nothing.

| Place | What | Place | What |
| ---: | --- | ---: | --- |
| 0 | Body | 80 | The body once more, for the reflections |
| 1, 2 | Lamps dark, the second while braking | 81 | Windows, for the reflections |
| 3, 4 | Lamps lit, the second while braking | 82 to 87 | Noses |
| 5 to 10 | Nose, version 0 (standard) to 5 | 88 to 99 | Glass of the left mirror, 6 versions, then of the right one |
| 11 to 16 | Mirrors | 100 to 105 | Mirrors |
| 17 | The radiator grille | 106, 107, 108 | The grille, lamps shut, lamps open |
| 18, 19 | Pop-up lamps shut, moving | 109 to 114 | Bonnets |
| 20 to 25 | Bonnet | 115 to 138 | Skirts, rear bumpers, wings, mufflers, 6 each |
| 26, 27 | Stickers | 140 to 186 | The same as 80 to 138 without the glass of the mirrors, for the light of the tunnel |
| 28 to 33 | Side skirts | 187 to 192 | Lamps of the nose, by version |
| 34 to 39 | Rear bumper | 193 to 198 | Lamps of the rear wing, by version |
| 40 to 45 | Rear wing | 199 to 201 | Three loose parts |
| 46 to 51 | Muffler | 202 to 208, 210 | Special parts of single cars, see below |
| 52 to 58 | Wheels, 7 versions | 209 | The sticker of a team, on opponents' cars |
| 60 to 63, 65 | Brake calipers, glow of a hot disc | | |

What a place means was worked out from the code that draws it and from the developers' car viewer; on 25 December 2026 the models themselves were looked at too. Also in the table: 59 a number plate with the digits 123-45, 64 a brake disc,
78 the inside of the car and everything black below it, 79 the glow of the lit lamps. Many places hold a flat dummy where a car has nothing. Two names are Sega's: the
program prints `A_PID_BODY_E00: 80` and `A_PID_BODY_T00: 140`. Together with the texture names `envfake` and `dummyenvidx` this says what the two extra layers
of a car are: **E is the reflection of the surroundings, T the tunnel light (?)**. The second set is not in the file. While loading, the program copies the
first set, so that the copies can have another texture and another strength.

## What a chosen part does

A choice is stored in one word, three bits each, in this order (the letters are from the developers' viewer): nose `FS`, mirrors `MR`, one unused bit, bonnet
`BN`, side skirts `SS`, rear bumper `RB`, rear wing `RW`, muffler `MF`, wheels `TI`, colour, stickers `ST` (2 bits), extras `E1` and `E2`. Then the place with
that version is drawn. Version 0 is standard, 1 to 5 are the five tuning courses A to E. Three cars have their versions in another order in the file: the RX-7
Type R, and the wheels of the Evo III and the Impreza GC8 VI.

Other effects:

- **Wider track.** A tuned nose moves the front wheels outwards, a tuned rear bumper the rear wheels. For the three AE86 and AE85 the side skirts decide both,
  for the two RX-7 FD the nose. Only for the eye: this value is read by the drawing code alone.
- **The grille** (17) disappears with noses that bring their own.
- **RX-7 Type R, second nose:** fixed lamps instead of pop-up lights. The moving parts and their reflections are switched off.
- **S2000, first rear bumper:** brings its own muffler.
- **180SX, first wing:** the standard wing stays below it. **AE86, first nose:** is added to the standard one.
- **Evo IV, first colour:** has the mirrors of the first tuning course from the start.

## Colour

The artists left every material that takes the car's colour **plain white and without a texture**. While loading, the program looks for these among the parts
(not the wheels), and marks them; a colour is then written into the marked ones. So a repaint needs no new texture, and a model with another white, untextured
material would be painted as well. It can mark 256 materials.

A car has 1 to 8 colours (`0C33B1A0`). Some colours are more than paint:

| Car | What else changes |
| --- | --- |
| Trueno AE86, Levin AE86 | Colour 0 gets the maker's lettering in black (place 203), 1 and 2 in a light colour (204) |
| Levin AE85 | The other way round for colour 0 and 2, and colour 1 |
| Silvia K's S13 | Colours 0 and 1 are two-tone: body, noses, skirts and bumper are other models (66 to 71 and 72 to 77) |
| Evo VI | Colour 1 has large stripes, one model per standard part (207 bonnet, 208 nose; 198 red pieces on the rear bumper), another cover of the lamps and a wing of its own |

Each colour's record has eight more numbers: brightness and sharpness of the highlights for dry and wet roads, then the strength of the reflections (?). Silver
has a sharpness of 40 and 25, dark blue 200 and 165, plain white 250 and 230: metallic paint was meant to shine in its own way. **Nothing reads these numbers.**
The routines that should look them up return the same constants for every car and colour, with the sharpness of plain white.

In the rain the first layer, the reflections, is switched off, except in the tunnel of Tsuchisaka (`0C062FA0`, read, not tested).

What is used: highlights at a fifth of full brightness with sharpness 250, in rain 230. Reflections at 35 per cent; on Akagi, Akina, Shomaru and Tsuchisaka 28
per cent on the paint and 40 on the windows. The glass of the mirrors reflects with 70 per cent, the light of the tunnel has 65. Reflections are **added** to
what is drawn below, so they never darken the paint.

The picture for the reflections is painted by the program 30 times a second ([../effects](../effects/README.md)). To make that possible the loader sets every
reflecting surface to a texture of 64 by 32 points with 5+6+5 bits, whatever the file says.

## Places that mean something else on every car

| Car | 203 (and 204) | 209 |
| --- | --- | --- |
| Trueno AE86 | The maker's lettering, `TRUENO`, `APEX TWIN CAM 16`: black (204: light, for the dark colours) | The name of the tofu shop on the door, and a white line at the back |
| Levin AE86 | The same with `COROLLA LEVIN` | A roll cage |
| Levin AE85 | `COROLLA` in black (204: grey) | `AKINA SPEED STARS` |
| MR2 | | `TRD` |
| MR-S, S2000, both Roadsters, RX-7 Type R | A roll bar or cage | RX-7: `RedSuns` |
| Cappuccino | Two roll hoops behind the seats | |
| Silvia K's S13, 180SX | | `AKINA SPEED STARS` |
| Silvia Q's S14 | `Silvia`, large, in thin lines | `RedSuns` |
| Silvia S15 | **Two people**, black outlines, in both seats | |
| Sileighty | | **One person** in the passenger seat, on the left |
| Evo III | | `Emperor` |
| Evo IV | | `monster` and `Emperor` (for a player: 26 and 27) |
| Evo VI | Black frames of the side windows (204: the same in white, with the stripe along the side) | |
| Impreza GDB | `STI`, light (204: pink) | |
| Skyline 25GT | | `SSR` |

205 and 206 are the lettering `TOMMI MAKINEN` on the Evo VI; on the Levin AE86 205 is an open front with the intercooler to be seen. 199 and 200 are the wiper of the Silvia S13 and S14 in two positions. For the GT-R R32, the Evo V, the RX-8,
the Civic EG6 and the Evo VI the code asks for 209, but their files have none.

So people are to be seen in two opponents' cars only: Mako has a passenger, and in the S15 of the two from Tokyo both seats are taken. No other car has a part with a person.

## Opponents

`0C2F4758` holds the parts and the colour for each of the 31 opponents, `0C2F48CC` the five digits of the number plate. Takumi's car carries 13-954 in both of
his races, Keisuke's 63-887. Being an opponent also changes the car itself:

- Place 209 is mostly the sticker of the driver's team (table above). The shop sells stickers for the same cars and names them: `FUJIWARA TOFU SHOP` for the Trueno, `SPEED
  STARS` for the Levin AE85, the S13 and the 180SX, `RED SUNS` for the RX-7, `EMPEROR` for the Evo III.
- Trueno: only Takumi's two cars get place 209, no other opponent's.
- RX-7 Type R: Keisuke's first car has 209, his second has neither 209 nor the roll cage, Kenta's has the roll cage (203).
- RX-7 FC3S: Ryosuke's first car has a sticker (26), with the fourth rear bumper a different one (210).
- Most other cars show 209, some 203, for any opponent.

A player gets some of these places through a sticker. The two extras `E1` and `E2` are prepared for seven cars, but no shop sells them; only opponents have
them. `E1` shows on Wataru's Levin, which has the open front with the intercooler (205); on the open cars it is the roll bar. **A player's number plate comes from the name**: each of the five letters is multiplied
by a number of its own, the sum's last five digits go on the plate. The same name always has the same plate (`plate_from_name`).

## The shadow

[shadow.h](shadow.h), [shadow.cpp](shadow.cpp). A car's shadow is not a dark picture on the road. The shadow file holds two simple shapes, a wheel and a body.
Every triangle of them that is turned away from the light is stretched along the light, the body by 2.5 metres and each wheel by half a metre. The result is a
closed, invisible volume, and the graphics chip darkens whatever is inside it. So the shadow follows slopes, kerbs and walls by itself and falls on other cars
too; the program asks nothing about the road. And if a car jumps higher than its shadow is long, it has none.

What the shapes look like (all 35 drawn and compared, 2026-12-25): **the body is a closed lump of 56 to 150 triangles with the outline of the standard car, without a wing.** Tuning does not change it. All cars share one wheel, equal to the last byte.
There are only 24 different bodies for 35 cars. The same body have both RX-7 FD, both Roadsters, Evo III and IV, **Evo V, VI and VII**, 180SX and Sileighty, both S14, both Impreza GC8, the three AE85/AE86, and **the GT-R R32 and R34**, which are not the same car at all.

In a race the direction comes from the course and is the same everywhere on it (`0C069EC0`). Elsewhere it is straight down.

Three groups of routines carry "shadow" in their name in an early, literal translation (not included) but are something else: `0C034FA0` and `0C0D4C80` make the pool of light in front
of the headlights (`iLightObj`), `0C0D2E20` and `0C0D3BE0` belong to `iHiLight`. The routines for the height of a rounded road (`0C0C0A40`, `0C0C12C0` and those
around them) are called only by `0C0C15E0` and `0C0C16A0`, and the addresses of those two stand nowhere in the program: no caller at all. That they are an earlier version
of the road queries is our reading (?).

## The developers' car viewer

[viewer.h](viewer.h), [viewer.cpp](viewer.cpp). One of the test screens still in the game, class `ACarViewer`. It lists the folders in `/driveA/model/car`, so
it shows what is on the disc. Its pages, in its own words: `Car`, `Light` (one main light and two weaker ones, a third of a turn apart), `Material` (mix a
colour; "GETS!!" chooses one of the car's own), `EnvMap` (strength of the reflections), `Parts` (every part, and the opponent), `Parts(Point)` (the parts a
player has after a number of points on a tuning course). While you watch the car, two more buttons switch the headlights and the brake lights.

Slips, all harmless: the special rules of a car see parts chosen by points only after the next change; the last tuning list cannot be reached; and one of the
weaker lights is switched off by "night" and never comes back (read in `0C037220`, not tested).

## Oddities of the original

- The Roadster's bonnets are reflected from two places of their own (111, 112), and their strength follows the windows, not the paint.
- Place 139 is searched for a texture number that is then thrown away.
- The two values at `+890` and `+894` can only be seen in the developers' material screen.

## How it was checked

`cars_assembly_test` runs the original routines on made-up models with the program's own tables and compares every byte of the car and of all its models, and
the file names of all 35 cars. `cars_shadow_test` compares every corner of every piece of shadow for made-up shapes in all three forms they can have.
`cars_viewer_test` compares the viewer's state and everything it does to the car, page by page.

Left out: making and deleting the objects, printing, a car's lights in the tunnel (see [street_lights.h](street_lights.h)), and `0C029DA0`, which puts a
finished picture in place of the reflections for menus.
