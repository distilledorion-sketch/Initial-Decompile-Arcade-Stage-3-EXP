# Verification

`sh4_test_cpu.h` executes routines straight from the original program image. A test puts the same memory in front of the
original and the readable version and requires every byte they leave behind to match. It is a test tool only: it has no
graphics, sound, devices or timing, and it does not run the game. The program image is not included; supply your own.

```
cd verify
sh build.sh race_test OUT ../race/race.cpp ../race/collision.cpp ../driving/driving.cpp ../rival/rival.cpp ../contact/contact.cpp ../road/road.cpp
OUT/race_test idas3_main_0C020000.bin 150000

python3 mutants.py ../driving/driving.cpp driving_test.cpp idas3_main_0C020000.bin OUT
```

Every test prints its options when run without arguments. Needs g++ and an x86 CPU with FMA. Build output belongs outside this
folder. Where a test needs other source files, name them after the output folder as above, or in `EXTRA` for `mutants.py`.

The first line of each test names the exact source files. [tests.txt](tests.txt) lists every test, and `../tools/all_tests.py` builds and runs them all.

| Test | Compares | Sources it needs |
| --- | --- | --- |
| `race_test` | A whole race update, with sounds | all of them |
| `driving_test` | The player's driving | `driving` |
| `rival_test` | The rival | `rival`, `road` |
| `contact_test` | Road contact, jumps and walls | `contact`, `road` |
| `collision_test` | Two cars touching | `race/collision.cpp` |
| `road_test` | Road and wall queries | `road` |
| `rules_test` | Progress, clocks, checkpoints, goal, versus levels | `rules` |
| `finish_test` | Countdown, results, the card's records | `rules` |
| `flow_test` | The main loop, the five phases, the race display | `rules` |
| `story_test` | Opponents, points, weather, order of scenes, section times | `story/rivals.cpp`, `story/screens_result.cpp` |
| `script_test` | The dialogue language, with made-up scripts | `story/script.cpp` |
| `garage_test` | The points are banked, then the shop after a race, all 35 cars | `garage`, `story/screens_result.cpp` |
| `setup_test` | Preparing a race | `rules/setup.cpp` |
| `records_test` | Rankings and record passwords | `records` |
| `engine_sound_test` | Engine, turbo, valve, misfiring, and which cars have them | `sound/engine_sound.cpp` |
| `tyre_sound_test` | The squeal | `sound/tyre_sound.cpp` |
| `wheel_test` | Force feedback | `controls` |
| `startup_test` | The outermost loop | `startup` |
| `attract_test` | What is shown while nobody plays | `attract` |
| `tyre_effects_test` | Smoke, spray, dust, skid marks | `effects` |
| `cup_test`, `aura_test` | The cup of water, the glow around strong drivers | `display` |
| `glare_test` | Headlights shining into the camera | `effects/glare.cpp` |
| `screens_selection_test` | Menus: mode, maker, car, gearbox, tuning course, course, opponent | `story/selection.cpp` |
| `screens_after_race_test` | Win and lose screens, "Continue?", the next race | `story/screens.cpp` |
| `screens_result_test`, `screens_lesson_test`, `screens_ending_test`, `screens_name_test` | Counting points, advice, endings, name entry | `story` |
| `bunta_challenge_test` | Bunta Challenge | `bunta` |
| `sequence_session_test`, `sequence_menus_test` | What follows what in a play; every menu and jump | `sequence` |
| `credits_test` | Coins, credits, three "Continue?" screens, GAME OVER | `credits` |
| `cards_counter_test` | Buying, replacing and checking a card | `cards/counter.cpp` |
| `leftovers_test` | The last routines without source | `leftovers` |
| `display_race_test`, `display_setup_test` | The race display and its start signal, picture by picture | `display/race_display*.cpp` |
| `display_map_test`, `display_advice_test` | The course map; the three bends the game watches in a time attack | `display/course_map.cpp`, `advice_map.cpp` |
| `light_trails_test` | Glowing tail lamps with streaks | `effects/light_trails.cpp` |
| `reflection_test` | The reflections on the paint, point by point | `effects/reflection.cpp` |
| `sun_test` | The flare of the sun in the lens | `effects/sun.cpp` |
| `backfire_test` | Flames from the exhaust | `effects/backfire.cpp` |
| `smoke_test`, `skid_marks_test` | Smoke from the wheel to the picture; the bands of the skid marks | `effects/smoke.cpp`, `skid_marks.cpp` |
| `screens_colour_test` | 20,000 menus, 4.4 million updates | 406 | 40 of 41 |
| `screens_upgrade_test` | The pages for a tuning step and an engine level | `story/screens_upgrade.cpp` |
| `scenery_course_test` | Which pieces of 15 course models are shown, in the picture and in the mirror | `scenery/course_view.cpp` |
| `scenery_light_test`, `scenery_trees_test`, `scenery_crows_test` | Light and fog; which trees are drawn; the crows over Myogi | `scenery` |
| `scenery_rain_test`, `scenery_leaves_test` | Rain, snow, spray, lamps on the wet road; leaves | `scenery` |
| `scenery_light_row_test` | The lights that fall on one object: a new row, adding a light, handing a row or a list to the graphics chip | `scenery/lamps.cpp` |
| `panels_font_factory_test` | Making a Japanese font: which letters of a text it loads, their sizes and shape | `panels/text.cpp` |
| `attract_show_film_test`, `attract_show_station_test`, `attract_show_screens_test` | The attract film, the petrol station, notices, titles and logos | `attract` |
| `time_attack_test`, `time_attack_course_test`, `time_attack_ranking_test` | A time attack, its course menu, ranking screens | `time_attack` |
| `versus_link_test`, `versus_session_test`, `versus_lobby_test`, `versus_cable_test`, `versus_screens_test` | Two cabinets: shared clocks and lines, joining, waiting, the cable's protocol, screens | `versus` |
| `camera_kinds_test`, `camera_director_test`, `camera_replay_test` | 18 kinds of camera, which one is used when, recordings | `camera` |
| `cars_drawn_test`, `cars_headlights_test`, `cars_street_lights_test` | Car parts as drawn, light on road and walls, street lamps | `cars` |
| `cards_data_test`, `cards_stripe_test`, `cards_session_test`, `cards_name_test`, `cards_cabinet_test` | The card's contents, the magnetic stripe, a session with the reader, forbidden names, the cabinet's own memory | `cards` |
| `devtools_value_page_test` | The camera tool's page of numbers | `devtools/value_page.cpp` |
| `devtools_camera_shots_test` | The camera tool's shots, its lists of cameras and its files | `devtools/camera_shots.cpp`, `camera/director.cpp`, `camera/camera.cpp` |
| `devtools_camera_tool_test` | The camera tool itself: first page, hand camera, recorder, editor | `devtools/camera_tool.cpp`, `devtools/camera_shots.cpp`, `devtools/value_page.cpp`, `camera/director.cpp` and others |
| `devtools_window_menu_test` | The developer menu | `devtools/window_menu.cpp` |
| `devtools_test_screens_test` | Seven test screens of the developer menu | `devtools/test_screens.cpp` |
| `devtools_conditions_test` | The pages of choices before three of them | `devtools/conditions.cpp` |
| `devtools_manga_test` | The manga page of "Test Run" | `devtools/manga.cpp` |
| `road_old_path_test` | The older road, a line with two edges | `road/old_path.cpp` |
| `cards_old_formats_test` | The layout of the cards of the first and second game | `cards/card.cpp`, `cards/course_times.cpp` |
| `hardware_diagnostics_test` | The code for the board numbers, the switch that freezes the game, the page of loads | `hardware/diagnostics.cpp` |
| `sequence_turns_test` | How the parts of a list take turns | `sequence/turns.cpp` |
| `sequence_lists_test` | How those lists lie in memory: putting parts in, taking them out, closing all | `sequence/lists.cpp` |
| `screens_opening_test` | The first moment of every menu before a race | `story/opening.cpp` |
| `sequence_starts_test` | What every screen starts with: clock, sounds, tune, cursor, news for the other cabinet | `sequence/starts.cpp` |
| `time_attack_opening_test` | The same for the time attack | `time_attack/opening.cpp` |
| `versus_opening_test` | The same for two cabinets | `versus/opening.cpp` |
| `sequence_race_part_test` | The four screens around a race | `sequence/race_part.cpp` |
| `panels_talk_files_test` | The files of a talk | `panels/talk_files.cpp` |
| `camera_shots_test` | How every class of camera takes a shot; the cameras steered by hand | `camera/shots.cpp`, `camera/by_hand.cpp` |
| `startup_program_test` | The loop of the program and the settings of the test menu | `startup/program.cpp` |
| `attract_first_screens_test` | "Only for Japan" and the first title, with two cabinets | `attract/first_screens.cpp` |
| `screen_updates_test` | Small updates of eight screens | `attract/card_cleaning.cpp`, `rules/events.cpp`, `credits/letters.cpp`, `controls/endurance.cpp` and others |
| `story_first_draft_test` | The unused text screens of the story | `story/first_draft.cpp` |
| `attract_relay_test` | What lies over the live picture of the other cabinet's race | `attract/relay.cpp`, `cars/assembly.cpp`, `models/model_file.cpp` |
| `attract_scenes_test` | Smoke, marks, leaves and light in replays and films | `attract/scenes.cpp`, `scenery/leaves.cpp` |
| `attract_station_page_test` | The petrol station's page | `attract/station_page.cpp` |
| `panels_title_test` | The title before a race | `panels/title.cpp`, `panels/numbers.cpp` |
| `panels_sprites_test` | Picture sheets and numbers made of sprites | `panels/sprites.cpp` |
| `panels_lesson_table_test` | The numbers of the driving lesson | `panels/lesson_table.cpp`, `panels/lesson.cpp`, `panels/numbers.cpp`, `display/advice_map.cpp` |
| `panels3d_showroom_test` | The car on the pages of the menus | `panels3d/showroom.cpp`, `models/matrices.cpp` |
| `panels3d_small_pages_test` | The page of a chosen course, the waiting page, two questions about the card | `panels3d/small_pages.cpp` |
| `versus_break_in_test` | "A challenger has come" | `versus/break_in.cpp` |
| `display_cup_and_glow_test` | How the cup and the glow are drawn | `display/cup_and_glow.cpp`, `panels/sprites.cpp` |
| `display_race_picture_test` | The order in which a race's picture is drawn | `display/race_picture.cpp` |
| `smoke_drawn_test` | Where a wheel's smoke hangs | `effects/smoke_drawn.cpp` |
| `models_edit_test` | Changing compiled models | `models/edit.cpp`, `models/model_file.cpp` |
| `scenery_shade_test` | How much daylight the cars get | `scenery/shade.cpp` |

