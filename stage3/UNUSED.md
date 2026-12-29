# Everything unused

One list of what is on the Stage 3 disc or in its program and never seen or heard in the finished game. Checked on 24 December 2026: every file name on the disc against every text in the program, every class against the places
that make one, every routine against everything that refers to it. (?) marks a guess. The pictures and sounds themselves are not here; they belong to Sega.

**This is about the export disc, GDS-0033**, the only one looked at. The Japanese disc was not compared: something that lies unused here may be in use there, the loading picture with the ESSO signs above all.

## Pictures and models

| What | Where | Why it is not seen |
| --- | --- | --- |
| **A finished loading picture:** Takumi and the Trueno at a petrol station with ESSO signs, marked "initial D version 3" | `model/loading/load09` | The program says "if it is number 9, take number 10" (`0C16CD80`). Because of the real brand (?). Perhaps only in the export version (?) |
| **The ranking page of the second game**, with 31 cars, six courses and a heading 四峠走破 for the attack on four passes | `model/s_ranking` | Only the class `ARanking` asks for it, and nothing makes one |
| **The time attack menu of the second game**, with "four passes run" as its own entry | `model/selta` | Nothing asks for it |
| FINISH!!, You Win!!, You Lose..., TIME IS UP... in the style of this game | `model/raceover_v3` | Nothing asks for it |
| Four night backgrounds for a talk, with a yellow glow. For the Bunta Challenge (?) | `model/rival_bg/bgb02` to `bgb05` | Nothing asks for them |
| "Hold down the brake pedal to disable speed boost", in English | `model/loading/loadvs` | Nothing asks for it. The switch itself works |
| The same in Japanese | `model/v3sV10loadwait` | The loading screen against another cabinet loads it (`0C08AE80`) and sets up the camera, but draws nothing from it |
| "This cannot be played in this version" | `model/ver_msg` | Nothing asks for it |
| Tyre trails on a wet road (?) | `model/effect/rainmark` | Nothing asks for it |
| Four letters for sound words, drawn as in a manga | `model/moji` | Nothing asks for it |
| Paint colours and garage signs of the first game | `model/color_cell` | Nothing asks for it |
| Three names for kinds of tuning, "fast forward with VIEW CHANGE" | `model/v3sG00game2d` | Nothing asks for it |
| Names of tuning kinds and emblems of parts makers | `model/optcmn` | Nothing asks for it |
| "Choose a maker" and scraps of menus | `sprite/select02`, `select06`, `select07` | Nothing asks for them |
| **Japanese lettering of the talks**, one file for each opponent, and three more for names, petrol station and lesson | `font/msg_NAME` (32), `font/kana`, `gasstand`, `lecture` | The export version writes with a Latin alphabet |
| FINISH!, You Win!!, You Lose, TIME IS UP in the older style | `sprite/finish` | Nothing asks for it |
| 1st, 2nd, blue and red digits as sprites | textures 22 to 40 of `sprite/game2d` | The race takes its digits from `model/game2d`, and instead of 1st and 2nd it says ADVANTAGE |
| Test pictures, a second set of kana for parts | `sprite/test`, `font/partskana` | Nothing asks for them |
| A tenth course picture that says NOT AVAILABLE | in the course menu's file | No entry shows it |
| **Six blank signs** among the 41 makers of parts at the petrol station. They do scroll past, but white and empty | `model/gasstand`, 48 to 53 | Emptied for the export version (?) |
| Earlier headlight beams: a brighter one on the road, one standing upright, and five shapes whose corners are fully transparent | `model/lightobj`, 0 to 6 | A car takes only number 7 |
| Leaves cut out along their edge, and a fourth leaf | `model/leaf`, 0 to 3 and 7 | Only 4 to 6 fly |
| Two paler shadows for the car in the showroom | `model/s_ground` and `selcrs2`, 1 and 2 | The pages take 3 or 4 |
| Five steps of the Rosso logo falling apart, and a grey board behind it | `model/segarosso`, 170 to 174 and 210 | The way back begins at 175 |
| "Fast forward with VIEW CHANGE", in Japanese | `model/rival_scene`, 0 | The talk shows only the English line about START (19); nothing was found that draws this one |
| The logos of all four teams on one sheet | `model/adv2d/adv2d_v3`, 37 | The film shows them one by one |
| Smoke for a manga picture | `model/mangasmoke` | Only the developers' "Test Run" |

`sprite/actselect`, `continue_coin` and `selta` are copies of pictures the game takes from other files.

