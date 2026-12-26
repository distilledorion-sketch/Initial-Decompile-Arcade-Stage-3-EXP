# Records and passwords

How a time gets into the cabinet's rankings (`ranking`, original `0C032160` and `0C032400`), and the passwords shown with a record (`password`, original
`0C0DDCE0` to `0C0DE9A0`). Compared in `verify/records_test.cpp`.

## Rankings

- Every course has separate tables for each direction, wet and dry: the ten best times, the best per car, and the best sections.
- **One entry per driver.** If your own older entry is ahead, the new time is not listed. If it is behind, it is removed.
- An equal time goes below the one that was there first.
- The all-course attack has separate tables with and without a card, and only the one with cards allows one entry per driver. The routine that fills its tables (`0C032400`) never runs: nothing calls it or holds its address,
  so the tables stay empty. No route into the mode was found either (?).

## Passwords

The card check screen shows a time attack record as 14 letters, one password per course variant (`0C10BC80`). There is also a form with 16; nothing in the program calls it or holds its address, and neither is the reading of either form called (that was the web page's job). The developer menu calls the screen
[Internet ranking](../startup/README.md): players typed them in on Sega's ranking page. (?) They hold everything needed to check the claim:

| 14 letters | 16 letters |
| --- | --- |
| Course, direction, wet or dry, car, two options (the card's gearbox as it is now, manual or automatic; day or night), time, driver number, check sum | Two small numbers, a value up to 16,777,215, driver number, check sum |

- The time is stored as the difference from the slowest time allowed, 212 seconds dry and 219 wet on the first course and so on, so it fits into 20 bits.
- Snowy Akina does not fit into three bits for the course. It borrows Happogahara by day, which cannot happen.
- **The driver's name is the key**, together with the driver number. Reading a password with another name gives nonsense, and the check sum catches that.
- The scrambling is 14 rounds of swapping bits between two halves, moving bits, mixing in the key, replacing bytes from a table, and turning. The letters are 12 kana (?), so
  each half becomes seven base-12 digits, shuffled at the end.
- One letter of the alphabet has two codes. Making a password treats them as the same letter, reading one does not. A name with that letter could be refused. (?)
