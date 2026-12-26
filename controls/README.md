# Controls

What the arcade wheel does under your hands: `force_feedback`, original `0C15A440` and `0C15A5E0`. Compared in `verify/wheel_test.cpp`, also with
every steering option and test menu setting and all 35 cars. How the steering and pedal readings become inputs is in [driving](../driving/).

The wheel motor is told where to pull to, how hard, and how much to shake. In a race, 60 times a second:

| What you feel | What causes it |
| --- | --- |
| The wheel pulls back to the middle | The number sent to the motor grows with the angle of the wheel, two and a half times as fast (see below) |
| **It goes light in a slide** | The pull falls with slip, and the strength with the square of the grip left. At half slip a quarter of the strength is left. This is the arcade's cue for catching a drift |
| Heavier under braking, lighter under power | The range shrinks by up to 90 percent as the front of the car lifts |
| A pull to one side in a corner | The difference between the two front suspensions |
| Lighter in the rain, on snow, on oil | Range divided by 1.5, 2 and 4. Strength halved on snow and quartered on oil |
| A jerk at a wall | The deeper the contact, the bigger, to one side for a hit on the right, to the other for a hit on the left |
| Shaking | Walls most of all, then the other car, the strips painted across the road (surface code 20, not in snow), Akina's gutters, and each gear change |
| Firm wheel after the goal | Strength is fixed at 90 of 120 once the controls are taken away |

- The first four seconds after the wheel is switched on are limited, so it never snaps round.
- Each car has its own range, 88 to 99: the Cappuccino is lightest, the RX-8 heaviest. The player's steering option (on the card) and the
  operator's setting in the test menu both widen or narrow it and scale the strength.
- Outside a race the number is simply where the wheel stands, but never more than 48 steps from the middle (`hold_wheel`).

**What the number means to the motor is not in the program.** Turning the wheel to the right makes it bigger, in a race and outside. If it were a place to go to, the motor would drag the wheel ever further out in a race. So it must be a force
that pushes back: a bigger number turns the wheel to the left (?). Then everything fits: the wheel comes back to the middle, a corner straightens it, and a wall on the right pushes it to the left, away from the wall. To be sure, somebody has to
send a number to a real motor.
- Two more shakes, for surface code 1 and for all gutters, are worked out and then multiplied by zero. Someone switched them off that way.

## The endurance test

[endurance.h](endurance.h): with one setting of the test menu the wheel is exercised beside the game, round and round in 34 seconds: 24 seconds from one side to the other every two seconds, ten seconds of shaking in the
middle, a short rest. Compared step by step in `verify/screen_updates_test.cpp`. The card reader's half is in [../hardware](../hardware/README.md).
