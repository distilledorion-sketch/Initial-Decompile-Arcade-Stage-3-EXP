# Rival

How the computer opponents drive. Start with `update_rival()` at the bottom of [rival.cpp](rival.cpp).

**The rival does not play by your rules.** It has no engine, gears, grip or drift. It is carried along a recorded line at a
recorded speed: a speed in km/h for every point of every course, in both directions.

**What makes opponents different is small.** On top of the recorded speed there are only these:

| Setting | Effect |
| --- | --- |
| Basic strength | One multiplier per opponent, from 0.93 to 1.11 |
| Early pace | Up to 1.2x for the first **5 seconds** of the race (Mako, for example); Ryosuke starts at 0.94x. Meant were probably 13, see below |
| Two course sections | Some opponents are 2 to 10% faster or slower between two points |
| Difficulty | Up to 1.135x |
| Your defeats against him | Down to 0.9x ([../story](../story/README.md)) |
| Rain, snow | 0.97x, 0.93x |
| Bunta Challenge | Its own strength, in 15 steps per course |

**The rubber band.** If the rival gets too far ahead of you it drops to 70% of the recorded speed. Too far behind, it goes at
120%. In both cases every setting in the table above is ignored. How far is "too far" differs per opponent: 9 to 99 line
points ahead, usually 10 behind.

**Special corners.** Takumi has six corners on Akina where he looks further ahead and turns harder or softer. Kai has two on
Irohazaka. The three opponents on Shomaru steer more lazily everywhere. Everyone else drives identically.

**They are their famous tricks.** Driven on the real roads of the disc, with and without these rules:

| | With his rules | Without | What changes on the road |
| --- | ---: | ---: | --- |
| Takumi, Akina downhill, dry | 217.0 s | 218.1 s | His inner wheels go into the **gutter** in all six corners. Without the rules never |
| Kai, Irohazaka downhill, dry | 201.2 s | 204.6 s | He **cuts across** both places, up to 5 metres beside his line, partly over the spot of the jump and over ground closed to players |

The other rivals on Akina have their inner wheels in the gutter for a fifth of a second at most in the whole race. The gutter itself does nothing for Takumi: his
second comes from the shorter way. He has no grip that could get better. (`tools/rival_drive.py`)

## Things you might not expect

- The drift is acted. The car moves in one direction and the body is turned to another. Neither changes its speed.
- Tyre smoke comes from the shape of the road ahead, not from sliding.
- You cannot push it. In a collision only your car moves.
- Its speed changes by at most 1 km/h per update.
- After the finish it simply copies your speed.
- Away from Myogi and Usui, which are circuits, it stops dead at the end of its line.
- Body roll looks like a bug: pitch adds its rate to the angle, but roll is set to the rate, so the body never holds a lean.
- **The clock of the early pace starts too soon.** It allows 779 updates, 13 seconds, but it counts from the moment the cars are put down. One second of settling, the camera shots
  and 3-2-1 use up 481 of them, so 5 seconds of racing are left. On the real roads the early pace is worth this after 20 seconds of racing, in the dry:

  | | Mako | Nobuhiko | Sudo | Sudo 2 | Kyoko | Evo V | Evo VI | Sakai | Atsuo | Ryosuke |
  | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
  | As it is | 28 m | 20 m | 21 m | 20 m | 24 m | 24 m | 21 m | 18 m | 7 m | -10 m |
  | With 13 seconds of racing | 91 m | 57 m | 64 m | 58 m | 70 m | 68 m | 68 m | 57 m | 22 m | -27 m |

  Whether Sega forgot the wait or chose 779 with it in mind, the program does not say (?). (`tools/start_drive.py`)
- There is room for 30 rivals, and code for following a second line. Neither is used.
- **Two directions nobody races in are broken.** The game never sends a rival uphill on Irohazaka or uphill on snowy Akina: no rival is at home there, and Bunta drives downhill everywhere
  except on Happogahara. Put him there and it shows:
  - Irohazaka uphill: both directions are entered as 512 points long, but the uphill line begins 45 points earlier and needs about 519 to the goal. He stops dead 74 metres
    before the goal and is set to the height of the start, 353 metres further down.
  - Snowy Akina uphill: the speeds are those of Irohazaka uphill, copied. They run out after point 519 of 771, and he crawls on at 20 km/h.
- Everywhere else the goal comes before the end of the line: 50 to 250 metres before it on the roads from A to B, within the last two points on the circuits.

## How sure is this?

Behaviour is proven byte for byte; see [../verify](../verify/README.md). It also holds on the real roads: 97 whole races with every rival on his home course, dry and wet, and Bunta everywhere, 1,277,413 updates
of both cars together with their collisions, no difference. Opponent names come from the game's own profile list.
"Difficulty" is named from how it is used, and is marked `(?)` in the code.
