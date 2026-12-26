# Story

Every screen before and after a race, the endings and the advice for beginners are in [SCREENS.md](SCREENS.md). The Bunta Challenge has [its own folder](../bunta/README.md).

Who you race, where, for how many points, what they say, and what comes next.

| File | What it explains |
| --- | --- |
| [rivals.cpp](rivals.cpp) | The 31 opponents, weather, points, the Bunta Challenge, the order of scenes |
| [SECOND_SCRIPT.md](SECOND_SCRIPT.md) | The unused talks: the story of the second version |
| [script.cpp](script.cpp) | The language the dialogue is written in. The commands are listed in [script.h](script.h) |

## Worth knowing

- **It rains on a rematch.** The weather table has a value for the first race, one for after a defeat and one for after a win.
  For 28 of the 31 opponents it is dry until you have beaten them and wet afterwards. The other three are always wet.
- **The second win pays the most.** Every race pays 1,000 points for taking part. On top come, for example, 2,000 for the first
  win against Itsuki, 4,000 for the second and 1,000 for every later one. Bunta pays 10,000, 12,000 and 3,000.
- **The gap pays too:** 8 to 10 points a metre depending on the course, up to 1,000 on the first two courses and 1,500 elsewhere.
- **The last three opponents open one at a time.** Beat all 28 and Keisuke comes back, beat him and Takumi comes back, beat him
  and Bunta appears. After Bunta the list starts again at Itsuki.
- **Bunta Challenge:** level 5 and below is Takumi as he was at Akina, 6 to 10 the later Takumi, from 11 it is Bunta. A win pays
  3,000, 6,000 from level 5 and 12,000 from level 10. A defeat costs 1,000, 2,000 or 4,000 points, but never more than you have.
- **Dialogue reacts to a lot:** your car and its colour, tuning, who you have beaten or lost to, how often you jumped or touched
  the wall, a blind attack, hitting oil and then a wall, courses cleared, Bunta levels. Conditions only look at numbers already
  kept elsewhere, see [rules](../rules/README.md).

Drawing, sound and the text itself are not here. Scene names are the developers' own, from their debug messages.
