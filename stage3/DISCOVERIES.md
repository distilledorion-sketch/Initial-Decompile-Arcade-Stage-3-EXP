# What the code gives away

Things you cannot see by playing, each with the place that proves it. All of it was compared with the original program except where it says so.

## On the road

- **Rivals get easier when you lose to them**, down to 0.9 times their pace. But the card only remembers *that* you lost, not how often: put it in again and the help starts over at one loss.
  ([rival](rival/README.md), [cards](cards/README.md))
- **Every time you finish the story, everybody gets faster:** 1.4 percent of pace per round, up to 9.8 after the seventh. On Myogi, and on Usui one way, it stops at the fifth. ([start](driving/start.cpp), [rival](rival/README.md))
- **Some cars take two seconds to notice that you lifted.** Steering gets up to 20 percent sharper off the accelerator, but the game looks at the average over the last moments, and how long that is depends on the car: a quarter of a
  second for the R34 and the Evo VII, half a second for most modern cars, one second for the Trueno, the FC and others, more than two for the two Levins, the K's S13, the EK9 and both Roadsters. ([start](driving/start.cpp))
- **The game knows the blind attack.** Hold START for a second at night to switch your lights off, come from more than 5 metres behind, pass, pull 5 metres clear without switching them on, and win: rivals have lines for it. Between two
  cabinets you also vanish from the other player's progress bar. A computer rival drives no differently. Takumi does it to you: in the second race, after staying close for four seconds, he drives a stretch of Tsuchisaka without lights.
  ([techniques](driving/TECHNIQUES.md), [rules](rules/README.md))
- **The glare of headlights is for show.** It whitens the picture by up to 56 percent from less than 60 metres, but only until the countdown ends. While you drive it appears in the rear mirror alone. ([effects](effects/README.md))
- **Two players can switch the catch-up boost off:** both hold the **brake** more than halfway while the loading screen fades out. It takes both. The title over the first pictures of the race flashes a sign if it is off. The disc has an English
  text for this that the program never loads: "Hold down the brake pedal to disable speed boost". ([versus](versus/README.md), [files](files/README.md))
- **Against another player the host's screen decides.** A close finish is judged from the host cabinet's picture. In that picture both cars are a little late: in a race of two every cabinet shows even its own car from the message that came back over the cable. ([versus](versus/README.md))
- **While you wait for the other player you can play with your car:** accelerator, wheel and gear lever move it and the camera, the brake hides his card, VIEW CHANGE turns its pages. ([versus](versus/README.md))
- **The first car to an extension line gives time to both**, and the first car to the goal ends the race for both. ([versus](versus/README.md))
- **The shine on the cars is a trick.** It mirrors no real scenery: four painted strips slide past at your speed, and the course says for every stretch of road which ones. In the rain it stands still. ([effects](effects/README.md))
- **Smoke is one sheet per wheel, not a pile of pictures.** The processor adds up to 60 puffs into a grid of 16 by 16 numbers. A fresh puff flies along with the car at 91 percent of its speed. ([effects](effects/README.md))
- **The game feels for the road with front and rear swapped.** The steered wheels read the road at the back of the car, on the other side. On a plain road it changes nothing, not by a millimetre. But it decides the gutter run: because the sides are swapped too, the gutter on
  Akina helps with the inner wheels in it. Put the points right, and only the outer wheels would count. Somebody at Sega knew: the code for dust
  and the code for leaves both correct for it. ([contact](contact/README.md))
- **Takumi really takes the gutter, and Kai really cuts the corners.** Six corners on Akina are set by hand for Takumi: in all six his inner wheels run in the gutter, those of the other rivals hardly ever. It
  brings him one second. Two places on Irohazaka are set for Kai: he cuts across them, partly over ground closed to you, and gains more than three. ([rival](rival/README.md))
- **There is no perfect start.** You can rev the engine during 3-2-1, but it changes nothing: whatever the revs at GO, every car is in the same place five seconds later. ([loading](loading/README.md))
- **Fast starters lose most of their fast start before GO.** Ten rivals drive differently in the first 13 seconds, nine of them faster. But the clock runs from the grid on, camera shots and 3-2-1 included, and 5 seconds are left. For Mako that is 28 metres
  instead of 91. ([rival](rival/README.md))
- **There is no camera shake and no wider lens at speed.** All the feeling of the chase view is a direction that follows 6.5 percent of the way per update. ([camera](camera/README.md))

## What you feel and hear