Roads, walls and driving lines in the tests are made up ([test_course.h](test_course.h)), so no course data is needed or included.

`mutants.py` checks the tests themselves: it changes one number or comparison at a time and expects a failure every time.
`unreached.py` lists original instructions that a test never executed.

## Results

### driving_test (24 December 2026)

- 1,000,000 random states and 2,000,000 consecutive driving updates (about nine hours at 60 per second), using seeds 101 and
  202: every byte identical. All 35 cars, all 18 course directions, wet and dry, automatic and manual.
- The original's helper routines ran for real. Nothing was stubbed.
- 3,013 of 3,027 reachable instructions executed. The other 14 are safety clamps that valid inputs cannot trigger:
  12 re-check steering and pedals already limited, one re-checks a value the routine has just cleared, and one limits the
  automatic to sixth gear.
- 322 deliberate mistakes tried, 313 caught. The other nine were checked by hand and cannot change a result. Four examples:
  a pedal threshold moved between two cabinet steps, a seventh gear, a second route to first gear, and height on two vectors
  whose heights multiply to zero.

After later edits (names, and one sign of zero) the final source passed again: 500,000 random states and 1,000,000 updates.

### The rest of the race (24 December 2026)

Every comparison below was byte-identical.

| Test | Final run | Original instructions reached |
| --- | --- | --- |
| `race_test` | 300,000 updates with 5,316 car contacts, 1,106 wall hits, 1,756 jumps and 1,348 gutter runs | about 12,800, helpers included |
| `rival_test` | 200,000 random states and 200,000 consecutive updates | 2,923 of 2,944 |
| `contact_test` | 120,000 updates | 1,982 of 1,985 |
| `collision_test` | 400,000 car pairs, 231,466 touching | 1,439 |
| `road_test` | 1,000,000 queries, 44,950 of them hitting a wall | 1,294 |

