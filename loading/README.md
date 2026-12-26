# Loading: from the last menu to 3-2-1

What is prepared before something can be shown, in which order, and what it needs.

| File | What it explains | Original | Compared in |
| --- | --- | --- | --- |
| [scenes](scenes.cpp) | The loading screen and its pictures, building a recorded race step by step, models that several menus share | `0C090040`, `0C07C2E0`, `0C186C00`, `0C16CD20`, `0C0E49A0`, `0C1BB720` | `loading_scenes_test` |
| [race](race.cpp) | The order in which a race is put together, the grid, the look of both cars, number plates, titles of recordings, engine sounds, the first moment of each phase | `0C061B00`, `0C0625E0`, `0C062FA0`, `0C0634E0`, `0C066880`, `0C0C3E20`, `0C05BBE0` | `loading_race_test` |
| [course](course.cpp) | The files of a course, for every version, and loading them now or in the background | `0C042700`, `0C03A380`, `0C03B120`, `0C19C660` | `loading_course_test` |
| [cameras](cameras.cpp) | The 14 kinds of camera a file can ask for, and the file itself | `0C0AA000`, `0C0ABFA0`, `0C0ACBA0`, `0C192280` | `loading_cameras_test` |

## The story

**1. A picture.** The last menu is closed and one of the loading pictures fades in, for half a second. Story, time attack and Bunta Challenge draw it by lot; two cabinets show the
same one, chosen by the host. There are thirteen. Number 12 belongs to the last race against Takumi alone, and **number 9 is never shown**: whoever asks for it gets number 10.
It is on the disc, finished and in colour: Takumi and the Trueno at a petrol station with ESSO signs, which may be the reason (?).

**2. The game stands still.** Three updates after the picture is clear, everything is loaded in one go, inside a single update. No animation could run here, which is why it is a still
picture. `build_race()` has the order, and the original reported each step to its developers:

| Step | Original's text | Why here |
| --- | --- | --- |
| The course: shapes, textures, road mesh, driving lines, path | `^^^^^raceload^^^^^`, `[course loaded : DIR %d ]` | Everything else asks it something |
| Both cars are put on the grid, and the driving starts from zero | `DEBUG ST VEC.` (two cabinets) | The course knows its start |
| The two car models with parts, colour and number plate | `[car loaded]` | They ask where they stand. At night they also get each other's lamps |
| Views and cameras | `[camera set]` | They need the player's car |
| Headlights, auras, reflections | `[ando-fx set]` | They hang on cars and course |
| The race display | `[2D set]` | |
| Smoke, leaves, skid marks (fifty pieces), highlights | `[tire effect set]` | |
| Two recordings are opened and get their title; time limit and counters | `[race set]` | See `rules/setup.cpp` |
| Events along the course | `[event set]` | |
| The title picture: the opponent, his name and wins, or the record to beat | | |
| **Sixty updates of driving with nobody at the wheel** | | The cars sink into their springs. Without this they would drop at the first picture |

**3. Off we go.** The picture fades out for half a second. When the race takes over (`^^^^^racestart^^^^^`, `0C05FAE0`) it still loads two things, the sounds of your engine and of the
turbo (`[sound set]`), and reads once whether the boost for the car behind was voted off. If no loading screen has built the race, it is built here. Four seconds of standby follow, in which two cameras slide past the grid ([rules/race_flow.cpp](../rules/race_flow.cpp)).
Then **3-2-1**: the signal starts, the view is the one of the last race, the mirror is there only in the driver's view, and the music begins four updates later. Only when the race phase
begins do both cars get the flag that lets them move. At the finish the driver loses control at once.

