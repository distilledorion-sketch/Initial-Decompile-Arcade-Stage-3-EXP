# The developers' own screens

The finished game still contains the menu its makers used, with eighteen screens behind it ([startup](../startup/README.md) tells where it is switched off). This folder describes what those
screens do and what can be learned from them. The class names (`iCamApl..`, `iUserTest9` ..) and all words in capitals are Sega's, the rest is ours.

**Nobody has run these screens here.** Everything below is read from the program and compared with it routine by routine. Some screens may miss files that are not on the disc any more.

| File | What it explains |
| --- | --- |
| [desk.h](desk.h) | The buttons: two joysticks with START and four SHOT buttons each |
| [window_menu.h](window_menu.h), [window_menu.cpp](window_menu.cpp) | The menu USER SEQUENCE and its window |
| [camera_shots.h](camera_shots.h), [camera_shots.cpp](camera_shots.cpp) | Every number in a camera file, with Sega's word for it, and the lists of cameras |
| [camera_tool.h](camera_tool.h), [camera_tool.cpp](camera_tool.cpp) | "Camera Setting": the tool that made the cameras beside the road and the recorded races |
| [value_page.h](value_page.h), [value_page.cpp](value_page.cpp) | Its pages of numbers |
| [test_screens.h](test_screens.h), [test_screens.cpp](test_screens.cpp) | Engines, sounds, pictures, talks, the check of the disc image |
| [conditions.h](conditions.h), [conditions.cpp](conditions.cpp) | The pages of choices before "Bunta Challenge Test", "Rival Scene Test" and "Equip Car" |
| [manga.h](manga.h), [manga.cpp](manga.cpp) | "Test Run": a race turned into a page of a manga |

## Buttons

The screens want the usual panel of a NAOMI board: two joysticks, each with START and SHOT1 to SHOT4. A cabinet connects only this much of it:

| Panel | Cabinet |
| --- | --- |
| 1P START | START |
| 1P down | VIEW CHANGE |
| 2P up, 2P down | gear lever |

So on a cabinet one can walk down the menu with VIEW CHANGE and open a screen with START, **but not leave it again: that takes 2P START** (`0C087880`; one screen says so itself, "2P Start to Exit").

## The menu

`0C078A60` builds it, `0C0879A0` adds a line for every screen, `0C078EA0` takes it away. A window grows to the right for eight updates and then downwards for eight. Up and down move, and
repeat after a third of a second. START opens, SHOT2 goes back to the group above. There could be groups inside groups; the menu has none, the sprite viewer uses them.

## "Camera Setting"

**With this tool the cameras of the replays, the endings and the attract film were made.** First comes a page with COURSE (0 to 17), DIRECT and EXIT; EXIT means "go on". 2P SHOT1 plays the tune
Gamble Rumble meanwhile. Then the course is loaded with two cars, an AE86 Trueno and an RX-7 Type R. 1P START changes between three modes:

1. **The hand camera** ([../camera/by_hand.h](../camera/by_hand.h)). It hangs at a point of the course line. SHOT3 runs forwards along the course, SHOT4 back, the joysticks turn and move it.
2. **The editor.** One camera of the list as a page of numbers. Up and down choose a row, left and right the number in it, SHOT2 raises it, SHOT1 lowers it, the same buttons of the second
   joystick do ten steps at once. SHOT3 carries out a row, or shows what a changed number does.

   | Row | SHOT3 there |
   | --- | --- |
   | SAVE OR LOAD | 0 loads the cameras from the memory, 1 writes them there |
   | ADD | Puts a fixed camera where the hand camera stands, behind the given one |
   | DELETE, COPY A->B, SET CAMERA NUM | Removes, copies, or shows a camera |
   | AREA | Where on the course this camera begins and ends. The camera before it is moved along, so there is never a gap. (Named JUGDE in the simple editor, where it does nothing) |
   | IS RUN ? | 1: the cameras change by themselves as the car passes. Up or down brings the page back |
   | RUN LENGE | Two frames of a recording: the cars drive this piece round and round |
   | KIND and all below | The shot itself, see the next section |