## Music

| What | Where |
| --- | --- |
| **PANIC**, a tune of 15 seconds in a loop, with eight sounds that occur nowhere else | `sound/pack/PANIC` |
| **TAKUMI2**, 48 seconds. The game has TAKUMI1 and TAKUMI3 | `sound/pack/TAKUMI2` |

## Courses

**There is no unused course.** All 17 course folders are loaded: nine courses, most with a second set for the dark, and Akina once more for the attract film.

- An older line of Usui, 4,320 metres, without a road (`path/s_sm_path.bin`).
- `ACourse_VH_3`: Happogahara with other lamps, only as program. It uses the road everybody knows.
- A first set of classes for the courses, replaced by a newer one (`ACourse_EZ`, `_NM`, `_HD`, `_DF`, `_UH` and their second forms).
- Two older ways to describe a road: triangles and squares (`0C0C0840` to `0C0C1920`), and a line with two edges ([road/old_path.h](road/old_path.h)).
- Pieces inside the files of the courses that the game never draws: plain start, goal and check point gates on Myogi, two poles and a banner (`ez`, 34 to 36; the gates in use are towers); the floor of Myogi's valley in flat black (`ez` 60, `ez2` 76);
  orange lamps along Myogi's road at night (`ez2`, 39 to 42); on Tsuchisaka at night three earlier versions of the fenced spot, barriers with planks, with nothing, and with the oil (`tu2`, 93 to 95; the version in use has traffic cones);
  nine trees and bushes of Irohazaka (`uh`, 160 to 168).
- Irohazaka's list of trees is loaded and never drawn; the trees you see are built into the road pieces. The leaves behind the opponent's car are worked out and end up in the middle of the map.

## Modes and screens

- **The attack on four passes:** Akagi, Akina, Happogahara, Irohazaka in a row, with rankings, time limits, race rules, result screens and passwords. No menu entry leads to it, and it would not work: the game forgets to say which pass comes next and would load a "course 9" that does not exist ([time_attack](time_attack/README.md)).
- **"Continue?" for the Bunta Challenge.** Complete, nothing opens it ([credits](credits/README.md)).
- **Buying a card after the race**, for somebody who played without one, with name entry and saving (`iSelMainAfter`, [sequence](sequence/README.md)).
- **The first draft of the story**, eleven screens: "Rival Appear", "Conquest this pass.", "Buttle with this rival?", "Bought card...", "Presented by Katsuyasu Ando" ([story](story/SCREENS.md)). The opponent stood there as a figure.
- **A game in plain text**, title to game over, for trying out linked cabinets: "INITIAL D - ARCADE STAGE (C)2001", "PUSH BUTTON TO JOIN THE BATTLE!", "SELECT YOUR CAR" (`ChaApp`, `0C1601E0` to `0C161860`).
- **An old demo:** Takumi against Ryosuke on Akina at night (`ADemo`, [attract](attract/SHOW.md)).
- Two older ways into a race between cabinets (`D2S_SelMain00`, `D2S_SelSub02`), a page with the faces of all rivals (`iSelAllFace`), one with the faces of a course (`iSelCrsFace`).
- An entry price for the Bunta Challenge, 1,000 to 4,000 points, is worked out and never asked for.
- **The English story of the second version**, 26 rivals and 3,373 lines (`0C36A600` to `0C378690`, [story/SECOND_SCRIPT.md](story/SECOND_SCRIPT.md)). Other talks than today's, not another translation: Stage 2 has the same script, also unused, as a draft of the story it shows. It belongs to subtitles that run by the clock, which nothing starts ([panels/text.h](panels/text.h)).
- English subtitles that run by the clock, and ten boxes behind every talk that could unroll like a scroll (`iRivalScroll`).
- Three talks have a number and no text (1, 8, 15). One piece of driving advice, about changing down, is written and can never appear.

## On the road

- **Headlights on walls.** The light of the headlamps on rock faces and rails is finished, with its own mesh (`iLightObjWall`, `k_light_test4`), but no car ever gets one. Only the light on the road is used ([cars/headlights.h](cars/headlights.h)).
- **Shadows thrown by lamps**, finished, never called ([cars/shadow.h](cars/shadow.h)).
- **Light trails of an older kind** (`KY_LightEffect`). Those in use appear only in replays and the demo ([effects](effects/LIGHT_TRAILS.md)).
- **Brake discs as objects of their own** (`iDiskBrake`). Glowing ones (?): only the class is left, no model.
- The distance to the rival as a number that blinks when you are behind (`iPolPlusMinus`).
- A shake with two cameras. A garage camera, and one that nods up and down.
- Twelve multipliers for the handling that are set before every race and read by nothing ([driving/start.cpp](driving/start.cpp)).

