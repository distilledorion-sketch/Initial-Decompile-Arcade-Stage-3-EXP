# Sound

What the engine and the tyres sound like, and why. Compared in `verify/engine_sound_test.cpp` and `verify/tyre_sound_test.cpp`.

| File | What it does | Original |
| --- | --- | --- |
| `engine_sound` | The engine loops, turbo, blow-off valve and misfiring, and which cars have which | `0C0C4360`, `0C0C3B60`, `0C0C3C60`, `0C067A00` |
| `tyre_sound` | The squeal | `0C142120` |

## The engine

- **Two loops play at once.** One follows the revs. The other gets louder with the accelerator. Curves per engine say how pitch and loudness
  follow; the curves themselves are game data and not included.
- **The rev scale** starts at 800 rpm and is full 400 rpm before the red line.
- **A gear change up** drops both loops and lets them come back within a third of a second. **A change down** lifts them for a sixth of a second.
  The higher the gear, the stronger both effects.
- **Lifting off** fades the first loop and brings the second one up over half a second: engine braking. Getting back on the accelerator gives a
  short dip, longer after a full lift.
- **Honda engines jump in pitch** when the revs pass 60 percent of the scale: both Civics, the Integra and the S2000 change cams there.
- **The turbo** follows the pedal by one percent per update, so it needs 1.7 seconds to build up, and drops up to three times as fast.
- **The blow-off valve** opens when you lift from above 90 percent, or shift up with more than 80 percent. The car needs a turbo and either a
  sports muffler or a tuned engine. It stays quiet once the race has taken the controls away.
- **The misfiring system** belongs to the Evo III with the muffler and the extra part of its tuning list. Five updates after lifting off above
  half revs it plays one of three patterns of pops, 16 updates long, instead of the valve.
- **Cars without a turbo can get one by tuning:** the Trueno and Levin AE86 on tuning course D, the Levin on course A (going by the comics, Wataru's
  supercharger (?)), the AE85 and the Integra on course A.
- **The Trueno has a second engine sound** for the racing engine: tuning course A to C with engine level 5 or more.
- **An odd line in the original:** after sending the turbo's pitch it remembers the loudness in its place. The pitch is therefore sent again on
  almost every update. Nobody can hear that.

## The tyres

- One of two recordings per surface plays, picked at random: dry, wet, snow. It restarts every 3.3 seconds.
- Loudness follows slip and is full from a slip of 0.5. Below 0.33 (0.3 on snow) no squeal starts.
- The squeal is meant to die away over half a second after the last request. It cannot: the loudness is worked out afresh on every update, so it
  only ever loses the first thirtieth. What really ends the sound is the slip falling to almost nothing.

## Left out

Loading the recordings, the sound chip's driver, the music player and the test screens: they say nothing about the game.

Only mentioned: `0C0C4200` tells the four channels of the car sounds to stop (command `A6`). `0C1427E0` calls it to silence the cars, and the Sound Test when it ends.
