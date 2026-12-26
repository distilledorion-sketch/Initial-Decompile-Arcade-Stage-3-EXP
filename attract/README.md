# While nobody plays

`attract` (original `0C02CA00`) decides what the cabinet shows between games. Compared in `verify/attract_test.cpp`.

- **The round** goes through its list: warning, cleaning card, Sega logo, Rosso logo, caution, title, the film, title, petrol station, ranking. [SHOW.md](SHOW.md)
  describes the screens themselves.
- **After a race, the demo is replaced once** by that race: the caution screen is followed by title 3 instead of title 1.
- **Pull the gear lever down** during the film, a replay, the live pictures or the petrol station, and the ranking comes at once.
- **Starting** is possible from the Sega logo on. With coins, a paid credit starts the game by itself; in free play it takes the START button.
- **A coin** jumps straight to the second title.
- **Two cabinets:** they begin each round together at the Sega logo. While the other one loads or races, this one shows a title and then live pictures of that race.
- **The line at the bottom** takes turns, six seconds per reason: a race to join, closing soon, no new cards left. It goes dark for a third of a second in every three.
- **Closing time** is set by the operator, one for every day or one per weekday, and announced from 15 minutes before. Hours up to 6 in the morning belong to the
  evening before.

**Three small screens** are in files of their own:

- [first_screens.h](first_screens.h): **the notice "only for Japan"** comes if the board says it is Japanese, once after switching on. **The first title** waits until the next screen is loaded, and two linked
  cabinets wait there for each other, so that the film starts on both at the same time.
- [card_cleaning.h](card_cleaning.h): **the cleaning card** is asked for after 150 cards, or when somebody wants it. If the card has been through, the cabinet notes it and starts counting again.

**A mistake that can stop the cabinet.** When both have loaded, the master says "go" (`TL1G`). If in exactly the update in which "go" arrives somebody presses START on the other cabinet (or it goes on for another
reason), the first title takes two steps at once and lands in a step that does not exist. The original then stays in an endless loop at `0C083600`, until the watchdog resets the board (?). Read and run in the test, never seen on a
cabinet.

| What | Test | Largest run |
| --- | --- | --- |
| Notice, first title | `attract_first_screens_test` | 1,500,000 updates of each |
| Card cleaning | `screen_updates_test` | 400,000 updates |
| The other cabinet's race ([relay.h](relay.h), [SHOW.md](SHOW.md)) | `attract_relay_test` | 1,000,000 pictures |
| Smoke, marks and light of recorded scenes ([scenes.h](scenes.h), [SHOW.md](SHOW.md)) | `attract_scenes_test` | 250,000 scenes |
| The page of the petrol station ([station_page.h](station_page.h)) | `attract_station_page_test` | 1,000,000 pictures |

Only mentioned: a piece of the film is chosen by `0C0E5A20` and prepared by `0C0E5A40` (its course and up to six cars out of a list of three pieces); `0C0E56A0` moves a recorded scene on by one update; `0C046B40`, `0C046CC0` and `0C046CE0` are the
frame around the old demo, whose scene does everything; `0C035940` does nothing. `0C02D860` loads the pictures of the line at
the bottom again (credits, card error), which Sega logo, first title and rating notice ask for. When the show ends (`0C02D7A0`) there is a sound, unless a mark at `0C2EF22C` says no; nothing found sets it.

Left out: the credit and price display, which is all pictures and positions. Its sprites (`sprite/credit`) are single words, so the lines are put together:
INSERT COIN(S), INSERT n MORE COIN(S), n CREDITS TO START, PRESS START BUTTON; and in the corner FREE PLAY or CREDIT(S) with the number, and a fraction for coins that are not enough for a credit.
Pictures 0 and 1, the plate with Sega's address, are not shown here.