## Of the developers

- **The test menu "USER SEQUENCE"** with 18 screens: car viewer, engine test, sound test, sprite viewer, camera editor, rival scene test, Bunta Challenge test, a race turned into a page of a manga and more. One instruction at the start picks the
  game instead ([startup](startup/README.md), [devtools](devtools/README.md)). Two more test screens have no entry even there.
- A camera tool for the attract film that kept its own recordings of 27 pieces; the recordings are not on the disc.
- A tool to try out fog and light with the cabinet's levers; a way to stop the game picture by picture; an endurance test for the steering motor and the card reader.
- Writing sample cards of the first and second game.
- 1,554 of the game's 5,322 routines are never reached: see "Code that never runs" below ([leftovers](leftovers/README.md) has the earlier count).

## Code that never runs

This list was worked out by a small program (not included): it starts at the first
instruction and follows every call and every address written down in code or data, tables of methods included; a routine it never arrives at has no caller that runs and stands in no table that is used. That is **1,554 of the game's 5,322
routines, about 72,100 instructions**. It says that the game can never get there. It does not say whether the code would work, and it says nothing about code that is reached but only by a
branch nobody takes. About 210 of them are small routines that only read or set one field, about 170 make an object and about 80 delete one.
An unused routine that makes an object does not show that the object is unused: below, "never made" is said only where no routine that runs stores the class's table of methods either.

**Print-outs and tools of the developers**

- `0C133E60` `print_race_and_card`: prints the race and the card with Sega's own labels: "mode", "course", "time", "dir", "mycarMdl", "enemycarMdl", "enemy_chara", "crsmdl" and on to "runLeng", "playNum", "flag".
- `0C1340C0` `print_fitted_parts`: prints the ten fitted parts, "parts:fspoil" to "parts:power".
- `0C141460` `print_sound_state`: prints the music stream, the chosen song, the sets of effects, the eight ports and the memory left.
- `0C16E380` `print_versus_state`: prints the state of two linked cabinets: both selection states, the cars, "COUNT", "AWAIT", "SANKA", "BONUS", "BOOSTOFF", "aHosei", "HOSEI_CANCEL", "VS_MORI", "PHASE", and wins, losses and level of both sides. It is the one routine the test does not get through.
- `0C156200` `print_matrix`: prints four rows of three numbers.
- `0C1AC2A0` `fill_card_with_random_times`: gives every course and variant random section times around fixed values and a random day or night mark, and puts eight random cars into the card's list of recent cars. With 394 instructions the largest routine that never runs.
- `0C023DE0` `print_last_update`: prints "Last Update: May 18 2004(20:37:50)".
- `0C192100`, `0C1921A0`: the name and the car of a developers' record, looked up by course, two switches and place.
- `0C0500E0`: (?) has the board save its settings and then waits in an empty loop of 20 million rounds.

**Classes that are never made**

For each of these the only routines that store its table of methods are its own constructor and destructor, and neither runs.

- `iSelMainAfter` (`0C11A620`), the selection after a race (buying a card afterwards, above). `iSelSeq` (`0C133260`), a sequence of selections.
- `D2S_SelMain00` (`0C172E60`) and `D2S_SelSub02` (`0C174DA0`, `0C174F00`), the two older ways into a race between cabinets named above. `krSelSub` (`0C1BC3A0`).
- `KY_LightEffect` (`0C180F40`), the older light trails named above.
- `iSelAllFace` (`0C111340`) and `iSelCrsFace` (`0C111080`), the pages of faces named above.
- `iRecMgrAdv` (`0C0E1340`), the recorder of "twelve shots" for the attract film.
- `SampleUserSeq` (`0C16EAA0`), `iUserTest3` (`0C151A20`) and `iUserTestA` (`0C152C80`): a sample part and two test screens of the developers.
- **A Bunta Challenge of its own parts:** `HLoadBuntaCrs` (`0C1867A0`), `HRaceBunta` (`0C186F60`), `HSSNCloseBunta` (`0C187740`), `HContinueBunta` (`0C1882A0`), `HGameOverBunta` (`0C189820`), `HResultExBunta` (`0C189D60`), `HEjectCardBunta` (`0C18A800`).
  The challenge in the game is put together from the story's parts instead (`HBunta::HBunta`, `0C1848C0`). `HRaceBunta::Create` (`0C1871C0`) still prints "usami d2h_buntasubseq.cc HRaceBunta::Create courseID = %d", and it is the only place
  that sets race mode 3 (for course 9), so mode 3 never happens.