3. **The recorder** ("Car VTR Mode"). One person drives both cars. SHOT3 starts; drive; SHOT3 again, and the car goes back to the start while the first run becomes the *other* car. SHOT3, drive the
   second one against it. Any direction throws the second run away and starts it again. A last SHOT3 shows both with the rows SAVE and PLAY, which frames to keep and which to show. 60 seconds at most.

**The recordings on the disc are what comes out of it:** `binary/i_cgrec_*.bin` holds 336 bytes per frame, both cars, and the `.tbl` beside it six numbers ([../camera/replay.h](../camera/replay.h)):
the first pair is the row SAVE, the second the row PLAY.

**Nothing is written to a disc.** The camera file goes to a memory of 64 KB ("camera buffer overflow!"), whose address stands at `0C2FB008`, and the frames stay where they were recorded, with addresses and
lengths at `0C2FB00C` to `0C2FB018`. The makers must have fetched them with a debugger (?).

### What a camera file holds

`binary/y_camdata_CD.bin.nz`: one file per course (C) and direction (D). The game reads it with [../loading/cameras.h](../loading/cameras.h) and drives the cameras with [../camera/trackside.h](../camera/trackside.h). In order: the number of cameras; for each its length in
bytes and its shot; for each the stretch of the course it is on (the attract film has cues with times instead, `FilmCue`).

A shot begins with its kind, then come only the numbers this kind has, always in the order of `ShotField`. VIEW ANGLE is in degrees, ROTATION in the unit of the program (65,536 = a full turn), turning speeds in radians per update, lengths in metres, times in updates.

| Kind | Sega's word | Has besides KIND, SMOOTH JOINT, SHAKE and VIEW ANGLE |
| --- | --- | --- |
| 0 | RACE | WAIT, POS OFS, ITR OFS: smoothing, and the camera's place and the point it looks at, both fixed to the car |
| 1 | FIXED | POSITION, ROTATION |
| 2 | LATING | POSITION, WAIT, ROTATION, the three of the shake, OFFSET POS (the point on the car it follows) |
| 3 | ZOOM | POSITION, OFFSET POS, ZOOM, ZOOM WAIT |
| 4 | ZOOMSIZE | as ZOOM, and ZOOM LENG |
| 5 | SIZEFIX | as LATING, and OBJECT SIZE: so many metres always fill the picture |
| 6 | AROUND | as RACE, and speed and beginning of the turn around the car |
| 7 | CAR2CAR | POS OFS, ITR OFS: from one car to the other |
| 8 | COUNT | as FIXED, and two speeds (moving, turning) and TIME COUNT |
| 9 | HOMING | as SIZEFIX |
| 10 | ONEFRAME | as SIZEFIX, and LIMIT OF LENGTH |
| 11 | FIXSHAKE | as FIXED, and all numbers for a shake when a car passes |
| 12 | RAIL | as LATING, and VELOSITY (POS), TIME COUNT: the camera itself travels |
| 13 | LOADING | as LATING, and POS OFS |

INTERESTING POS, a fixed point to look at, has a row on the page, but no kind has it. What the kinds do with their numbers is in [../camera/trackside.h](../camera/trackside.h).

`kFieldsOf` in [camera_shots.h](camera_shots.h) is the exact list, one bit per field, as the program has it. **For a modder this is the description of the camera files that was missing:** `read_shot`, `write_shot` and
`write_camera_file` read and write them.

### What the finished game still uses

The lists with their stretches (`CLiveCamMgr`, made by `0C0AC080`) and with their cues (`CAdvCamMgr`, `0C0AD160`), the reading of both, and the player for the recordings. Only the tool calls the parts that write, add and
remove. `0C0AD0C0` and `0C0AD120` give the beginning and the direction of a stretch.