Deliberate mistakes: 566 tried in these five source files, 536 caught, 10 did not compile. The other 20 were judged by hand:

- 14 cannot change a result for a real car, or only read past the end of a list.
- 4 move a limit of 10 on the wall push, which four corners of a real car cannot reach.
- 1 shortens the longest path the wall search follows from 100 triangles to 99. A car would have to cross 100 in one update.
- 1 moves the crash sound's threshold of 0.0001 by one percent.

What the tests do not show: the original's private workspace (matrix stack, visited triangles, collision records) is not
compared. Two hardware instructions, FIPR and FTRV, are approximate on the real machine and exact here, on both sides.

### rules_test (24 December 2026)

300,000 updates with 322 goals, 307 time extensions, 459 time-outs, 4,263 wrong-way signs and 315 races given up, plus 300,000
versus results: every byte identical. Deliberate mistakes: 236 tried, 216 caught. The other 20 were judged by hand. Most cannot
change a result. Four are not really tested: wrapping a negative segment number, which the game never asks for (2), and exact
ties in the wrong-way sign's counters (2).

Not covered here: races between two cabinets (`versus_link_test`, and whole races with `tools/finish_drive.py ... linked`). The original's message objects, memory allocator and sound calls are not run; the
test records that they were asked for, and in what order.

