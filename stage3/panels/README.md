# Panels: what is on the screen, when, and how it moves

The flat part of every menu and panel: results, garage, talks, questions, card, rankings, password and lesson. The decisions behind them are in `story`, `cards`, `credits`, `records` and `time_attack`;
the three-dimensional menus are in [panels3d](../panels3d/README.md) and the race display is in [display](../display/README.md).

Start with two short headers, the rest builds on them:

- [pictures.h](pictures.h): sheets of numbered pictures, places in units of 100 pixels from the middle, and why `z` only decides the order.
- [numbers.h](numbers.h): how every number and time is put together from digits.
- [text.h](text.h): the two kinds of lettering, their character sets and spacing.

| Screen | Original class | Explained in | Original code |
| --- | --- | --- | --- |
| Times and points after a race, with the flying sign for a dress-up part | `iResult2D...` | [results](results.h) | `0C0EC1A0` to `0C0EF240` |
| New tuning step, new engine level, dress-up part for sale | `iPartsEquip`, `iMaintenance`, `iWheelEquip` | [parts](parts.h) | `0C116360`, `0C1170C0`, `0C118100` |
| A rival talks: pictures, text speed, name sign, rain and snow | `iRivalScene`, `iTalkObj`, `iFontTalk`, `iRivalMove` | [talk](talk.h) | `0C0F69E0`, `0C0F4D20`, `0C0FAD60`, `0C0FB0C0` |
| Which face, view and friend a talk loads, and changing from one talk to the next | `iRivalMove` | [talk_files](talk_files.h) | `0C0F8780`, `0C0F8B00`, `0C0F9A00`, `0C0FA5E0` |
| "Continue?", "how about a rematch?", "accept your opponent's challenge?" | `iRivalWon`, `iRivalLost`, `AContinueTA` | [questions](questions.h) | `0C0F0C00`, `0C0F0F20`, `0C0F1BC0`, `0C0F1EC0`, `0C080DA0` |
| Buying and replacing a card, the card reader's screens | `iSelCardBuy`, `iSelCardRenew`, `iSelCardSucceed` | [card](card.h) | `0C102F40`, `0C105560`, `0C108060` |
| The eight pages about what is on a card | `iSelCardCheck` | [card](card.h) | `0C10CE60`, `0C10D080` to `0C10DD00` |
| Signs, clock and credits in the menus | `iSelMaker`, `iSelGameMode`, `iSelOptCrs` | [menus](menus.h) | `0C12CFA0`, `0C1261C0`, `0C12BA00` |
| The password for the ranking page | `iSelPassword` | [password](password.h) | `0C130980` |
| Top ten, and the best time of every car | `d3yRanking` | [rankings](rankings.h) | `0C1BDA20`, `0C1BDC00`, `0C1BDE80` |
| The lesson after a time attack: table, map, and the line you drove | `HLecture` | [lesson](lesson.h) | `0C18E160`, `0C18F3C0`, `0C18DBC0` |
| The numbers in the lesson's table, its arrow, its three lines of advice, and how the page comes and goes | `HLecture` | [lesson_table](lesson_table.h) | `0C190500`, `0C18BBE0` to `0C18C940`, `0C18D880`, `0C18FA00`, `0C18FB80` |
| The title over the first pictures of a race: names, course, weather, and both players' numbers against another cabinet | `iStart2D...`, `iCrsNameObj` | [title](title.h) | `0C14B700` to `0C14D900`, `0C0DA440`, `0C0DA700` |
| Both kinds of picture sheet from the inside, and numbers made of sprites | `iSprPol`, `iSprSpr`, `iSprNum`, `iSprTime` | [sprites](sprites.h) | `0C143F40` to `0C145EC0`, `0C0DACA0` to `0C0DB6C0` |

The names of the classes are the original's. The names of single pictures are ours. They were first taken from the condition under which a picture is shown, and on 2026-12-25 held against the pictures themselves (export disc, GDS-0033). A few pictures are still in Japanese there.

## Worth knowing