- **Hold VIEW CHANGE and the rivals talk seven times as fast.** ([panels](panels/README.md))
- **Mako does not drive alone.** The Sileighty has a black outline of somebody in the passenger seat, and the S15 from Tokyo has two people in it. No other car has a part with a person. ([cars](cars/ASSEMBLY.md))
- **There is oil in one bend of the whole game**, a hairpin of Tsuchisaka. The dark stain takes 60 percent of your grip. In the rain and against Kyoko, Ryosuke (second race) and Bunta it is gone, from the picture and from the road. ([scenery](scenery/README.md))
- **A car is 212 numbered places,** 39 to 99 of them filled. Paint goes on every material that is plain white and has no texture. Each colour has its own gloss values, but nothing reads them. ([cars](cars/ASSEMBLY.md))
- **The shadow under a car is an invisible box** 2.5 metres deep that darkens whatever it touches. The game never asks where the road is. ([cars](cars/ASSEMBLY.md))
- **The wheel goes light in a slide**: its strength falls with the square of the grip left. It gets heavy when you brake and light when you accelerate. ([controls](controls/README.md))
- **One car spits flames:** the Evo III, with a different muffler and the misfiring system. ([effects](effects/README.md))
- **Some cars get a turbo by tuning** on certain courses of parts: the Trueno, the Levin, the AE85, the Integra. The Evo III can earn a misfiring system. ([sound](sound/README.md))
- **Honda engines change their note** at 60 percent of the rev scale. ([sound](sound/README.md))
- **Rain by day is the night version of the course** under a grey sky. ([scenery](scenery/README.md))
- **Crows fly only over Myogi**, by day, in dry weather. Snow falls on snowy Akina only if the race counts as wet. ([scenery](scenery/README.md))
- **Your brake lights give you away in the rain** even with the lights off: they shine on the wet road. ([scenery](scenery/README.md))
- **The cup of water does not simulate water.** Only walls, gutters and one kind of surface move it, never your driving. ([display](display/README.md))
- **The last 58 engine levels together add 1.74 km/h.** ([garage](garage/README.md))

## Before and after

- **The idle cabinet of a pair shows the other one's race, live,** and tells you what it is worth to end that player's run: 2,000 points per win in a row, 20,000 at most. ([attract/relay.h](attract/relay.h))
- **23 of 31 opponents have pun names** in a race: four Chinese characters that sound like the name, as motorcycle gangs write theirs. ([panels](panels/README.md))
- **Where the menus open:** time attack on the course you raced last, a race of two players at Myogi, by day, in dry weather. ([sequence/STARTS.md](sequence/STARTS.md))
- **Your number plate comes from your name.** The same name has the same plate on every cabinet and every card. Takumi's is always 13-954. ([loading](loading/README.md))
- **Which lane you get:** the right one against the computer, the left one in a time attack. Nobody starts ahead, by more than a hand's width at least. ([loading](loading/README.md))
- **The stars on a course's page count how often you finished the story,** and beaten opponents turn grey. ([panels3d](panels3d/README.md))
- **One loading picture is never shown:** whoever asks for number 9 gets number 10. It is a finished painting of Takumi and the Trueno at a petrol station with ESSO signs. ([loading](loading/README.md))
- **A code opens a hidden Impreza:** on the maker menu, pull the lever six times, push it twice, then hold the **brake** past half and press VIEW CHANGE. ([screens](story/SCREENS.md))
- **The colours on the map after a time attack:** red is braking, blue is the accelerator down three quarters or more, green is anything less. Crashes harder than a certain depth are missing from it, and from the count of your
  mistakes. ([display](display/RACE_DISPLAY.md))
- **Menu seconds are a third too long.** They last 80 updates, not 60. ([screens](story/SCREENS.md))
- **Every ordinary opponent is open from the start**, in any order. ([screens](story/SCREENS.md))
- **The ending is your own last race.** The game records it and plays it back. Whether you beat Bunta does not matter, only that you reach the goal. (The first half is read from the code, not tested.) ([camera](camera/README.md),
  [screens](story/SCREENS.md))
- **Bunta gets between 3 and 13 percent faster from level 0 to 15**, depending on the course. Up to level 10 it is Takumi you race. ([bunta](bunta/README.md))
- **293 names turn into SEGA**, in five languages or so, but only if the whole name matches. ([cards](cards/README.md))
- **Your card forgets section times.** It has room for the eight course variants driven last. ([cards](cards/README.md))
- **Pull the gear lever down during the demo** and the cabinet shows the ranking at once. ([attract](attract/README.md))
- **Strong drivers glow:** blue from level 11, then a colour for every level or two up to cyan at 30, white above, and something special after ten wins in a row. ([display](display/README.md))

- **A new card is bought without asking**: as soon as enough credits are in, including one left over from before. START says no. ([sequence](sequence/README.md), `cards/counter.h`)
- **START runs a "Continue?" clock down** a second per press, but only after three seconds. Each coin gives you the full 14 seconds back. ([credits](credits/README.md))
- **A challenger does not cost you your story race:** afterwards you meet the same opponent again. You can be challenged up to his introduction, not later. ([sequence](sequence/README.md))
- **After losing to Bunta, START hurries his talk along.** ([leftovers](leftovers/README.md))

## Left behind by the developers

The complete list is in [UNUSED.md](UNUSED.md). The best of it:

- **A menu of 19 test screens** is still in the game: car viewer, engine test, rival scene test, Bunta test and more. One instruction at startup picks the game instead of it. Read from the code; nobody has tried it here. ([startup](startup/README.md))
- **An unused mode:** an attack on four courses in a row, with its own rankings, time limits and passwords. No menu leads to it. Its menu pictures are still on the disc, in the time attack menu of the second game: it was called 四峠走破, "four passes
  run", cost points to enter and shut out challengers. The program never loads them. ([time_attack](time_attack/README.md), [files](files/README.md))