A second tool for the cameras of the attract film, `iCAMPAdv` (`0C0BE1C0`, `0C0BF120`, `0C0BEF60`, `0C0BF9A0`), can cut a recording into cues and write them out (`0C0BE080`, `0C0BEF80`). Nothing starts it any more.

## The other screens

Up, down, left, right, SHOT and START without a number belong to the first joystick.

| Entry | What it does | Buttons | What one can learn |
| --- | --- | --- | --- |
| Yama EngineTest (`0C1BCB80`) | Any of the 35 cars drives alone on Myogi, by day, dry, without clock or opponent | Up, down: car. 2P left, right: engine level 0 to 5. Gear lever: tuning course 0 to 5. START: go; hold SHOT2 for a manual gearbox. The fourth lever: volume of the music | The quickest way to compare cars. Only the levels a player starts with, not the 58 after them |
| Sound Test (`0C1522A0`) | The 18 recordings and 39 tunes | SHOT2: recordings or tunes. Left, right: number. **Up makes it quieter**, down louder | Volumes are kept in the program's own lists until the power goes off, so a volume that was changed here stays for the game |
| Engine Test (`0C1531E0`) | The sound of an engine by hand | Seven levers: speed up to 9,100, two volumes, music, two turbo values, gear. SHOT1: next car | Uses the list of 22 cars of the first game. The turbo values go nowhere |
| Test Run (`0C14F9C0`) | A recorded race, turned into a picture in grey (below) | START: first moment, second moment, print | |
| Sprite Viewer (`0C1473C0`) | Every folder with pictures, and shapes | SHOT1: list of folders. 2P left, right: next, previous. 2P SHOT1: one, or all at their places | It looks for `*_spr.bin` in every folder of `/driveA/sprite`, so a new folder appears by itself |
| Car Viewer | [cars](../cars/ASSEMBLY.md) | | |
| Card Test | [hardware](../hardware/README.md). `0C151BC0` opens it, `0C152020` makes up a player: the next car every time, more points, a name of three letters | | |
| Result Test (`0C152E60`, `0C152FE0`, `0C153040`) | The picture for a conquered course. Nine of them, the next one every time the screen is opened | none | |
| Ending Test (`0C1536C0`, `0C1539C0`) | The ending with a recording from the attract film (`i_cgrec_adv`) | none | |
| Rom Data Check | 32 bytes from eight places of the disc image, as they are and turned round | none | The last two places are the end of the image: 124,314 sectors, 254,595,072 bytes |
| V3 Mode Select (`0C1BC620`, `0C1BC7E0`, `0C1BC880`, `0C1BC8C0`) | `krModeSelectMain`: the frame of a selection, with the tune, but nothing puts a menu into it: neither its maker, `0C118A60` behind it, nor Init, Exec or Exit adds a step; Exec only builds the view of the three-dimensional menus | | Its name says what it was for: trying the three-dimensional menus of the third version (?) |
| Rival Won (`0C0F1900`), Versus Wait (`0C139AE0`), Internet ranking (`0C12EF60`) | Screens of the real game, opened directly: [story](../story/README.md), [versus](../versus/README.md), [records](../records/README.md) | theirs | |

### Bunta Challenge Test, Rival Scene Test, Equip Car

Each begins with a page of choices. START goes to the next one, up and down change it, and behind the last one the test begins. **The pages cannot be seen any more:** they print with a routine that is empty in the
finished program (`0C075EA0`). The choices still work, blind.

