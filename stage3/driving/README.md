# Driving

What happens to the player's car, 60 times a second. Start with `update_driving()` at the bottom of
[driving.cpp](driving.cpp): it is the whole update as a list of steps, and each step is a short function above it.

| File | Contents |
| --- | --- |
| [driving.cpp](driving.cpp) | The update itself |
| [start.cpp](start.cpp) | The first moment of a race: what the driving code is told, what it starts from, and twelve tuning knobs nothing reads any more |
| [car_snapshot.h](car_snapshot.h) | The copy of a car that drawing, cameras and sound read |
| [car_state.h](car_state.h) | Every field of the car, the engine and the working values, at their original memory positions |
| [driving.h](driving.h) | Settings, inputs and the per-car tuning tables |
| [game_math.h](game_math.h) | The game's own sine, cosine, angle and vector helpers |

## How the car drives

**The nose and the car go different ways.** `facing` is where the nose points and `travel` is where the car moves. Steering
turns the nose; travel then swings round to follow. The angle between them is the drift. There is no tyre model beyond this.

**Steering is a bicycle model.** Turn rate is wheel angle x speed / wheelbase, using each car's real axle distances (2.44 m for
the AE86). It is then cut heavily with speed: at top speed about 1% is left.

**Weight transfer is a store of extra steering.** Braking, lifting off, changing down, or flicking the car from one side to the
other each add to `pending_turn_in`, in proportion to how fast the car is already turning. A limited amount moves into
`extra_turn_in` each update, where it fades by 1/55 per update. So it sharpens a turn but cannot start one, and it arrives late.

**This is where cars differ.** On Akina, course row 3 of the tables:

| | AE86 Trueno | RX-7 FD3S | Evo VII | Integra | GT-R R32 |
| --- | ---: | ---: | ---: | ---: | ---: |
| Turn-in from braking (`weight_transfer`) | 795 | 668 | 572 | 283 | 159 |
| Turn-in from lifting off (`lift_off`) | 75 | 71 | 41 | 10.5 | 37.5 |
| Turn-in from a flick (`flick`) | 175 | 173 | 184 | 21 | 122.5 |
| Extra grip in the gutter (`gutter`) | 1.5 | 1.5 | 1.4 | 1.4 | 1.2 |

Four-wheel-drive cars also get only half the lift-off effect, plus a small constant share that needs no lift at all.

**The engine drags the car along, not the other way round.** The accelerator sets a target rpm. The engine climbs towards it
at a rate set by the gear, twice as fast inside the power band. Speed is then pulled half way to what those revs mean.

## Things you might not expect

- Pressing "shift down" adds turn-in even with an automatic gearbox, where it also holds a lower gear for one second.
- The gutter only works on Akina, and only with the wheels on the inside of the bend in it. With the outer wheels in it nothing happens. It turns the car 1 to 5 degrees further in three seconds, which puts it 2 to 8 metres elsewhere (all 35 cars, 80 and
  140 km/h, a steady bend; `tools/swap_drive.py`).
- Oil cuts grip by 60%, but only under one point: the wheel at the tail on the inside of the bend. That holds except in the rain or against opponents 24, 25 and 31 (Kyoko, Ryosuke in his second race, Bunta), where it does nothing. There is one patch in the whole game, in a hairpin of Tsuchisaka ([scenery](../scenery/README.md)).
- Against another player, the car behind gets up to 30 km/h more top speed, and wall scrapes stop costing it anything.
- Turn-in from weight transfer has a little luck in it: it is added on updates picked by a counter that advances by a random
  0 to 3 every time.
- Scraping a wall costs speed at once, then again slowly from a store that drains by 1/700 per update.
- The game searches only 128 points of the racing line, so a hairpin that doubles back cannot confuse it.
- Tyre marks and smoke use the previous update's speed and slip; pedal-driven turn-in is also one update late.
- Two effects were switched off by multiplying them by zero: one on grip, one on the tachometer.

## How sure is this?

**Behaviour: proven.** The original machine code and this code were run on the same memory and compared byte by byte, with
all the original's helper routines running too. See [../verify](../verify/README.md) for the numbers and how to repeat it.

**Names: evidence, not certainty.** Units and roles follow from use. For example, speed is multiplied by 3.6 for the speedometer,
800 is the idle floor, and the layout table reads 1 for exactly the front-drive cars. Names marked `(?)` are guesses, and
`unknown_*` fields are deliberately unnamed. The original names are not known.

**Limits.** The comparison covers finite inputs and gears the car really has. The original re-reads some values from memory
several times; this code reads them once, which is the same unless something else changes them mid-update. Two CPU
instructions (FIPR and FSRRA) are approximate on real hardware, and both sides used the exact result instead.
