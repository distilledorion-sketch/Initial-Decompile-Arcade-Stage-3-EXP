# The world around the race

What is drawn beside the cars, and what decides it. How a picture is sent to the graphics chip is left out.

| File | What it explains | Original | Compared in |
| --- | --- | --- | --- |
| [course_view](course_view.cpp) | Which pieces of a course are shown from where, in the picture and in the mirror; day, night and rain versions; spectators | `0C042700`, `0C19CE00` to `0C1A7C00`, `0C041700` | `scenery_course_test` |
| [course_light](course_light.cpp) | Light and fog of each course | `0C1ACC40` | `scenery_light_test` |
| [lamps](lamps.cpp) | The three kinds of light, and what the graphics chip gets of each | `0C054380`, `0C054980`, `0C054F80` | `screen_updates_test` |
| [trees](trees.cpp) | Which trees are drawn | `0C084780`, `0C084320` | `scenery_trees_test` |
| [rain_and_snow](rain_and_snow.cpp) | Rain, splashes, spray behind the wheels, tail lamps on the wet road, snow | `0C17F7E0`, `0C1ADFE0` | `scenery_rain_test` |
| [leaves](leaves.cpp) | Leaves thrown up by the wheels and carried by the slipstream | `0C06A540` | `scenery_leaves_test` |
| [crows](crows.cpp) | The crows over Myogi | `0C042520` | `scenery_crows_test` |
| [shade](shade.cpp) | How much daylight reaches a car | `0C03D100`, `0C063480`, `0C063C20`, `0C035500` | `scenery_shade_test` |

## Day, night and rain

- **Rain by day uses the night models** of the course under a grey sky. Light, fog, sky and the street lamps still tell the two apart. Happogahara has one set of models for everything.
- **Akina in winter** is Akina's road with its own models and the sky of a rainy day. If the race is a wet one, 320 snowflakes fall instead of rain.
- **Fog** makes the difference by day: on a fine day it begins to hide things at 3,000 to 60,000 (metres (?)), in the rain at 310 to 500 on most courses, in grey. At night it is
  black. Two lights that turn with the camera make everything look equally dull in the rain; at night there are up to four spotlights and no other direction of light.
- **The crows** fly only over Myogi, by day and in dry weather. That is the one set of models that has them. The flock follows a closed line and ignores the cars.

- **Cars get darker in the shade.** Each course has a file with one number per point of the road, 0 to 1, and in between it changes evenly (`/driveA/path/k_df_sdw.bin` for Akina). The road itself needs none, its shadows are painted. Happogahara has no
  such file, so a car is equally bright everywhere there.

## What is shown from where

- A course is cut into sections: 9 for Myogi and 8 for Usui, which are rings, 29 or 30 for the others. The sections are counted in one direction, whichever way you drive.
- **Two sections back and two ahead** are drawn, on Usui one. Akagi, Irohazaka and Myogi use detailed pieces for the nearest three and simple ones for the next two.
  Akina by day also shows the whole rest of the mountain in simple pieces; at night only what is near.
- **Views across the valley are exceptions written by hand:** Myogi's section 3 from section 6, Usui's 1 from 7 and 7 from 1, two more sections ahead from Akagi's section 3.
- **The mirror** gets simple pieces only: no spectators, no trees, no lamps.
- **Spectators** are flat pictures that turn to the camera, 8 to 12 different ones in turn. Only those of your section and its two neighbours exist. Nobody stands in Akina's section
  29 or Irohazaka's 14 and 24. They are there at night and in the rain too.
- **Trees** are drawn within a fixed distance: large ones 150 to 180 metres, medium ones 110 to 120, in the dark up to 50 metres less. Akagi also ties some trees to a section.
- **Start and goal:** on the two rings the lines are in the same place, so the first quarter, the middle and the last quarter have different pieces. Elsewhere only the direction matters.
- **Akagi has a wind wheel** with two blades on the roof of the house at the top. By day it turns once in four seconds; in the dark version it stands almost still.
- **Tsuchisaka has oil on the road** in a hairpin at (654, 534, 1408): a dark stain, spread over 15 by 25 metres. It is real: the road mesh has 30 triangles with the oil code under it, in the same place, and no other course has any.
  Neither the stain nor the loss of grip is there in the rain or against Kyoko, Ryosuke in his second race and Bunta. A second stain at (999, 612, 1437) behind traffic cones is always there and is only a picture.
