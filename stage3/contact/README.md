# Contact

What holds the player's car to the road and inside the walls. Start with `update_contact()` at the bottom of
[contact.cpp](contact.cpp).

- **There are no springs and no weight.** Each wheel looks straight down for the road. The car's height, pitch and roll are
  whatever fits the four heights it finds. Pitch is limited to 16 degrees and roll to 4.
- **Jumps are a change of rule.** Normally a wheel may look one metre down, and the car can drop that far in one update, so it
  never leaves the ground. Surface code 28 cuts the reach to 14 cm for up to 55 updates. That is all a jump is.
- **Landing** adds a bounce to the front suspension that dies out in 20 updates.
- **Suspension is for show.** It moves with acceleration and braking. Bumps count for 1/100,000 of their height.
- **Walls** are found by drawing a line from the car's centre to each corner of the body. Each corner that is through pushes
  the car back by its own depth at the next update. After leaving a wall the push fades to 44% each update.
- **One scrape is one hit.** A corner has to come free before the wall counts again.
- **In the air the car cannot brake.** With points 0 and 1 both up, the driving code throws away all drag, brakes included.

## Front and rear are swapped on the road

**The game looks for the road under the front wheels at the back of the car, and the other way round.** The points 0 and 1 are the steered pair, and they get the distances of the front axle. But they are placed at +z, while the car drives
towards -z. The drawn car is turned by half a turn first; the contact code leaves that out, for the player (`0C158200`) and for the rival (`0C15B0A0`). Left and right are swapped with it: point 0 is meant to be at the front left and is at the
rear right. This was run in the original code with the AE86, in five directions: points 0 and 1 are 1.30 metres behind the centre, 2 and 3 are 1.14 in front of it, whichever way the car moves off (`tools/front_and_rear.cpp`).

What comes of it:

- The body stands right, because pitch and roll use the points where they really are.
- **On a plain road the handling does not change at all.** Grip and slide come from the steering, the nose and the direction of travel; the way the points move only decides how the wheels are drawn rolling. Driven twice with the same inputs, once as it is and once with
  the points where they belong, the car took exactly the same way: 0 metres apart after 20 seconds, for all 35 cars, dry, wet and on snow, up to 160 km/h, in long bends, slaloms, drifts and with random inputs (`tools/swap_drive.py`). Only the needle of the rev
  counter differs, by up to 480 rpm for a moment.
- **It decides which side the gutter works on.** The code asks for one side of the car, chosen by the direction of the bend. As the points lie, that is the inner side, and hooking the inner wheels into the gutter is what helps. With the points put right the same
  code would ask for the outer side, and the gutter run would be gone. Whether Sega saw the wrong side and chose the other index, or never noticed, the program does not say.
- Oil works the same way: the wheel at the tail on the inner side counts. With the points put right it would be the one at the nose on the outer side; the car would end up to 2.5 metres elsewhere after ten metres of oil.
- Over an edge, the game lets go of drag and brakes when the tail is in the air, not the nose. On a made-up step that changed how far the car rolled by one to three metres.
- **On the real roads it is the same picture.** All 35 cars were driven along the opponent's line over the 18 real courses (`tools/swap_drive.py` with a disc). Every 3 seconds a car with the points put right started from the same state with the same inputs.
  Of 61,581 such stretches 22,208 ended exactly alike. In every other one the first difference came at a wall, in the gutter, on the oil or at the jump; never on plain road.

  | First difference | Stretches | On average | At most |
  | --- | ---: | ---: | ---: |
  | Gutter, only Akina | 2,056 | 1.2 m | 6.5 m |
  | Oil, Tsuchisaka | 10 | 0.5 m | 1.3 m |
  | Jump, Irohazaka downhill | 75 | 0.1 m | 0.3 m |
  | Walls: nose and tail are not equally long and wide | 37,232 | 0.1 m | 19 m, after a hit that ends differently |

  Over a whole run on Akina the simple driver of this test was between half a second slower and 0.8 seconds faster with the swap than without, 0.1 on average. He does not aim for the gutter as a player would. Uphill on Irohazaka he often got stuck in the hairpins, so those numbers count for less.
- The same drives were a test of the whole player's half: Sega's routine `0C157AE0` and the readable code agreed bit for bit in all 1,489,238 updates on the real roads.
- Whatever asks for "the front wheels on the road" gets the tail: the shaking on the strips across the road, the shaking cup of water, "both front wheels in the air", the bounce after a jump.
- The drawn wheels move up and down by the value of the point diagonally opposite.
- **Somebody at Sega knew.** The dust of Tsuchisaka asks for the surface under `3 - wheel`, which is exactly the opposite corner. The leaves turn the car by another half turn before they ask where a wheel is. Both come out where they should.

The steering loses 20% of its effect during a jump; that part is in [driving](../driving/README.md).