- **Hold VIEW CHANGE and the rivals talk seven times as fast.** START ends the talk.
- **The total blinks when there are enough points for the next tuning step**, lit for a third of a second out of every half.
- **The sign for a dress-up part flies past twice.** The first time it crosses the screen in a third of a second, the second time it stops in the middle and flashes once a second.
- **The card shows a win rate in steps of 5%** as a gauge with 21 pictures, next to the exact number. Won and lost races stop at 9,999.
- **Every best time on the card has its own password**, 34 in all: nine courses in two directions, dry and wet, except that snowy Akina is never dry.
- **If the card is not taken out, the machine starts to beep** after five seconds, three times a second.
- **In the lesson your line always takes three quarters of a second.** However long you took, it is drawn in about 45 steps. The marks for walls and gutters appear when the line gets to them.
  The smallest bend gets the thickest line.
- **A new row of the ranking starts orange** and turns white on its way in.

- **The title against another cabinet shows both players' records:** races, wins, and the share of wins in tenths of a percent. If both have voted off the boost for the car behind, a sign flashes there twice a
  second; it is the only place where the result of that vote can be seen.
- **In a race most opponents' names are puns.** The list at `0C33B684` twists 23 of 31 into four Chinese characters that sound right, as motorcycle gangs do: Ryosuke is 鷹兄涼助 (with "elder brother" in it), Keisuke 高弟啓介 ("younger brother"),
  Bunta 親父文太 ("old man Bunta"), the two from Tokyo 塔狂化羅 ("tokyo kara", from Tokyo), the driver of the Evo V 枝母碁埜漢 ("evo go no otoko", the man with the Evo V). Takumi, 藤原拓海, is written as usual. **Two linked players without a name** are 徒隷野壱 and 霊微員弐 (`0C33B890`):
  "toreno 1" and "rebin 2", Trueno and Levin. (Read from the codes of the characters; the letters themselves were not looked at.)
- **A sheet of flat models hides its depth.** A picture that stands farther away is made larger by exactly as much as it would look smaller (`size_at_depth`), so the depth only decides what covers what.
- **A sprite's digit is one picture with ten textures**, which lie one after the other. The number 7 is "the texture of 0, plus 7".

## Which pictures belong to an opponent

[talk_files.h](talk_files.h) makes the names of the files.

- **Every opponent has one set of faces:** `/driveA/model/rival/r_NAME/rival_NAME_`. The special Bunta of the Bunta Challenge has his own, `r_bunta_challenge`.
- **The view behind them belongs to the course**, not to the opponent: `rival_bg/bgCC/rival_bgCC` and two letters, `d` or `n` for day or night, `f` or `r` for dry or wet. Akina in the snow has only one, `bg08`.
- **A friend sits beside Takumi in his second race.** A lot with seven tickets decides who (`rf00` to `rf06`; ticket 5 is "nobody"). The lot is drawn for every opponent, but only there is it
  shown. The scripts can ask who it is (condition `G`).
- **Five opponents need a second set of colours** (`0C191A40`): Itsuki, Nakazato, Nobuhiko, Kenta and Keisuke.
- **Bunta gets a view number of his own**, 34 plus the number of the course, but the number is only stored and printed (`bgID`, `0C0F8780`, `0C0F88C0`). The picture is the course's view by night in the dry, like anyone's. The story's numbers (four per course, nine courses) go up to 35, so the two overlap.
- **Three talks were never written:** 1, 8 and 15. Whoever asks for one gets none.
- When a talk is exchanged for another, nothing fades; the opponent goes on in front of the same view, and the first picture of the new talk is looked up (`0C0F8160`).

Only mentioned: `0C0F8940` prepares the scene (a black cover, one camera), `0C0FA540` scatters ten small effects at random, `0C1345C0` and `0C191920` turn the number of an opponent into the one of his result and of his
name. The pages of the garage prepare the lettering with all names that will appear (`0C115B80`, `0C116C60`, `0C117B60`, `0C117D20` if there is no memory). Letters are 26 dots high, with one exception: 24 for the seventh
step of the first tuning course of the Lancer Evolution III, whose name is probably too long.

## Left over from other designs

- Behind every rival's talk there are ten boxes which could unroll like a scroll (`iRivalScroll`). They are kept outside the screen all the time, and the routine that draws them is never called.
- A second player for the talks shows English subtitles by the clock instead of letter by letter (`0C1CB940` to `0C1CD4A0`). It is never used; the English texts run through the Japanese lettering.
- `ARanking`, `iSelAllFace` and `iPolPlusMinus` (a lead in metres that blinks when you are behind) are complete, but nothing makes them.

## Mistakes in the original

