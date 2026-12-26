# Cards and saves

| File | What it explains |
| --- | --- |
| [player_data.h](player_data.h) | Everything the game remembers about a player while the card is in the machine |
| [card.h](card.h), [card.cpp](card.cpp) | The 195 bytes on the card, field by field, and reading them back |
| [course_times.cpp](course_times.cpp) | How 36 best times with their section times fit into 144 bytes |
| [tracks.h](tracks.h), [tracks.cpp](tracks.cpp) | The magnetic stripe and the scrambling |
| [old_cards.h](old_cards.h), [old_cards.cpp](old_cards.cpp) | Cards from the first two versions of the game |
| [old_formats.h](old_formats.h) | Everything those older cards held, field by field. Only for reading: this version cannot make them |
| [session.h](session.h), [session.cpp](session.cpp) | Asking for a card, reading, replacing and returning it; retries and error messages |
| [counter.h](counter.h), [counter.cpp](counter.cpp) | The screens for buying, replacing and checking a card, the empty card box, the cleaning card |
| [printing.h](printing.h), [printing.cpp](printing.cpp) | What is printed on the front, and the stars |
| [name_entry.h](name_entry.h), [name_entry.cpp](name_entry.cpp) | Entering the driver's name, and what happens to forbidden ones |
| [cabinet.h](cabinet.h), [cabinet.cpp](cabinet.cpp) | What the cabinet itself keeps: rankings, bookkeeping, repair of damaged data |

A debugging routine that prints every field by name was left in the game. Field names in quotes in `card.h` come from there, for example
"useNum", "conqPrt" or "b_lv_uh". Other names are ours.

## What a player may want to know

- **51 games per card.** The count goes down when the card is read. At zero a new card has to be bought. The old one is saved once more as
  replaced, crossed out and returned, and everything goes on to the new card. A replaced card is refused from then on. Without a new card the
  game can still be played, but nothing is saved.
- **Only eight courses keep their section times.** The card has room for 36 best times, but for section times of only the eight course
  variants driven last. A ninth pushes out the oldest. The best times themselves are safe.
- **Section times come back slightly changed.** They are packed as a difference from a typical run. If you hold the cabinet's record with that time,
  the cabinet puts the exact ones back.
- **The card forgets how often you lost to a rival.** It keeps only: not met, lost, beaten once, beaten more than once. During play the number
  of losses makes a rival slower (see `rival/`), so that help starts again at one loss every time the card is read.
- **The story starts over when a card is read**, not at the end of a race: with all courses cleared and Bunta raced, every rival is
  unbeaten again and the round goes up by one, up to seven. The two extra races stay open.
- **Cards of earlier versions** pass on the name, car, colour, gearbox, points, tuning course and player number, and their remaining games on top of
  the 51. Fitted parts, times, the story and the record against other players are lost, although the second version's card has them.
- **Times without a card are not kept.** The cabinet has a separate ranking for them, which is gone after the power is switched off.
- **Forbidden names.** 293 names are not accepted, written in katakana, hiragana or Latin letters. Such a driver is called SEGA instead, and the
  card carries a flag for good that the original calls "ero". Only complete names are compared, so one more letter gets past the list. We found
  nothing that uses the flag. No name at all also becomes SEGA.
- **If saving fails**, the machine tries again up to five times by itself before it asks. The first retry waits a second; the others do not, because
  the clock is not set back.
- **Stars** on the card are the career progress, 0 to 30, printed one, two or four at a time.

## The card

The stripe holds 207 bytes: a key (4), scrambled data (134), the game's name `SEGABHR3` (8) and more scrambled data (61). The older versions
wrote `SEGABFF7` and `SEGABFS0`. A card with another name is "cannot be used".

The scrambling mixes the data with random numbers. The key stands in front of the data and only half of its bits count, so it hides the data but
does not protect it: there is no checksum over the contents and no limit on what is believed when a card is read. The game also trusts whatever
car or level number it finds.

## The two older cards

The third version still contains the routines that wrote the cards of the first two (`0C164B80`, `0C165E20` with `0C1666A0`), and one that reads the times of the second (`0C166BA0`). Nothing calls them any more. They tell
what was on such a card ([old_formats.h](old_formats.h)):

| | First version, BFF7 | Second version, BFS0 | Now |
| --- | --- | --- | --- |
| Best times | 8, and one for all courses in a row, as plain numbers | 24, packed to 19 bits, and two for all courses | 36 |
| Section times | of all eight | of the eight driven last | of the eight driven last |
| Opponents | 18: beaten, lost against | 26, with four states | 31 |
| Races against other players | won, lost, level | won, lost, level, a row of victories | the same |
| Bunta | | four courses | eight courses |
| Room left | 14 bytes | 41 bits | |

- **A time of 2:57.38 or more did not fit** on a card of the second version: 19 bits are 87.38 seconds, counted from 1:30. It came back too short.
- Fields the makers added late are at the very end of the second card: one more bit each for games left, engine and round.
- The leftover routines count nine courses where the old game had six, so they could not even handle a real old card.
- `0C165C20`, `0C165C60` and `0C165940` turn name, car and letters of a first card into today's; `0C1659E0` clears its parts; `0C165CE0` and `0C168280` fill the tables for the packed times. `old_cards.h` has what the game really uses.

`cards_old_formats_test` writes 200,000 made-up players with the original routines and compares every bit.

## The cabinet

The memory with a battery takes 16,116 bytes, and what is worth keeping would be 60,960. A mask leaves out every bit that is always the same, which
brings it down to 15,957. Everything is stored twice with a checksum; if one copy is damaged, the other replaces it when the power comes on. If
both are, the rankings and the test mode settings go back to their defaults.

The bookkeeping counts games by kind, opponent, course, car, gearbox and length. After 150 cards the machine asks for its cleaning card, once per
power-on.

## Oddities of the original

- Making the stripe copies eight bytes too many, into the buffer for first-version cards. That buffer is not in use then.
- Tables for rankings over all courses in a row still exist, but nothing fills or saves them. Nor does anything call the routines that write
  cards in the two older formats.
- After replacing an older card, the flag for a blank card is not cleared (`replace_old_version`). Unless another routine does that, the front is
  printed again at the end of the game.
- Course names count as printed even if the printer then turns out not to be ready.
- The checksum looks like the usual 16-bit CRC but adds where that one uses exclusive or.

## Left out

The serial protocol of the card reader and its test screens are in [hardware](../hardware/README.md). Not here: the positions of the pictures on the screens for buying and checking a card, the display of the name entry, and the routines that make sample cards for testing. The writers for the two old card formats are
only described (`old_formats.h`).

Times written as digits, for sample cards of the developers: [time_digits.h](time_digits.h) (compared in `screen_updates_test`). `0C032B40` counts another card for the cleaning, `0C032BC0` saves the ten bytes that say
which program wrote the memory, `0C134520` reads how often the player has lost against an opponent (the lower half of his byte, up to 15).

Small parts: `0C1AC280` sets the reader of bits to the beginning of the times on a card (`course_times.cpp`), `0C1773A0` counts the bits in front of a place in the cabinet's memory (`cabinet.cpp`), and `0C0B0920` gives four
numbers about the card reader to whoever asks: the reader's status, where the card is, its fault and its last answer (0 to 3 in that order; the names are those of hardware/card_reader.h).
