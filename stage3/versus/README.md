# Two cabinets

| File | Covers |
| --- | --- |
| `linked_race.{h,cpp}` | A whole race of two cabinets: the order in which each one takes the decisions of `link` |
| `cable.{h,cpp}` | Messages, checksums, the greeting when both are switched on, commands, shared settings, noticing a lost cable |
| `session.{h,cpp}` | Who is the host, who takes part |
| `link.{h,cpp}` | The block of data each cabinet shows the other, and everything that depends on it during loading and in a race |
| `lobby.{h,cpp}` | The start of a game: is somebody there, and does the player challenge him |
| `versus.{h,cpp}` | Challenge, screens, streak, rematch |
| `opening.{h,cpp}` | The first moment of the screens for two, and when each of them lets go |
| `pages.{h,cpp}` | What you see of it: the other player's card, the two questions, the race that is coming, the waiting room |
| `break_in.{h,cpp}` | "A challenger has come": the three seconds in which a game in progress is taken off the screen |

Points are in `story/rivals.cpp` (`versus_points`), levels in `rules/experience.cpp`, the catch-up boost itself in `driving/driving.cpp`.

## How it works

There is no conversation. Each cabinet keeps a block of 720 bytes ([CabinetState](link.h)) that is sent to the other one over and over, and looks
at the last block that arrived. A damaged block is dropped, and the game goes on with the one before it. So a lost message costs one update, not
the race.

**Each cabinet drives its own car.** It sends the finished picture of that car, and the other cabinet draws it where it is told. Nobody corrects
the other one's driving, and each cabinet works out its own collisions.

**One cabinet is the host.** It decides what must be the same on both screens:

| Decided by the host | Decided by each cabinet for itself |
| --- | --- |
| The time limit and the race clock | Its own car |
| Who is in front, and by how much | Section times and checkpoints |
| Who has won | Running into the other car, as seen from its own side |
| Whether the boost is off | |
| Course, direction, weather | |

**On screen even your own car comes over the cable.** Each cabinet also gets its own messages back, and in a race of two it draws its own car from that copy (`0C4007EC`), not from
where the driving code has it. The rules use the copy as well: place on the course, check points, goal, who is in front. Only the driving and the collisions use the car as it really is.
So a close finish is judged from the host's picture, but in that picture *both* cars are a little late. What the guest can lose by it is only the difference between the two delays, not
the whole delay. How long a message takes is up to the network board, and these files do not show it. ([linked_race.cpp](linked_race.cpp), `take_linked_cars()`)

At the start the host counts as being in front until the cars are compared for the first time; in every other race the player starts as the one behind.

## Rules of the race between two players

- **The time extension counts for both** as soon as the first of the two crosses the line.
- **The race ends for both** when the first car reaches the goal. The loser gets a goal time as well, wherever his car is: the moment the winner's arrival becomes known to his cabinet.
- Time is up only when *both* cars have rolled to a stop, as seen over the cable, or five seconds after zero.
- Giving up by pressing START and VIEW together does not work against another player.
- **The boost for the car behind can be voted off.** On the loading screen, just as it fades out for the race (a quarter of a second), both players
  have to hold the brake down more than halfway. If only one does, the boost stays on. The loading screen does not tell you the result, but the title over the first pictures of the race does: if the boost is off, a sign flashes there
  ([panels/title](../panels/title.h)). The page with course and weather that comes before
  the loading screen takes its pictures from a file called `v3sV10boost`, and it explains the rule in words: the help for the car behind is on, and off if both hold the brake before the race. For the loading screen itself there are two more texts, and neither is seen: `model/loading/loadvs` (English) is never asked for, and `v3sV10loadwait` (Japanese) is loaded (`0C08AE80`), the camera is set up for it, and then nothing is drawn (`0C08B0E0` and what follows). `count_boost_votes()`

## Who becomes the host

The cabinet that wants a race becomes a candidate. If two want one at the same moment, the lower cabinet number wins. After 12 updates without
a better candidate it invites the other, and 60 updates after closing the list the session starts. The host chooses the course; the guest
looks at a screen about the opponent meanwhile.

## Challenger, champion, rematch

Every player on linked cabinets is asked whether he accepts challenges; the test menu can answer yes for everybody. Whoever starts a game while an
open player is at the other cabinet is shown his record and asked whether to challenge him. If two players start at the same moment, cabinet 0
is asked first; nobody waits longer than ten updates for a silent neighbour.

A challenge interrupts the other player's game, but only while its screen allows it (`challenge_accepted()`).

- The **winner stays** and goes back to his own game, open to the next challenge.
- The test menu sets how often he may win before he has to pay again: 0, 1, 3, 5, 10, 20, 30 times or for ever.
- The **loser** may pay for another race against the same winner, if the winner is still there. His streak goes back to zero.

## The moment of the challenge

[break_in.cpp](break_in.cpp) (original `0C16C860`, `0C16C940`, `0C16C980`, `0C16CBA0`). Compared in `versus_break_in_test`: 600,000 pictures, corner by corner.

- **The last picture of your game stays on the screen as one large texture** (`0C16C720`). A slanted edge crosses it in strips 41 pixels wide. Behind it the picture flickers and becomes a quarter darker, while the sign swings into place.
  Then the sign flashes once, and after three seconds the game is gone.
- **A slip:** the darkness of a strip is made with an "or" of bits where a maximum was meant. So every strip becomes bright again for a moment, three times, before it stays dark. It looks like flicker, and perhaps nobody noticed.

Only mentioned: `0C13B180` prepares three kinds of lettering for the waiting room which share one texture; `0C051860` writes "host is determined" and goes on to the next step; `0C02E5E0` says whether a second cabinet is there.

## While you wait

The guest waits while the host chooses the course. Behind the other player's card stands your own car, and you can play with it: **the accelerator brings it closer (slowly, 6 percent of
the way per second), the wheel turns it by up to a full turn, the lever tilts the camera, the brake hides the card, and VIEW CHANGE turns its three pages.**

The card shows his name, car, run, points, races won (a bar with 21 steps), level, and his best time for every course, direction and weather. Before the other cabinet knows its player,
there are question marks. Next to each time stands whether it was driven at night, and **from the fifth row on that mark is wrong**: the sender sorts the marks by the number of the course,
the page looks them up by its own rows. So Irohazaka shows Happogahara's mark, snowy Akina Irohazaka's, Happogahara Shomaru's, Shomaru Tsuchisaka's, and Tsuchisaka that of snowy Akina.

## How the screens open

- **The two questions about a challenge** last 15 seconds, or 3 if a setting of the test menu says so (bits 6 and 7 of the switches are 1).
- **"Continue?"**: the loser first waits for the winner's decision, the winner is asked at once. It is the only question after a race with a list
  instead of a dial.
- The waiting page draws a random number from 0 to 3 and keeps it. Nothing reads it.
- What the live pictures of the other cabinet's race need, 20 bytes per car, is copied out of its message by `0C06EF20`.

`versus_opening_test` compares all of it: 300,000 times eight screens, 2,400,000 comparisons.

## If something goes wrong

- No new block for 30 seconds: the network is started again.
- The cabinets compare a number when they are switched on: the word in which the board says which country it is made for (the warning screen reads the same one). If it differs, both show "Network Error!"
  and never get further.
- Cabinet 0's test menu decides the time limits, continues, streak limit and clock setting for both.

## Not here

The network board itself is in [hardware/network](../hardware/network.h). Not here: a small demo
program of the link library (`original_challenge_game_*.cpp`, with messages like "DEMO : START GAME RESULT") that seems to have been left in.