- One tree of Tsuchisaka, at (354, 481, 828), is drawn by itself while you are in sections 4 to 8.

## Rain, snow, leaves

- **Rain:** 25 streaks at a time, always around the camera, falling at 170 km/h. The faster you drive, the more they lean towards you. In a tunnel (road codes 6 and 7 under any
  wheel) rain, splashes and spray stop.
- **Spray** rises behind the rear wheels above 17 km/h, for both cars.
- **Tail lamps shine on the wet road:** at night with lights on, brighter when braking, by day only when braking. With the lights switched off nothing gives you away but the brakes.
- **Leaves:** wheels on road codes 1, 2 and 11 throw up three leaves each on every update, until 80 are in the air. A leaf lives for a second and a half. The slipstream reaches
  9.25 times as far as the car moves in one update (5 metres at 100 km/h). Its axis lies 2.2 metres below the car, so it lifts the leaves. They fall under real gravity and lie flat on the ground.

## Oddities of the original

- **The opponent's leaves are never seen.** The place of his wheels is worked out and forgotten, and the leaves appear in the middle of the course's map. They still use up the 80.
- In the dark version of **Tsuchisaka** the far piece ahead is the wrong one, four sections too far; near the end of the course it is a spectator instead of a road.
- By day **Usui's** mirror shows section 1 twice instead of section 7.
- **Irohazaka's list of trees** is loaded and moved along, but never drawn. You still see trees there: they are built into pieces of the course, one for each section (58 to 86). Nine loose trees and bushes (160 to 168) are left over in
  the file of the day version.
- Spray starts in a slightly different place depending on the compass direction, because the car's movement in the world is used as if it were seen from the car.
- `ACourse_VH_3`, a newer version of Happogahara, is complete but nothing creates it. [street_lights](../cars/street_lights.h) describes its four lamps (`0C1A8100`). The version that is
  used lights only the two nearest of ten (`light_two_nearest`).
- A tool to try out fog with the cabinet's spare analog inputs is still there (`0C03CEE0`, "CH7 FOG DENSI"). Nothing calls it.

## Only mentioned

- **The course's own classes** all have the same methods with other numbers. Moving on to the car's place: `0C1A67C0`, `0C1A59E0`, `0C1A4A60`, `0C1A3D40`, `0C1A3180`, `0C1A1140`, `0C1A03C0`, `0C19E3C0`, `0C19D7A0`. Turning the two dull lights of a rainy day
  with the camera: `0C1AD580`. Drawing a piece, drawing it in simple form, its size:
  `0C19D000`, `0C19D0C0`, `0C19CEC0`, `0C19CF40`, `0C19CFA0`, and the same for the pieces of one course `0C03D740`, `0C03D7E0`, `0C03D6E0`. Where on the course somebody is: `0C19F3C0`, `0C03FC40`, `0C03A2C0`, `0C09AF60`. Place and direction of the start: `0C03FEE0`, `0C03FF20`.
  The course's light for a car: `0C1A43C0`. Letting go: `0C1AD6E0`. Nothing at all: `0C03A360`, `0C03FEA0`, `0C19AF80`, `0C0239E0`. `0C03AA40` and `0C03FA80` pass a call on.
- **Where the shadows of the cars fall** (`0C19B1E0`): on a dry day away from the sun, which is the first light of the course. At night and in the rain straight down (`0C03AA20`).
- `0C03CC20` (with `0C03D320` and `0C03D340`) is an older form of those two lights: 0.57 strong by day and 0.17 at night on every course. Its debug text names Sega's file, `a_race.c`.
- `0C17E940` makes the light of a tail lamp on the wet road as strong as the lamp faces you.

`0C053480` walks a list of lamps and gives the first 16 that are on to the chip; `0C112D40`, `0C1287A0` and `0C1136E0` call it for the lamps of a menu. `0C0842E0` moves the place from which the trees are chosen.

## Left out

Reflections on the car's paint ([../effects/reflection.cpp](../effects/reflection.cpp)), loading and releasing, the shape of the pictures, and the three course models
of the attract film (`k_dfa`, `s_uha`: Akina and Irohazaka, numbers 18 to 20).