### finish_test and flow_test (24 December 2026)

- `finish_test`: the whole countdown and 200,000 race results.
- `flow_test`: 300,000 updates of the loop, each phase and the display, including 8,305 blind attacks, 24,791 oil crashes and
  38,667 new records.

Every byte identical. The phases mostly call other code, so the test also requires the same calls in the same order, with the
same arguments ([calls.h](calls.h)). Deliberate mistakes: 308 tried, 294 caught, 5 did not compile. The other 9 cannot change a
result, except one that moves the 5 m of the blind attack by one percent, which no test case is close enough to notice.

Not covered: drawing and sound routines are replaced, so only the calls to them are checked. Waiting for a second cabinet in the
standby and finish phases is not covered.

### story_test, script_test and garage_test (24 December 2026)

Every byte and every call identical.

| Test | Final run | Deliberate mistakes caught |
| --- | --- | --- |
| `story_test` | 200,000 cases of each rule | 99 of 104; 2 did not compile, 2 cannot matter, 1 moves a price of 4,000 by one point |
| `script_test` | 60,000 scripts read in 640,883 steps | 76 of 82; 5 were in a table that later runs test better, 1 cannot matter |
| `garage_test` | 200,000 visits | 123 of 138; 12 did not compile, 3 need every random try to hit a part the car already has, or cannot matter |

Not covered in any test: NaN and infinite inputs, angles beyond about two billion radians, and values changed by something else in the
middle of an update.

### Records, sound, wheel, startup, attract, effects, display (24 December 2026)

All byte-identical. "Reached" counts original instructions in the routine and its helpers.

| Test | Final run | Reached | Deliberate mistakes caught |
| --- | --- | ---: | --- |
| `records_test` | 5,000 rounds of entering times and making and reading passwords | 2,094 | 165 of 179 that compiled |
| `engine_sound_test` | 5,000 drives of 300 updates, 200,000 choices of equipment | 1,181 | 229 of 262 |
| `tyre_sound_test` | 300,000 updates | 230 | 34 of 38 |
| `wheel_test` | 300,000 updates | 580 | 83 of 85 |
| `startup_test` | 200,000 updates | 252 | 13 of 13 |
| `attract_test` | 300,000 updates | 1,418 | 66 of 67 |
| `tyre_effects_test` | 300,000 updates | 1,300 | 74 of 81 |
| `cup_test` | 500,000 updates | 311 | 53 of 54 |
| `aura_test` | 20,000 pairs of drivers | 443 | 18 of 18 |

