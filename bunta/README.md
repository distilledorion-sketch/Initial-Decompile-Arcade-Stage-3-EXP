# Bunta Challenge

Eight courses, always at night, each with its own level from 0 to 15. You need a card and 4,000 points to enter.

| Question | Where |
| --- | --- |
| Choosing a course, what Bunta says | [bunta.cpp](bunta.cpp) |
| Who waits at which level, points won and lost, the order of the screens | [../story/rivals.cpp](../story/rivals.cpp) |
| How fast he drives | `opponent_strength` in [../rival/rival.cpp](../rival/rival.cpp) |
| The level going up | `raise_bunta_level` in [../rules/finish.cpp](../rules/finish.cpp) |
| The 4,000 points | `update_mode_menu` in [../story/selection.cpp](../story/selection.cpp) |

## Worth knowing

- **Levels only go up.** A win raises the course's level by one, a defeat leaves it. After a win at 15 it stays at 15.
- **Who you race:** Takumi up to level 5, the later Takumi from 6 to 10, Bunta himself from 11.
- **How much harder?** He follows his line at a speed between two values per course, in 15 even steps. From level 0 to 15 that adds:

  | Myogi | Usui | Akagi | Akina | Happogahara | Irohazaka | Shomaru | Tsuchisaka | Snowy Akina |
  | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
  | 3.4% | 6.4% | 10.7% | 8.5% | 11.9% | 12.6% | 9.3% | 10.1% | 13.2% |

- **Snowy Akina** takes the place of Akina once Akina is above level 10. It uses Akina's level. (What Bunta says checks "above 10" once more; with the menu's choice that is always so.)
- **Bunta has 48 talks**, one per level before the race, after your win and after your defeat.
- **An original bug:** after a defeat on snowy Akina, the game looks up the ninth entry of a list of eight levels. It finds an unused word, so Bunta
  talks as if you were at level 0.
- The result costs or pays points by level; see [the story notes](../story/README.md).

The developers left a menu to set any course, level, car and scene for tests. It is not included here.

## Verification

`bunta_challenge_test` plays the course menu with random input until it closes, then compares the choice of the talks and the end of the last screen.