In updates from the grid on: 60 of settling, 241 of standby (the accelerator is dead for the first 20), one in which the countdown puts up its signal, 180 of 3-2-1. The 482nd is GO, and one update later both cars move.
- **Revs before GO do nothing.** From idling to the limiter, all 35 cars are in the same place five seconds later, to the millimetre; automatic or manual, plain or tuned engine. There is no perfect start.
- **On Shomaru one way both cars are put a metre under the road.** The height in the table of the grid is wrong; the settling lifts them before the first picture. On Tsuchisaka one way your car
  starts 26 centimetres too high.

## Where each car starts

- **Side by side, with no head start.** The two places are 2.5 metres apart on Shomaru, 4.3 on Usui, about 3 elsewhere. The largest difference in length is 12 centimetres (Akina uphill).
- Against the computer **you stand in the right lane**, the opponent in the left one. Alone, in a time attack, you get the left lane; in an all-course attack the right one.
  (Right and left follow from the names of the course's edge files, `_l` and `_r`.)
- With two cabinets **the one with the lower number is on the left**, whoever is the host.

## The cars

- **Your number plate comes from your name.** The five digits are a scrambled sum of its letters (`number_plate`), so the same name has the same plate on every cabinet and every card.
  The opponents have fixed plates in a table; Takumi's is 13-954 with every car he drives in the story.
- **Wataru is the only opponent who changes his car:** in the rain, which means from the second race on, it has another bonnet.
- **The driver of the Evolution V has a driving line of his own**, number 1 of his course. Everybody else follows number 0.
- The body is drawn a second time with reflections, except in the rain.
- The engines of the 35 cars come from 12 files; cars with the same family of engine share one. The AE86 with a racing engine has a thirteenth to itself (car 35 in the list).
  The turbo is a separate file and is always loaded, even for cars without one.

## The files of a course

Names follow a pattern. `CC` stands for the course's letters ([files](../files/README.md)), a leading letter such as `k_` or `s_` for whoever made it (?).

| What | Name | Notes |
| --- | --- | --- |
| Road and landscape | `model/course/k_CC/CC_pol`, `CC_tex` | `CC2_pol` at night **and on every rainy day**, but always with the textures of the day. Long courses are cut in three: `_a`, `_b`, `_c`, one texture file for all |
| The sky | `CC_etc_f_pol`, `CC_etc_r_pol` and `_tex` | A dome around the course, 4 km across and 7 km on Happogahara. `f` fine, `r` rain; the night has its own in the folder of the night. Myogi at night and Happogahara have a second, plainer sky for the mirror. Start, goal, signs and trees are pieces of the course itself |
| The course as a strip | `path/k_CC_path.bin`, `_l.bin`, `_r.bin` | middle, left and right edge. Progress, lap, wrong way |
| The ground | `binary/k_CC_colli_0.bin.nz`, `_1` | one per direction; one for both on the rings Myogi and Usui |
| The opponent's lines | `binary/PATH_CC` + `i_0`, `i_1`, `o_0`, `o_1` `.bin` | two each way |
| Reflections on the paint | `envtex/y_eff_env_CC_d_t.bin` | `d` day, `n` night; `t b l r` above, below, left, right. Happogahara always uses the night |
| Cameras beside the road | `binary/y_camdata_CD.bin.nz` | course number and direction |

Akina in the snow has its own models and textures and its own lines for the opponent (`PATH_as`), but Akina's ground, path, cameras and reflections: **the paint shows Akina without snow.**
Happogahara has one set for day and night. On Tsuchisaka the two ground files are numbered the other way round.

## "Is the file here yet?"

For a race nobody asks. While something else is on the screen (films, replays, live pictures) files are read in the background, and each part is asked once per update. The original has a
class for being asked, `ACheckLdBG_IF` ("check: loaded in the background" (?)). These can answer: `AModel`, `ARamModel`, `ACourse`, `CAIniDCourse` and `CAIniDPath` (path),
`ADrivePath` (the opponent's lines), `AEnvMgr` (reflections), `ACrows`. The answer is 0 not yet, 1 here, 2 or 3 an error. **An error is printed as `BREAK` and otherwise treated as "not yet"**,
so a scene with a missing file waits for ever. In the attract mode the screens before it simply stay.

Every one of these machines does the same: start one thing, wait for it, start the next. Nothing is loaded side by side unless the table says so.

| Machine | In this order |
| --- | --- |
| `ACourse...` (`continue_loading`) | shapes a, b, c; signs; then ground, four lines and path together |
| `iADemo` `0C0E49A0` (`continue_scene`) | course; one car after the other; parts and colours; reflections |
| The film `0C0E5B60` | `iADemo`, then the recording, its parts and its cameras, one by one |
| `ADemo` `0C0459C0`, an old demo that nothing creates ([attract/SHOW.md](../attract/SHOW.md)) | course; Takumi, Ryosuke, Keisuke and Sudo, one by one; three files together |
| Replay of the last race `0C0E8900` | title of the recording; `iADemo`; the course's cameras. The recording itself is still in memory |
| `ARelay` `0C06EFC0`, the other cabinet's race, live | a title made from the other cabinet's message; `iADemo`; the cameras. The cars then follow the messages |
| `AEnvMgr` `0C049980` | four strips one by one, then the picture that is painted |
| Loading screen (`update_loading_screen`) | fade in, load, fade out; two cabinets wait for each other before and after (`versus/link.h`) |
| Ending `0C0EA9C0` | nothing in the background: the title of the second recording, course, cars, cameras, all at once |

`0C16D020` puts the picture that all loading screens have in common on the screen (`loadcmn`).

**Models shared by menus** (`krSelMgr`): 33 models with a count of users. The first user loads, the last one unloads. At every change of scene all of them leave the memory but keep their
counts, and come back when somebody asks for them. That keeps the memory free for a course while the menus still own their pictures.

## Replays need a title

A recording holds only movements, so the game notes beside it which course, weather, cars and parts it belongs to (`RecordingTitle`). For an opponent from the story it notes only who he is.
**A mistake:** in the Bunta Challenge the title asks for the level by course number. Akina in the snow is number 8, one past the end of the list. That word is always 0 (the defaults made in `0C1348A0` have 0 there, every session starts as a copy of them, and no routine writes it), so
the replay of a race on the snow shows Takumi's Trueno where Bunta's Impreza was. (Read from the code and compared; nobody has watched it.)

## Cameras

Camera files hold numbered kinds, so a file can mix them freely: how many, each with its length, then where on the course each one is on. The order of the kinds and their class names are in
[cameras.h](cameras.h), what they do in [camera](../camera/README.md). Cameras for menus, for the start and for the developers are not in the list; scenes make those themselves.

## Left over from development

These were read, not compared with a test.

- **A manga effect** (`0C0D60E0`): the player's car is drawn into two pictures of 512 by 256 points with drifting smoke (`iMangaSmoke`), the two alternate every five updates, fourteen times, and
  the last one is turned to grey like a page of a manga. Every course and direction has two cameras for it. Only `iTestRun` creates it, the "Test Run" of the developers' menu.
- `iTestRun` also plays `i_cgrec_test.bin`, a recording that no other scene uses.
- `iUserTestF` (`0C153C40`) and `mBuntaChallengeTest` (`0C1B1FE0`) are the story and the Bunta Challenge for testing: every opponent can be chosen, twice in a row; all of Bunta's levels start at 0.
- `0C0B8A60` joins 27 recorded pieces (`i_reccg_adv_00` to `_26`) into one long recording, for the camera editor. `0C0BE080` looks for a moment in it, but
  compares with bytes that it has just filled with the character `0` instead of the number 0, not with the car's frame, which it copies somewhere else (page 0C0BC000.txt). `0C0A87C0`, two cameras that circle a place one after the other: no caller was found.

## Left out

Creating and deleting objects, clean-up after errors, the packing of files, the developers' tools above, what a title picture looks like, and the message that tells the other cabinet who is
loading (`share_car` in [versus/link.h](../versus/link.h)).
