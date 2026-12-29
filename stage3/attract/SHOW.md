# The show while nobody plays

[attract.cpp](attract.cpp) decides which screen follows which. This page is about the screens themselves.

## The screens and how long they stay

The program's own list of names (`A_ASEQ_...`) has 16 entries, but 18 screens are created: the two rating notices were added later, so **from number 9 on the names are two places off**. The
numbers below are the ones the code uses. The debug texts in the screens themselves settle it: number 12 prints `ADV RANKING INIT`, number 17 `WAIT INIT`, 9 and 10 `RATING INIT` and
`RATING2 INIT`, and number 11 is the object called `iGasStand`. `attract.h` uses the corrected names.

| No. | Screen | Time | How it ends |
| ---: | --- | --- | --- |
| 0, 1, 2 | Warning, card cleaning, first contact with the other cabinet | | once after switching on (?) |
| 9 | Rating notice, only with country setting 1 | 4.6 s | by itself |
| 3 | Sega logo | 4.4 s and longer | when the next screen is loaded, the other cabinet has caught up and the card reader is ready |
| 4 | Rosso logo | 6.5 s | by itself; a jingle after half a second |
| 5 | Caution | 3 s | by itself |
| 6 | Title | 1 s and longer | when the film is loaded. Two cabinets begin it together |
| 7 | **The film** (called "demo") | 97 s | by itself |
| 8 | Big title. **If the board is made for country 4, AUSTRALIAN VERSION stands on it** | 15 s | by itself |
| 10 | Second rating notice, only with country setting 1 | 4.6 s | by itself |
| 11 | Petrol station | 37 to 49 s | after the last line |
| 12 | Ranking, then back to the Sega logo | | not looked at here |
| 13, 14 | Title and **replay of the last race**, once after a race instead of 6 and 7; then 8 | the last minute of the race | [camera/replay](../camera/replay.h) |
| 15, 16 | Title and live pictures of the race on the other cabinet, then 8 | | when that race ends |
| 17 | Waiting for the other cabinet, then the Sega logo | | |

None of these screens looks at a button. The controller around them does: a paid credit or START begins a game from the Sega logo on, a coin jumps to the big title, and pulling the gear lever
down during 7, 11, 14 or 16 shows the ranking at once.

[demo.h](demo.h) has the exact fades of the notices, the big title and both logos. Compared in `verify/attract_show_screens_test.cpp`: every screen from beginning to end.

## The film

[film.cpp](film.cpp) (original `0C0E6FC0`). Compared in `verify/attract_show_film_test.cpp`: two whole films with the original's own pictures and fades, then random pieces.

- **Six cars on Akina at night, in the dry.** The drivers are numbers 13, 29, 8, 12, 10 and 30: Takumi twice (first and second race), Keisuke, Ryosuke, Nakazato and Bunta. The course model is one of
  its own (`k_dfa`). The cars drive a recording (`o_advcg.bin`), the cameras come from another file (`o_camadv.bin`).
- **39 shots.** The recording is cut into parts; when one is over, the film cuts to the next camera and the next pair of cars. Only two cars are ever in the picture.
- **The script is written into the code**, in sixtieths of a second: at 0 the music starts and both cars have their lights off; at 500 they switch them on; at 5,550 and 5,720 they go off again;
  the end is at 5,830 at the earliest, once the recording has run out.
- Leaves fly in the first four shots only. Shots 16 to 24 get less than half of the light.
- **206 pictures** pass over it. Each has a time to appear, to be fully there, to start to go and to be gone, and moves and grows in a straight line meanwhile. Six fades cover
  the screen: three to black, three white flashes.
- A second list of pictures that would ignore the shadows is empty.
- What they show: the names INITIAL D and PROJECT D, faces from the manga in black and white, six large characters 公道最速伝説 ("legend of the fastest on public roads"), the names of the four teams (Akina SpeedStars, RedSuns, NightKids, Emperor), the author and the logo.
- **The Rosso logo is an animation of 210 shapes**, one per update: pen strokes that fly together and fall apart again. The way back begins at 175, so 170 to 174 are never shown, and neither is the grey board behind them (210).
- Three versions of the film can be chosen. All three are the same.

## Smoke, marks and light in the film, in replays and in the ending

