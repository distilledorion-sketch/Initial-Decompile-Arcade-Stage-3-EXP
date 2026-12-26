# Coins, credits and "Continue?"

`credits.{h,cpp}`: paying, the three "Continue?" screens outside the story, and GAME OVER. The story asks on its win and lose screens
([../story/screens.cpp](../story/screens.cpp)), which use the same rules.

## Paying

The board's own software counts the coins; the game only asks "is there enough for this?" and takes the credits.

- **Three things are sold,** each with its own price: starting, continuing, and a new card. The operator sets the first two. A new card has a price of
  its own in the program, too, but the routine that applies the settings always makes it one credit.
- **Free play still counts.** Every sale goes into the operator's bookkeeping, paid or not.
- **Every coin is an event.** The game takes one event from a list of 16 in each update, plays the coin sound, tells the other cabinet, and
  restarts whatever clock is waiting for money.
- The number on the screen is in coins, rounded up, less the coins that do not make a whole credit yet.

## "Continue?"

| Step | What happens |
| --- | --- |
| The question | 14 seconds. Wheel to choose, accelerator or START to confirm. No answer means no |
| The answer | is shown for two thirds of a second |
| Waiting for coins | 14 seconds, and again 14 with every coin. After three seconds START runs the clock down, a second per press |

- Enough credits already in the machine are taken at once: "yes" does not wait.
- **A card bought in this session becomes an ordinary one** with the first continue.
- **Time attack without a card** forgets the name with every continue, so the next record asks for it again. (The screen that would ask can never appear,
  see [../time_attack](../time_attack/README.md).)
- **Two players:** the loser pays first and then waits for the champion. If the champion has gone meanwhile, a message says so for three seconds and the credit
  buys a game against the computer. A champion who has to pay does not wait for anybody.
- **The Bunta Challenge has a finished "Continue?" screen that is never shown.** Nothing found in the program creates it, and the list of scenes goes from the
  result straight to the card. Unlike the others it does not show your answer first.

## GAME OVER

Five seconds; START skips to the last half second. On linked cabinets both wait for each other first, then three seconds, and START does nothing.

## Left out

Pictures and the number displays, the test menu that sets the prices, and the board's own software. The original also waits for the graphics hardware after a
sale; the test puts a zero there. The plain text "Continue?" of `0C092E80` (ten seconds, steering chooses) belongs to a story scene nothing leads to.
`AContinueEC` (`0C16AFA0`) is a developers' menu for car and parts, not a continue screen.

`verify/credits_test` compares all of it. Two of the numbers cannot matter: any rounding between 0.988 and 1 gives the same number of coins for the settings
the test menu allows, and the two card flags are only looked at together here.

## The letters of GAME OVER

[letters.h](letters.h), [letters.cpp](letters.cpp): nine shapes fly in, one after the other from the left and from the right, each for a third of a second. After 36 updates everything stands still.
Compared in `verify/screen_updates_test.cpp` (400,000 updates).