- **A text-only version of the linked game** is still inside, with its own title ("INITIAL D - ARCADE STAGE", "(C)2001"), demo, joining, car choice and game over. Nothing we found starts it. It looks like the plan the finished one was built from. ([REST](REST.md))
- **Twelve tuning knobs without a machine behind them.** At the start of a race the game sets 21 multipliers for the handling to 1. Nine still do something; for the other twelve no code is left that reads them. ([start](driving/start.cpp))
- **The tenth course is not a course.** The menu's files have ten pictures for nine courses. The extra one says NOT AVAILABLE. ([panels3d](panels3d/README.md))
- **An older Usui is on the disc:** the line of a road that is the same loop with other corners, 4.32 km instead of 4.24, and much flatter. There is no road to go with it. ([files](files/README.md))
- **Headlights were meant to light the walls.** The code and its mesh are complete, but no car gets one. ([cars](cars/README.md))
- **The ranking page of the second game** is still on the disc, with the attack on four passes as its last entry. ([files](files/README.md))
- **Two tunes nobody plays:** `PANIC`, a loop of 15 seconds, and `TAKUMI2`. ([files](files/README.md))
- **The story had a first draft** with other screens: the opponent stands there as a figure, you choose what to do. The code of some is still there; the figures are gone from the disc. ([story/first_draft.h](story/first_draft.h))
- **The board's serial number** appears on a test page if you hold the brake past half with no accelerator and no buttons, move the lever down, down, up, up, down, down, up, up and wait ten seconds. Read from the code and compared; nobody has tried
  it on a cabinet. ([hardware/diagnostics.h](hardware/diagnostics.h))
- **The cameras of the replays were made with a tool that is still inside:** a car is played back from a recording and a camera is set, moved and saved with the buttons. So are pages to edit any number of the game while it runs, and one that fires manga
  sound words at the car. ([devtools](devtools/README.md))
- **Cards of the second game cannot hold a time of 2:57.38 or more:** it comes back too short, because there was no room for a bigger number. ([cards/old_formats.h](cards/old_formats.h))
- **Six `'` and `"` drawn far outside the screen** on the page with the best times, because somebody forgot to divide by a hundred. ([panels3d](panels3d/README.md))
- **A hidden endurance test** works the steering motor and the card reader for ever, two minutes after switching on, if one bit of the settings is set. Nothing we found sets it. ([hardware](hardware/README.md))
- **A newer Happogahara** (`ACourse_VH_3`) is complete, but nothing creates it. ([scenery](scenery/README.md))
- **Red streaks behind the tail lamps** exist, but only in replays and the demo. The race asks for them with the switch off. ([effects](effects/LIGHT_TRAILS.md))
- **The wrong night marks:** on the other player's card, the marks for "driven at night" belong to other courses from the fifth row on, Irohazaka to Tsuchisaka. ([versus](versus/README.md))
- **A question about nobody:** at the goal of every time attack the game looks for two seconds where the rival is. There is none, so it takes some bytes of the console's start-up chip for his position. Nothing happens. ([rules](rules/README.md))
- **Bugs nobody noticed:** a seventh piece of advice that can never appear, a table that is too short and sends the opponent menu back to the top on three courses, a tyre squeal that can never fade out, a turbo pitch sent again and again,
  a camera shake that grows with distance, and a Bunta who talks as if you were a beginner after a defeat on snowy Akina. Also: in the replay of a Bunta Challenge on snowy Akina the program looks at the wrong word to decide
  whether Bunta drives his Impreza or Takumi's Trueno (what you see then is concluded, not tested). When a challenger comes, the picture flares up three times
  instead of going dark once, because an "or" stands where an "and" was probably meant. A car whose file cannot be read is waited for without end (?). And if two linked cabinets start up and somebody presses START on the slave in exactly the wrong
  sixtieth of a second, it hangs. Each is described where it happens.
- **The attack on four passes is broken, not just hidden.** The rules, rankings and result pages for Akagi, Akina, Happogahara and Irohazaka in one go are there, but nothing tells the loading screen which pass is next: it would look for a "course 9".
  With the missing number put in by hand, Sega's rules run through all four. ([time_attack](time_attack/README.md))
- **Two screens that seem finished but unused:** "Continue?" for the Bunta Challenge, and one to sell and save a card after a race. A search found nothing that opens them. ([credits](credits/README.md), [sequence](sequence/README.md))
- **Sega's names for 549 parts of the program** are still in it, because the C++ compiler left them there: `HBunta`, `iTalkObj`, `KY_AuraEffect`. ([classes](CLASSES.md))
- **A debugging routine still prints every field of a player's card** with the developers' own names. ([cards](cards/README.md))
- **An unused draft of the previous game's story is still inside.** Stage 2 holds the same draft beside the story it shows, and does not use it either. 26 rivals with 3,373 lines of English talk that nothing shows: other scenes, other order, and Danny and Kylie would have worn each other's names. ([story](story/SECOND_SCRIPT.md))
