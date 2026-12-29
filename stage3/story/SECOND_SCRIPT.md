# The unused script: the story of the second version

The program holds two English scripts for the talks with the rivals. The game shows one. The other (`0C36A600` to `0C378690`) belongs to a subtitle player that nothing starts
([panels/text.h](../panels/text.h)). It is **not a second translation of the same talks**. It is another story mode, and all signs point to Initial D Arcade Stage Ver. 2.

| | Shown | Unused |
| --- | ---: | ---: |
| Rivals | 31 | 26 |
| Lines of text | 7,736 | 3,373 |
| Lines in a first meeting, on average | 56 | 27 |

## How we know

- **26 rivals.** The cards of the second version had room for exactly 26 opponents, on six courses ([cards/old_formats.h](../cards/old_formats.h)). That comes from other code, which has nothing to do with the talks.
- **Its own numbers.** The conditions ask for rivals by the numbers of this list, not by today's. "You beat Danny" asks for number 9 and "you beat Kyle" for 21. Today 9 is Cole and 21 is Nobu.
- **Older courses only.** The talks name Myogi, Usui, Akagi, Akina and Irohazaka. Nothing is about Shomaru, snow, or Hawk's Evo V and VI races with their oil.
- **Other scenes.** Iggy's first talk is about a drive in the mountains here, and about his new turbo in the game. Of 2,881 lines with ten characters or more only 388 also occur in the game, and those are mostly phrases like "It's you, huh?".

**The program of Stage 2 holds the same script.** Of its 1,923 lines with ten letters or more 1,920 stand here word for word. Stage 2 does not show it either: it is an earlier draft of the talks that game shows, with about 30 places changed later.

## The rivals

Numbers of the unused script. Where the talks do not name the course, it says (?): then it follows from the neighbours.

| | Rival | Course | | | Rival | Course |
| ---: | --- | --- | --- | ---: | --- | --- |
| 0 | Iggy | Myogi | | 13 | Cole | Akina |
| 1 | Tak, in Iggy's Eight-Five | Myogi | | 14 | Aki | Akina |
| 2 | Shingo | Myogi | | 15 | Tak | Akina |
| 3 | Zack | Myogi | | 16 | Toru | Happogahara (?) |
| 4 | two otaku | Usui | | 17 | Dice | Happogahara (?) |
| 5 | Nobu | Usui (?) | | 18 | Smiley | Happogahara (?) |
| 6 | Simone and Maya | Usui | | 19 | Touch | Happogahara (?) |
| 7 | Sid | Akagi (?) | | 20 | Hawk | Irohazaka |
| 8 | Danny | Akagi | | 21 | Kyle | Irohazaka |
| 9 | Kylie | Akagi | | 22 | Caine | Irohazaka |
| 10 | K.T. | Akagi | | 23 | K.T., Project D | Irohazaka (?) |
| 11 | Ry | Akagi (?) | | 24 | Tak, Project D | Irohazaka |
| 12 | Kenji | Akina | | 25 | Bunta | |

Every rival has the same 24 places for talks as today ([screens.h](screens.h), `Talk`), and the same three of them are empty.

## What the third version added

- Twice as much to say, and new conditions. The old talks ask for car, tuning, wins, walls and jumps. Only today's also ask for: lost before, never raced, colour, tuning course, courses cleared, a blind attack, the oil.
- The friends who come along to Tak's last race were there already: `G`, with different lines for each.

## Mistakes in it

- **Danny and Kylie are swapped.** The table of names has Kylie at 8 and Danny at 9; the talks have Danny at 8 and Kylie at 9. The conditions agree with the names: K.T. asks for number 9 and says "you beat Danny". Each would have spoken under the other's name.
- Numbers above 30 get the talks of Iggy, although Bunta has some of his own.
- The second speaker at Sid's race has no name: 7 passages without a name plate, and one more in Kylie's. The second name for hers, K.T., stands at the other place of the swap.
- 24 lines use one sign for "..." that the alphabet of this player does not have.
- Some lines were never finished, such as Toru's introduction, where two sentences run into each other.

## Reading them

The texts are Sega's, so they are not copied here. `tools/talks.py` prints either script from your own copy of the program:

    python3 tools/talks.py <idas3_main_0C020000.bin> unused 20 0
    python3 tools/talks.py <idas3_main_0C020000.bin> shown 14 0
