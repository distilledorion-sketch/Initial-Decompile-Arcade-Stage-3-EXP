# The game's files

What the program expects on its disc, as far as its loading code shows, and what is really on it. The formats were read from an early, literal translation (not included) and then tried on the 2,194 files of a real disc
(960 packed files, all unpacked to the size they promise). No game file is included. For your own copy only.

The disc is an ordinary ISO 9660 image that lies 8 MB into the memory of the drive board. How a file is found and loaded is in [hardware/files](../hardware/files.h).

## Packed files: `.nz`

A name ending in `.nz` is unpacked while loading (`0C04E480`, `0C04E220`; the original calls the format NMZ).

| Bytes | Contents |
| --- | --- |
| 0 to 27 | A name (?), only printed |
| 28 to 31 | Size after unpacking, little-endian |
| 32 on | An ordinary zlib stream. The program contains zlib 1.1.3 |

`python3 unpack_nz.py FILE.bin.nz OUT.bin` does the same.

## Lines: course map and others

`0C0DE9A0` reads a file of points: a 32-bit count, a 32-bit number of values per point (2, 3 or 5; anything else is refused with "illigal path data type!"), then that many
floats per point.

## Course names

Files and the card use two letters per course. The first six are difficulties:

| Letters | Course | | Letters | Course |
| --- | --- | --- | --- | --- |
| `ez` easy | Myogi | | `uh` ultra hard | Irohazaka |
| `nm` normal | Usui | | `sy` | Shomaru |
| `hd` hard | Akagi | | `tu` | Tsuchisaka |
| `df` difficult | Akina | | (none on the card) | Akina in the snow |
| `vh` very hard | Happogahara | | | |

What each pair stands for is a guess (?); which course it belongs to follows from the order on the card (`0C1AC680`).

## Where things are

`/driveA/model/` holds models as pairs `NAME_pol` (shapes) and `NAME_tex` (textures), `/driveA/binary/` paths (`PATH_..`), collision meshes (`.._colli`) and camera lists (`y_camdata_CD.bin.nz`,
course and direction), `/driveA/sound/pack/` the engine sounds, `/driveA/vtxcolor/` the colours of the glow around strong drivers. The road mesh is described in [road](../road/README.md).

## On the disc, but never asked for

The names of the 2,194 files were compared with the texts in the program on 24 December 2026. These occur nowhere in it, so nothing loads them (dates are those on the disc). All this is the export disc, GDS-0033; the Japanese one was not compared. Only names and descriptions stand here, no contents.

| File | Date | What it is |
| --- | --- | --- |
| `path/s_sm_path.bin` | Oct 2003 | **An earlier line of Usui:** the same loop as `s_nm_path.bin`, 4,320 m instead of 4,242, about 27 m beside it on average, 23 m between its lowest and highest point instead of 52. There is no road to it |
| `sound/pack/PANIC.bin` | Nov 2003 | **A tune:** 15.4 seconds in a loop, about 124 beats a minute, three channels, eight sounds of its own that occur in no other file |
| `sound/pack/TAKUMI2.bin` | Nov 2003 | A second tune, 48 seconds. The program loads `TAKUMI1` and `TAKUMI3`; the name `TAKUMI2` stands only in a list for the developers |
| `model/selta/selta` | Nov 2002 | **The time attack menu of the second game**, 66 pictures: six courses with maps and photos, 31 cars, and "four passes run" (四峠走破), the attack on several courses in a row whose rules are still in the program ([time_attack](../time_attack/README.md)) |
| `model/raceover_v3/raceover_v3` | Oct 2003 | FINISH!!, You Win!!, You Lose..., TIME IS UP... in the style of the third game |
| `model/rival_bg/bgb02` to `bgb05` | Nov 2003 | Four backgrounds for a talk, at night, with a yellow glow from below. For the Bunta Challenge (?) |
| `model/loading/loadvs` | Jan 2003 | English: hold the brake to switch the speed boost off, both players must. The export version of the hint before a linked race |
| `model/ver_msg/ver_msg` | Aug 2002 | "This cannot be played in this version" |
| `model/v3sG00game2d/v3sG00game2d` | Nov 2003 | Three names for kinds of tuning, after Kawai and the men with the Evo V and the Evo VI; "fast forward with VIEW CHANGE" |
| `model/effect/rainmark/rainmark` | Jun 2002 | Three shapes: one bright stripe, two bright stripes with ragged edges (the trail of tyres on a wet road (?)), and a test picture in six colours |
| `model/moji/moji` | Sep 2001 | Four letters for sound words, drawn as in a manga |
| `model/color_cell/color_cell` | Sep 2001 | Paint colours and small signs of a garage menu, from the first game |
| `font/msg_NAME`, 32 folders | | **The Japanese lettering of the talks**, one file for each opponent with just the letters he needs, kanji too. This version writes all talks with the Latin `alphabet`; the call that makes the file name still hands in the opponent, but the name has no place for him any more (`0C0F5F40`). Five have a table that does not fit the pictures (`iketani`, `nakazato`, `nobuhiko`, `sudo`, `takumi`) |
| `font/kana`, `gasstand`, `lecture` | | The same for the letters of a name, the petrol station and the lesson after a time attack (the table of `lecture` does not fit either) |
| `sprite/select02`, `select06`, `select07` | Nov 2003 | "Choose a maker" and scraps of other menus |
| `sprite/actselect`, `continue_coin`, `selta` | Nov 2003 | Copies of pictures the game loads from other files: the bar and the heading of "Continue?", the headings of the course menus |
| `model/optcmn/optcmn` | Mar 2004 | Names of the kinds of tuning and the emblems of the makers of parts; the emblems are the same as in `gasstand` |
| `carmdllist/test_trueno.bin`, `lod/k_ez_lodarea.bin` | Oct and May 2001 | Working files of the first game, the oldest on the disc |
| `path/*_area.bin`, `binary/j_env_dot*`, `vtxcolor/spb_vtx.bin`, `font/partskana`, `sprite/test` | | Data and test pictures nobody needs |

Asked for only by parts of the program that never run:

| File | Date | What it is |
| --- | --- | --- |
| `model/s_ranking/s_ranking` | Oct 2002 | **The ranking page of the second game:** 31 cars, six courses, day and night, "normal" and "tuned", and 四峠走破, the attack on four passes. Only `ARanking` loads it, and nothing makes one |
| `model/loading/load09` | Feb 2004 | **A finished loading picture,** Takumi and the Trueno at a petrol station with ESSO signs. The program turns number 9 into number 10 ([loading/scenes.h](../loading/scenes.h)) |
| `model/mangasmoke/mangasmoke` | Jan 2002 | Smoke for the manga page of the developers' "Test Run" ([devtools](../devtools/README.md)) |
| `binary/k_light_test4` | Oct 2003 | The mesh for the headlights' light on walls ([cars/headlights.h](../cars/headlights.h)) |

Everything unused in one place: [../UNUSED.md](../UNUSED.md).

## Asked for, but not on the disc

- `charascene`, the opponent as a figure, for the first draft of the story ([story/first_draft.h](../story/first_draft.h)). So those screens could not be shown any more.
- `course/s_uha`, Irohazaka for the attract film.
- The recorded races `i_cgrec_adv` and `i_cgrec_test`.
- `sprite/adv_wait/adv_await1` to `3`, the background of the two pages that wait for a second player (`AAdvWait`, `AAwaiting`). Their countdown, `model/adv_wait`, is there.
- `differase`, `interrupt/intr_end`, `selchallenge`, the models `select03` and `select05`, `sprite/select0302`.
