# Techniques, measured

What driving techniques do in the verified handling code. Two tools in `../verify` produced this:

- `technique_lab` plays fixed inputs and prints how far the car's path turned and what speed was left.
- `technique_search` tries hundreds of thousands of input sequences through a corner and keeps the fastest.

Both use a flat, made-up road and hold the game's one random element still. The numbers show how techniques compare. They are
not lap times, and whether players already know a technique cannot be read from the code.

## One bend: AE86, Akina handling, 110 km/h in fourth, half lock, 1.25 seconds

| | Path turned | Speed left |
| --- | ---: | ---: |
| Straight on, full throttle | 0 | 117.7 |
| Steering only, full throttle | 49.7 | 117.7 |
| Lift off for 20 updates | 55.4 | 112.6 |
| Brake for 20 updates, off throttle | 73.1 | 105.5 |
| Brake for 20 updates, throttle held | 73.3 | 110.9 |
| Eraser (up, then down) 3 updates after turning in | 76.7 | 117.5 |
| Three quick downshifts | 78.3 | 77.9 |

## Why

- **A downshift press is worth 45 updates of full braking** in turn-in. The code looks at the button, not at the gear.
- **The store has a limit** (`turn_in_limit` x speed). One eraser fills it on an AE86, so a second straight after adds nothing.
- **Turn-in is earned in proportion to how fast the car is already turning.** Pressed before turning, it earns nothing.
- **Steering and turn-in share one 30 degree limit.** At full lock an eraser adds nothing.
- **Sliding costs no speed.** Drag comes from brakes, air, walls and the end of the race, never from slip.
- **Path follows nose hardest at 45 degrees of slide.** See `turn_travel()`.
- **Brakes weaken towards top speed, their turn-in does not.**

## Left-right bends: leftover rotation

The store keeps its direction. After an eraser in the first bend the car resists the second one. Another downshift, just after
the wheel has gone the other way, flips the store. Turn achieved in the second bend after one second:

| | AE86 | Car 17 |
| --- | ---: | ---: |
| No eraser | 43.5 | 30.6 |
| Eraser in the first bend only | 13.0 | 13.0 |
| ...and another 4 updates into the second | 34.4 | 20.6 |
| ...and another 8 updates into the second | 32.1 | 26.9 |
| Eraser in the second bend only | 52.0 | 40.2 |

## What the search prefers

Hairpin of 175 degrees, radius 11 m, 8 m wide, entered at 140 km/h. Best time over two seeds or more:

| Rule | AE86 | GT-R R32 |
| --- | ---: | ---: |
| Anything a cabinet allows | 6.08 s | 6.32 s |
| No shifting | 6.11 s | |
| No brakes | 6.18 s | |
| Brakes only with the wheel straight | 6.17 s | 6.39 s |
| Never more than 25 degrees of slide | 7.88 s | 7.44 s |

The best runs look alike: swing wide, turn in about 25 m early, brake only once the car is already rotating, slide at 45 to 55
degrees with full lock and full throttle from before the apex, then one short flick the other way to stop the rotation.
A random search gives a good answer, not a proven best one.

## Blind attack

Not a handling technique, but the game knows it. At night, hold START for a second to switch the headlights off. If you are then
more than 5 m behind, get past and pull 5 m clear without switching them on again, and win, the game sets a flag that rival
dialogue checks. Between two cabinets, a driver behind you with the lights off also disappears from your progress bar.
Takumi uses it against you in your second race with him.
Code: [lights.cpp](../rules/lights.cpp) and `watch_blind_attack()` in [display.cpp](../rules/display.cpp).