- **Bunta Challenge Test** (`0C1B1FE0`, `0C1B3000`): COURSE, SITUATION (MEET, WIN, LOSE), HIT 0 to 9, CAR. SHOT2 on the first one raises Bunta's level on this course, 0 to 15. Then comes the talk, not the race.
- **Rival Scene Test** (`0C153C40`, `0C154FC0`): RIVAL, SCENE (24 of them, from FIRST_MEET to TIMEUP_NO). SHOT3 adds nine more: your car, tuning course, colour, engine, the gap at the finish, hits, oil spin, blind
  attack, jump. SHOT2 marks the opponent as beaten, SHOT4 as lost against, SHOT1 forgets all marks. The scene that is chosen decides which talk comes. It is played by the class the story uses too, `AiRivalScene` (`0C051CE0`, `0C051EE0`; `0C0529C0` only refreshes its
  pictures). Behind the talk there are also a loading screen and a race, but the order of the pages skips them (`0C154CA0`).
- **Equip Car** (`0C16A5A0`, `0C16A740`, `0C16AFA0`): CAR, COURSE, COLOR, TUNE, POWER. Then the shop opens as if a race had just been won, with a million points more every time.

For a modder the interesting part is the list of things a talk can react to. How the talks themselves are written is in [../story/script.h](../story/script.h).

### Test Run: the manga page

START stops the picture, START again stops a second one. The car is then drawn fourteen times on its way, each time with the picture before laid over it, 81 percent opaque, and with smoke behind the wheels that slide. The
result is made grey (`0C0D7700`) and stays on the screen (`0C0D76A0`). `0C0D6BC0` gets the two pictures ready, `0C0D6DE0` takes over the camera. The smoke is called `iMangaSmoke`. The finished game shows nothing like it, so this was an experiment, perhaps
for the replay (?).

## Selections nobody reaches

- **`D2S_SelMain00`** (`0C172FC0`, `0C175520`): a selection with only two steps, "is somebody there?" and "challenge him?". Both steps live on in the real one (`iSelMain01`, [sequence](../sequence/README.md)), which puts
  "do you accept challenges?" and all the rest behind them. Nothing creates the old one. So it is an early stage of the way into a race between two cabinets.
- **`D2S_SelSub02`** (`0C175100`, `0C175460`, `0C1754A0`): a step with only the makers of the cars, with pictures from `select03`. Nothing creates it either. The step in use shows the same menu.
- In use on linked cabinets, although their names look alike: `D2S_SelSubWait` (`0C173400`, `0C1735E0`, `0C173940`, `0C173980`), `D2S_SelSubChallenge` (`0C173B20`, `0C173D20`, `0C1744E0`, `0C174520`) and `D2S_SelSubReceive`
  (`0C1747A0`, `0C1749A0`, `0C174CE0`, `0C174D20`). They are steps 0, 1 and 2 of the first selection. Each loads its pictures, makes its menus and gives them back.
- Two more test screens without an entry in the menu: `iUserTest3` (`0C1517C0`, `0C151960`) and `iUserTestA` (`0C1527C0`, `0C152BC0`, `0C152BE0`).

## Slips of the original

- **COPY A->B** removes B first and then counts on with the old numbers: A must stand before B. With the last camera as A it reads behind the list. A copy to place 0 lands in place 1.
- Adding a camera at the front puts its stretch at the *end* of the second list, and the tool still points at the old camera.
- An angle can be lowered one step below its limit.
- A marked opponent in the Rival Scene Test collects a victory in every update, not one in all, until his counter is full.
- The window of the menu forgets blank lines between entries when it has finished growing. No menu has any.
- The smoke of the manga page is meant to lie where the car was a moment ago, in five steps. The step was forgotten for the angle, so the car seems to spin on between the puffs (`smoke_of`).
- JUGDE, VELOSITY, LENGE and LATING are the original's spelling. In the simple editor JUGDE, RUN and RUN LENGE do nothing; the tool uses the one with the course.

## Checked