- **An earlier set of course classes:** `ACourse_EZ`, `ACourse_EZ2`, `ACourse_NM`, `ACourse_NM2`, `ACourse_HD`, `ACourse_HD2`, `ACourse_DF`, `ACourse_DF2` (109 routines from `0C03D860` to `0C03F400`), and `ACourse_UH2` and `ACourse_UHA` (`0C0403E0`, `0C040760`).
  Their constructors only set the tables, and nearly every method is empty or returns a fixed number. The game makes the classes whose names end in `_21` and `_3`.

**Whole pieces**

- **The link library's game in plain text** (`ChaApp`, above): all 78 routines from `0C1601A0` to `0C1618C0`, 1,822 instructions.
- **The password of 16 letters** for points: `0C0DE6E0` makes it, `0C0DE860` reads it. The reader of the 14-letter password for times (`0C0DE2C0`) never runs either: the game only makes that one ([records](records/README.md)).
- **The tables of the attack on four passes** are filled by `0C032400`, which never runs.
- **Roads with rounded edges:** `0C0C15E0` and `0C0C16A0` ask for the ground or a wall and are the only callers of a second set of road routines ([cars/ASSEMBLY.md](cars/ASSEMBLY.md)).
- **Fading the music back in:** `0C14DDA0` and its one caller `0C141E00`.
- `0C028440`: sets bit 6 of the word of fitted parts, a bit nothing reads.

**Another way to do what the game does** (which of the two is older the code does not say)

- `0C0AFBC0`: (?) builds the card's magnetic stripe like the routine in use (`0C0AFC60`), in another order. `0C0B1FE0`: a row of steps that writes card and stripe, prints the front and writes the stripe again.
- `0C134540` `music_by_course`: gives the next race the course's tune. The game takes the rival's (`0C0F0760`).
- `0C10F640` `draw_cars_around`: draws the cars beside the chosen one, and the chosen one once more mirrored. `draw_cars` does the job in the game.
- `0C0EBA40`: (?) fades a picture of the ending by a small table of timings.
- `0C190580`: a second, larger scale for the course map of the lesson, 256 pixels to the unit with the middle at (315, 291).
- `0C12B8C0`: (?) works out where the rows of the tuning course page stand while they slide, and stores the result nowhere.
- `0C19CF00`, `0C19D080`: (?) a third way to draw a piece of a course, all sections at once.
- `0C1B9220`: a menu cursor made at the fixed place (0, -1.68, 0).

**Unused, though what it belongs to is in use**

- `0C082D20` and `0C08CCC0` make the parts that give the card back after a time attack and after a race between cabinets (`AEjectCardTA`, `AVersusEjectCard`). Nothing calls them, but both parts are in the game: `make_time_attack` and `make_versus` build them in place.
- `0C055DA0` and `0C055F20` would load and release one shared set of the models `/driveA/model/lightobj/lightobj_pol`. The models are used all the same: the car of a scene loads them itself (`0C033A00`).
- About 40 more are a second, shorter constructor beside one in use (the selection steps `iSelSub01` to `iSelSub05`, `iTalkObj`, `iSelTACrs`), or the constructor of a class that a routine in use sets up in place (`iUserTest8`, `9`, `C`, `D`, `krCamera`). The lines in our notes and `names_13.txt` say which.

## Asked for, but gone from the disc

The figures of the first story (`charascene`), Irohazaka for the attract film (`s_uha`), the recorded races `i_cgrec_adv` and `i_cgrec_test`, the models `select03` and `select05`, the sprites `select0302` and `adv_await1` to `3`, `intr_end` ([files](files/README.md)).

## Not unused, only hidden

- **Impreza STi Ver. V:** in the maker menu, lever down six times, up twice, then hold the brake past half and press VIEW CHANGE.
- **No boost against another player:** both hold the brake more than half down while the loading screen fades.
- **Lights off at night:** hold START for a second. **Rivals talk faster:** hold VIEW CHANGE. **Ranking during the demo:** lever down.
- **The board's serial number** on a test page: [hardware/diagnostics.h](hardware/diagnostics.h).

## What was not checked

Single pictures inside files the game does load, single sounds inside the packs it does load, and single objects in the course models. There may be more in there.