[scenes.cpp](scenes.cpp) (original `0C0E3900`, `0C0E4000`, `0C0E4320`, `0C0E31A0`, `0C04A100`, `0C0E4FC0`, `0C0E8040`). Compared in `verify/attract_scenes_test.cpp`: 250,000 random scenes, almost a million comparisons.

A recording holds where the cars were and what their wheels did, but no smoke. So the smoke is made again while you watch, by simpler copies of the routines of a race. That is why a replay
does not look exactly like the race:

- **Both cars smoke**, not only the one you see best. But only their rear wheels do, so nobody smokes when braking.
- **The course has no say.** In a race each course has its own factor for smoke and its own threshold for skid marks; here the recorded strength is used as it is. Spray also rises in tunnels.
- **Leaves** are thrown up by the first car only.
- **At night a spotlight goes with the camera**, 5 metres above it and 15 metres along its z axis after half a turn about the vertical (the move is 0, 5, 15, read at `0C0E35D8`), tilted by 45 degrees. The lamps of the cars alone would leave them black for a camera beside
  the road. In a race the same light goes with your car.
- **In the film** the lamps of a car light the road and the car itself, but not the car in front as in all other scenes.

Only mentioned: `0C0E8C00` opens a replay (title, course, file of cameras, recording, names of the cars; each car has the number of its piece of the recording in the upper bits of its settings, and the music plays
if the operator allows it). `0C0E54A0` reads a recording from the disc and counts the frames that fit; `0C0EC0A0`, `0C0EC0E0`, `0C0EC100` and `0C0EC120` tell its pieces, their number, the frames and the table. `0C0E5440`
and `0C0EB220` copy the cars of one moment out of it; the ending can take them from a second recording. `0C0EBF20` and `0C0EBF40` give the numbers of the two cars, `0C0E6FA0` does nothing. The film's course is drawn by `0C03FCE0`:
31 pieces, from two before the car to two after it, and piece 30 always; `0C03FDE0` moves its sky sideways with the camera.

## The race on the other cabinet

[relay.cpp](relay.cpp) (original `0C06E1A0`, `0C06F5C0`, `0C06F920`, `0C1916E0`, `0C191680`, `0C057380`). Compared in `verify/attract_relay_test.cpp`: a million pictures.

While one of two linked cabinets races and nobody sits at the other, the idle one shows that race live. **What is written over it is there to bring you to the seat:**

- the name and the level of the driver;
- two boards that take turns, three seconds each: **how many races in a row he or she has won** (from two on), and **how many points you get for ending that**: 2,000 for every win, at most 20,000.

The names are in the lettering of the menus. Only the letters that are needed are loaded, and "12" with them, for no reason that we found. A name without letters is replaced by the one for "nobody" (`0C1917A0`,
`0C191800`). `0C16D940` reads one of six values out of the other cabinet's message, 2 for the level and 4 for the wins in a row.

## The petrol station

[petrol_station.cpp](petrol_station.cpp) (original `0C0D0D20`). Compared in `verify/attract_show_station_test.cpp`: every line of every talk.

- Three people talk. **One of three subjects per visit, in turn:** the player's card (17 lines, 48 seconds), racing a second cabinet (18 lines, 49 seconds), the ranking on the Internet (14 lines,
  37 seconds). A freshly started cabinet begins with the card.
- **A cabinet without a card reader never mentions the card, one without a second cabinet never mentions linked races.** The debug texts call that `SetNoCardGame` and `SetNoLinkGame`.
- A line stays for two thirds of a second and a twentieth more for every letter.
- While they talk about parts "from 41 different manufacturers", their logos scroll by. **Six of the 41 signs are blank** (pictures 48 to 53, plain white): only 35 logos are to be seen on the export disc, and some are divisions of the car makers. Why they are empty is not known; makers who gave no leave for abroad (?).

[station_page.cpp](station_page.cpp) (original `0C0D0F60`) is what it looks like. Compared in `verify/attract_station_page_test.cpp`: a million pictures. **The speech bubble is as wide as its text:** a left end, a
stretched middle and a right end, one set each for one, two and three lines. The logos run in two rows, three pixels per update.

## A leftover: the old demo

`ADemo` (`0C0445A0` and what follows) is a complete screen that nothing creates: no pointer to it exists in the program. It would have shown Takumi against Ryosuke on Akina at night from a recording of up
to three minutes (`i_cgrec_adv.bin`), with four cars loaded and two in use. Read from an early, literal translation (not included); not rewritten.