- In the two talk pictures with a rushing background the driver should stand still after three seconds. The routine ignores the zero it is given, and he drifts on for as long as the picture stays.
- The rain in a talk is meant to fall at random angles. The picture routine starts from a clean matrix, so the angle is lost.
- After every snowflake a second, much larger size is set, which nothing uses.
- A total of 100,000,000 points or more has nine digits. The row with room for eight is then told to draw nine, and reads one place too many before the ninth digit is drawn properly beside it.
- The opponent menu looks at the wrong number of opponents on four courses when it works out who was beaten. The result is no longer shown.
- The arrow on the map of the lesson adds an angle in degrees to one in radians: a factor of pi was forgotten. The angles in the table were chosen until it looked right (?).
- The lesson counts its short wait twice in every update, so it takes three updates instead of five.
- When a sprite's corners are read, the search for the top left one starts from fixed numbers, and the first corner always replaces them. It works because no sheet has corners as far out as those numbers.

## Not here

Making and deleting all of this, loading the files, the matrix routines, what is on the maps of the lesson ([display](../display/README.md)), and the places of single digits on the card and in one more table of the lesson
(`0C10A8E0`, `0C10B000`, `0C18CA60`: rows of numbers with fixed distances).
`0C129CC0` only places the names of the tuning courses for the three-dimensional menu. Pages of two linked cabinets are in [versus](../versus/README.md).
The first message of the card reader (`iSelCardIn`, `0C0FEEC0`) and what the reader has to say (`0C0AF3E0`) are described with the [card session](../cards/session.h).

Only mentioned, because they pass on, copy or load:

- **Lettering:** `0C0C60C0` makes one that reads out a talk, `0C0C5C20` loads the letters (`NAME.bin`), `0C0C7080` and `0C0C70A0` draw a talk (as far as it has been read, or for this picture all of it), `0C0C68A0` and `0C0C68C0` draw with or without
  half the angle of the camera, `0C0C6540` sets the depth.
- **Names on the screen of a race:** `0C0CF620` (yours) and `0C0CF960` (the other's) choose the text, `0C191900` and `0C1918E0` look into the two lists behind them, `0C0CF700` and `0C0CFA60` write it, `0C0F4400` colours its shadow.
- **Pictures of a talk:** a set holds many, but only the one that is shown has its texture in the video memory (`iSprPolDelayed`, `0C1461E0`). `0C0F5600` brings in face and view if they are not there yet (its debug texts say "prepare char texture" and
  "cache used char"), `0C0F56E0` lets them go, `0C0F81A0` clears the fields of the scene. `0C0529C0` and `0C052FA0` hand a sheet its textures again after the screen was used for something else.
- `0C146540` and `0C146580` copy a place out of a sheet, `0C156B40` spreads a number of things evenly over a row, `0C0DDB60` looks up the colours of a car, `0C110560` and `0C14B860` pass a call on, `0C117C00` clears up if the lettering of the page for wheels finds no memory.

## Verification

Every test replaces the routines that draw and compares each call: which picture, where, how large, in which order. `verify/sheets.h` does the noting for all of them.

| Test | Compares |
| --- | --- |
| `panels_numbers_test` | Taking values apart, numbers, decimals, times, dashes, leads |
| `panels_text_test` | Where every letter goes in both kinds of lettering, with made-up texts |
| `panels_results_test` | Laying out three result panels, drawing four |
| `panels_parts_test` | The three pages of the garage |
| `panels_talk_test` | Reading out, the course of a talk, choosing and moving pictures (the game's own 356), scene, rain and snow |
| `panels_talk_files_test` | The names of all files for every opponent, talk, course and weather, and the exchange of a talk: 150,000 times, 750,000 comparisons |
| `panels_questions_test` | Five questions with their clock, and the old row of faces |
| `panels_card_test` | Opening and drawing three counter screens, all eight pages, which parts light up, the gear lever |
| `panels_menus_test` | Signs, fading, clock and credits |
| `panels_password_test` | The password screen |
| `panels_rankings_test` | Headings, rows and pages of both tables |
| `panels_lesson_test` | The course of the lesson, the growing picture, the line and its marks, the table |
| `panels_lesson_table_test` | Places, numbers and times of the table, the arrow of every course, the page from beginning to end: 1,000,000 times |
| `panels_title_test` | Moving names, all three titles, the numbers of two players: 1,000,000 times |
| `panels_sprites_test` | Showing pictures of both kinds of sheet, reading corners, numbers, signs and times: 1,000,000 times |