| Test | Compares | Largest run |
| --- | --- | --- |
| `devtools_camera_shots_test` | Shots of all kinds, both lists, cues, whole camera files | 300,000 cases, 1,200,020 comparisons |
| `devtools_camera_tool_test` | First page, hand camera, recorder, editor, stretches | 2,000,000 updates, as many comparisons |
| `devtools_value_page_test` | The page and its three kinds of numbers | 3,000,000 updates, 5,924,820 comparisons |
| `devtools_window_menu_test` | Menu, window, leaving a screen | 3,000,000 updates, 6,000,000 comparisons |
| `devtools_test_screens_test` | Engines, sounds, pictures, talks, Test Run | 2,000,000 updates |
| `devtools_conditions_test` | The three pages of choices and what follows them | 300,000 updates, 600,000 comparisons |
| `devtools_manga_test` | Exposures, smoke | 2,000,000 updates, 2,593,383 comparisons |

## Only mentioned

- **The scene of the camera tool.** `0C0B37C0` makes the first page, `0C0B4200` clears it, `0C0B4260` chooses the sounds of the race, `0C0B44E0` lets go of the camera. `0C0B8540` makes the scene with its modes. `0C0B4540` and `0C0B4660` are what the modes have in common. Making and clearing them:
  hand camera `0C0B47C0`; recorder `0C0B4DA0`, `0C0B5B20`; editor `0C0B91A0`, `0C0BBB00`; editor with the course `0C0BCBA0`, `0C0BDB80`. Every mode also has a label (`0C0B66C0`, `0C0B4CC0`), a camera for the picture (`0C0B6700`, `0C0B4D00`, `0C0BCAC0`) and a reset
  (`0C0B6740`, `0C0B4D60`, `0C0BCB20`); `0C0BCB80` tells the editor the two cars.
- **Its course and cars:** loaded by `0C0B6880` (with `0C0B6AB6` and `0C0B6D7A`), taken away by `0C0B7BA0` and `0C0B8A20`, drawn by `0C0B67A0` and `0C0B6860`, updated by `0C0B8300`, which passes the mode's turn on (`0C0B8500`). 2P SHOT4 and SHOT3 switch something on for the first and the second car (?). Smoke of the
  tyres `0C0B7C60`, sparks `0C0B7F20`.
- **Making and clearing the other screens:** Sprite Viewer `0C1467C0`, `0C146A40`, `0C146AA0`, `0C146E20`, `0C147BE0`, `0C147CC0`; Test Run `0C14EEC0`, `0C14F1A0`, `0C14F220`, `0C14FBC0`; Engine Test of Yama `0C1BC920`, `0C1BCAE0`, `0C1BCB60`, `0C1BCFE0` (it begins with an RX-7);
  Sound Test `0C152220`, `0C152600`; Engine Test `0C153180`; Ending Test `0C153580`, `0C153A40`; Car Viewer `0C036640`, `0C036D40`; the picture of the conquered course `0C0C1D20`.
- **The two camera lists** are deleted by `0C0AC2C0` and `0C0AD3A0`.
- `0C0D4400` and `0C0D41A0`, called when the program starts, get the memory of the pedals as menu keys ready ([../story/selection.h](../story/selection.h)), and a list of three levers that only an unused routine reads.
- `0C055D40` and `0C055D60`, the makers' log, are empty in the finished program. All the texts for it are still there, which is where many of the names in these files come from.
- **The window of the menu** has a few short ones besides those in [window_menu.h](window_menu.h): `0C0563A0` and `0C0563C0` move the choice if there is a list, `0C056640` tells which entry is chosen, `0C056120` sets the state,
  `0C05604E` is the end of making a window, `0C025460` adds an entry at the end of a group, `0C0250A0` gives it its name.
- **Lists of numbers for the makers' log:** `0C0D9320`, `0C0D9680` and `0C0D99E0` write one number of a list, with a point, without a sign, with a sign, and mark the chosen one.
- `SampleUserSeq` (`0C16EC00`) is the example for new programmers: two lines of text and a number that counts up. `0C1BD060` is an empty method of `yEngineTest`.