The mistakes that were not caught cannot change a result, are out of reach of valid inputs, or, in `engine_sound_test`, concern the rare misfiring and thresholds that the
short run used for this check did not reach. The full run does reach them.

### Screens, Bunta, time attack, versus, cameras, cars, cards (24 December 2026)

All byte-identical. "Reached" is original instructions, helpers included; helpers are shared, so the numbers do not add up.

| Test | Largest final run | Reached | Deliberate mistakes caught |
| --- | --- | ---: | --- |
| `screens_selection_test` | 100,000 menus, 5.5 million updates | 4,166 | 292 of 294 |
| `screens_after_race_test` | 100,000 races, 21 million updates | 4,575 | 106 of 109 |
| `screens_lesson_test` | 300,000 | 848 | 30 of 36 |
| `screens_ending_test` | 2,000 endings | 490 | 42 of 43 |
| `screens_result_test` | 100,000 results | 752 | 56 of 56 |
| `screens_name_test` | 100,000 names | 945 | 56 of 58 |
| `bunta_challenge_test` | 100,000 challenges | 987 | 31 of 31 |
| `time_attack_test` | 200,000 | 2,960 | 143 of 149 |
| `time_attack_course_test` | 1,000,000 | 438 | 16 of 16 |
| `time_attack_ranking_test` | 2,000,000 | 356 | 39 of 39 |
| `versus_link_test` | 200,000 | 3,107 | 126 of 132 |
| `versus_session_test` | 600,000 updates | 2,495 | 81 of 81 |
| `versus_screens_test` | 200,000 | 1,884 | 46 of 46 |
| `versus_lobby_test` | 500,000 | 943 | 28 of 28 |
| `versus_cable_test` | 60,000 | 1,387 | 64 of 67 |
| `camera_kinds_test` | 200,000 shots, 4.8 million updates | 9,732 | 172 of 175 |
| `camera_director_test` | 60,000 lists of 40 steps | 3,867 | 54 of 55 |
| `camera_replay_test` | 50,000 tapes | 883 | 60 of 60 |
| `cars_drawn_test` | 120,000 cars | 3,135 | 163 of 165 |
| `cars_headlights_test` | 34,000 beams on the real road code | 2,076 | 18 of 18 |
| `cars_street_lights_test` | 400,000 updates | 925 | 28 of 32 |
| `cards_data_test` | 110,000 cards | 5,156 | 334 of 345, two files |
| `cards_stripe_test` | 100,000 stripes and old cards | 2,701 | 164 of 177, two files |
| `cards_session_test` | 300,000 steps and prints | 4,405 | 295 of 299, two files |
| `cards_name_test` | 300,000 updates | 949 | 98 of 100 |
| `cards_cabinet_test` | 100,000 | 3,071 | 188 of 201 |
| `sequence_session_test` | 200,000, 2.6 million comparisons | 2,431 | 71 of 71 |
| `sequence_menus_test` | 2,000,000 | 6,986 | 120 of 120 |
| `credits_test` | 200,000, 2.2 million comparisons | 2,867 | 69 of 72 |
| `cards_counter_test` | 300,000, 2.7 million comparisons | 2,338 | 181 of 181 |
| `leftovers_test` | 100,000 | 1,465 | 16 of 16 |
| `display_race_test` | 1,000,000 | 6,525 | 166 of 174 |
| `display_setup_test` | 1,000,000 | 929 | 23 of 23 |
| `display_map_test` | 400,000 | 2,538 | 48 of 49 |
| `display_advice_test` | 1,000,000 | 1,610 | 69 of 70 |
| `light_trails_test` | 1,000,000 | 1,721 | 50 of 50 |
| `reflection_test` | 20,000 pictures, 80,000 updates | 2,678 | 153 of 164 |
| `sun_test` | 300,000 | 384 | 17 of 20 |
| `backfire_test` | 300,000 | 585 | 38 of 39 |
| `smoke_test` | 1,500 trails of 110 updates | 2,222 | 78 of 85 |
| `skid_marks_test` | 6,000 marks, 2 million updates | 1,552 | 27 of 29 |
| `screens_upgrade_test` | 20,000 pages, every update | 717 | 67 of 70 |
| `scenery_course_test` | 1,000,000 | 10,257 | all 440 tried; the few not caught cannot matter |
| `scenery_rain_test` | 100,000 | 3,156 | 152 of 156 |
| `scenery_leaves_test` | 100,000 | 2,024 | 75 of 86 |
| `scenery_trees_test` | 1,000,000 | 1,770 | 43 of 57, then 4 lines simplified |
| `scenery_light_test` | 1,000,000 | 767 | 17 of 18 |
| `scenery_crows_test` | 1,000,000 | 203 | 13 of 13 |
| `scenery_light_row_test` | 300,000 | 384 | 13 of 13 |
| `attract_show_film_test` | 1,000,000 | 1,235 | 54 of 59, then the test was widened |
| `attract_show_station_test` | 1,000,000 | 711 | 29 of 29 |
| `attract_show_screens_test` | 1,000,000 | 1,026 | 65 of 69 |
| `loading_race_test` | 200,000 races and files | 5,247 | 100 of 109, the rest cannot matter |
| `loading_course_test` | 200,000 cases, 72 sets of files | 4,935 | 27 of 29 |
| `loading_cameras_test` | 1,000,000 files, 6 million cameras | 2,810 | 20 of 22 |
| `loading_scenes_test` | 500,000 | 1,702 | 32 of 34 |
| `hardware_card_reader_test` | 2,000,000 | 2,650 | 236 of 240 |
| `hardware_card_tests_test` | 5,000,000 | 1,390 | 47 of 47 |
| `hardware_files_test` | 1,000,000 | 2,281 | 77 of 81 |
| `hardware_sound_test` | 2,000,000 | 2,076 | 155 of 159 |
| `hardware_network_test` | 5,000,000 | 691 | 42 of 42 |
| `hardware_cabinet_test` | 1,000,000 | 743 | 73 of 79 |
| `driving_start_test` | 200,000 starts | 1,056 | 134 of 136 |
| `models_file_test` | 120,000 shapes | 2,557 | 185 of 191 |
| `models_textures_test` | 100,000 | 2,240 | 166 of 180 |
| `models_set_test` | 250,000 | 848 | 14 of 14 |
| `models_matrices_test` | 600,000 | 681 | 31 of 33 |
| `cars_assembly_test` | 110,000 choices, 27,500 cars | 3,879 | about 326 of 339 |
| `cars_shadow_test` | 500,000 | 2,879 | 57 of 58 |
| `cars_viewer_test` | 400,000 | 3,659 | 140 of 154 |
| `panels_numbers_test` | 3,000,000 | 1,316 | 118 of 122 |
| `panels_results_test` | 2,000,000 | 3,405 | 167 of 172, then a parameter nothing used was removed |
| `panels_parts_test` | 3,000,000 | 2,399 | 169 of 175 |
| `panels_talk_test` | 1,500,000 | 2,054 | 162 of 163 |
| `panels_text_test` | 300,000 | 1,996 | about 71 of 74 |
| `panels_font_factory_test` | 20,000 | 737 | 33 of 35; the other two cannot matter |
| `panels_card_test` | 1,000,000 | 9,781 | about 355 of 360 |
| `panels_rankings_test` | 400,000 | 1,284 | 127 of 132 |
| `panels_lesson_test` | 1,000,000 | 2,087 | 99 of 104 |
| `panels_questions_test` | 2,000,000 | 2,267 | 116 of 118 |
| `panels_password_test` | 1,000,000 | 504 | 30 of 33 |
| `panels_menus_test` | 1,000,000 | 948 | 47 of 47 |
| `versus_pages_test` | 400,000 | 6,708 | 223 of 229, the rest cannot matter |
| `panels3d_choices_test` | 1,000,000 pictures | 3,887 | 371 of 379, the rest cannot matter |
| `panels3d_courses_test` | 1,000,000 pages | 2,102 | 270 of 285, the rest cannot matter |
| `panels3d_tuning_test` | 500,000 pages | 2,081 | 193 of 197 |
| `devtools_value_page_test` | 3,000,000 | 371 | 44 of 50 |
| `devtools_camera_shots_test` | 300,000 | 2,057 | 62 of 66 |
| `devtools_camera_tool_test` | 2,000,000 | 2,863 | 63 of 66 |
| `devtools_window_menu_test` | 3,000,000 | 481 | 52 of 55 |
| `devtools_test_screens_test` | 2,000,000 | 1,407 | 59 of 59 |
| `devtools_conditions_test` | 400,000 | 2,674 | 55 of 55 |
| `devtools_manga_test` | 2,000,000 | 591 | 48 of 49 |
| `road_old_path_test` | 1,000,000 | 1,182 | 35 of 39 |
| `cards_old_formats_test` | 200,000 | 2,341 | 55 of 56 |
| `hardware_diagnostics_test` | 3,000,000 | 594 | 45 of 46 |
| `sequence_turns_test` | 5,000,000 | 172 | 12 of 12 |
| `sequence_lists_test` | 3,000,000 | 189 | 12 of 12 |
| `screens_opening_test` | 300,000 | 3,305 | 70 of 71 |
| `sequence_starts_test` | 370,000 | 19,037 | 110 of 113 |
| `time_attack_opening_test` | 400,000 | 1,814 | 44 of 47 |
| `versus_opening_test` | 300,000 | 2,312 | 54 of 54 |
| `sequence_race_part_test` | 1,300,000 | 2,075 | 2 of 2 |
| `panels_talk_files_test` | 150,000 | 2,005 | 23 of 25 |
| `camera_shots_test` | 300,000 | 3,608 | 100 of 108 that compiled |
| `startup_program_test` | 350,000 | 472 | 14 of 16 |
| `attract_first_screens_test` | 1,900,000 | 371 | 22 of 24 |
| `screen_updates_test` | 400,000 | 1,292 | 107 of 109 |
| `story_first_draft_test` | 1,100,000 | 696 | 14 of 15 |
| `attract_relay_test` | 1,000,000 | 1,653 | 91 of 93 |
| `attract_scenes_test` | 250,000 | 3,704 | 76 of 78 |
| `attract_station_page_test` | 1,000,000 | 651 | 81 of 84 |
| `panels_title_test` | 1,000,000 | 2,409 | 188 of 189 |
| `panels_sprites_test` | 1,000,000 | 2,157 | 44 of 47 |
| `panels_lesson_table_test` | 1,000,000 | 2,155 | 126 of 129 |
| `panels3d_showroom_test` | 600,000 | 1,717 | 45 of 45 |
| `panels3d_small_pages_test` | 1,000,000 | 823 | 34 of 34 |
| `versus_break_in_test` | 600,000 | 492 | 45 of 46 |
| `display_cup_and_glow_test` | 1,000,000 | 1,320 | 27 of 28 |
| `display_race_picture_test` | 1,000,000 | 984 | 14 of 15 |
| `smoke_drawn_test` | 1,000,000 | 609 | 17 of 17 |
| `models_edit_test` | 1,000,000 | 627 | 31 of 31 |
| `scenery_shade_test` | 2,000,000 | 214 | 11 of 11 |

Each mistake that was not caught was looked at by hand: values that are overwritten next, places past the end of a list, limits that behave the same, bits that no real data has.
`cards_cabinet_test` simulates the battery-backed memory at `A0200000`, which the test CPU does not have. For the four `cards` rows "tried" may include a few edits that did not compile.

The whole list runs in about three minutes on four cores with `../tools/all_tests.py`.

