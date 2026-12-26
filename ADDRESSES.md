# Addresses

Where to read about a routine when all you have is its address in the program (the game loads it at `0C020000`). 2247 routines are named in this folder. The third column
is Sega's own name, where the program gives it away ([SEGA_NAMES.md](SEGA_NAMES.md)). The fourth is the provisional name from an early, literal translation; it is only a description. Sega's class names are in [CLASSES.md](CLASSES.md), the small
routines nobody wrote out in [REST.md](REST.md).

A routine in this list is explained in the file beside it. Whether it was also compared with the original is said in that folder's README and in [verify](verify/README.md).

| Address | Here | At Sega | Early description | File |
| --- | --- | --- | --- | --- |
| `0C020088` |  |  | runtime stop | [startup/README.md](startup/README.md) |
| `0C0200E0` |  |  | runtime noop | [startup/README.md](startup/README.md) |
| `0C020100` |  |  | runtime noop | [startup/README.md](startup/README.md) |
| `0C020140` |  |  | runtime noop | [startup/README.md](startup/README.md) |
| `0C020200` | `begin_heap` |  | arena configure | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C020240` |  |  | arena initialize | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C0202C0` | `allocate` |  | heap allocate | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C0203C0` | `release` |  | heap release | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C020460` | `free_bytes` |  | arena available | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C0204A0` | `take_from_list` |  | heap unlink | [hardware/cabinet.cpp](hardware/cabinet.cpp) |
| `0C020500` |  |  | application base setup | [startup/README.md](startup/README.md) |
| `0C0206E0` |  |  | application run | [startup/program.h](startup/program.h) |
| `0C020940` |  |  | particle spawn | [scenery/leaves.h](scenery/leaves.h) |
| `0C020C00` | `move_leaves` |  | particle emitter update | [scenery/leaves.h](scenery/leaves.h) |
| `0C020D40` |  |  | scene particle transform | [scenery/leaves.h](scenery/leaves.h) |
| `0C021080` |  |  | scene particle axial force | [scenery/leaves.h](scenery/leaves.h) |
| `0C0212C0` |  |  | application base fields | [startup/README.md](startup/README.md) |
| `0C021440` | `run` |  | application poll | [startup/program.h](startup/program.h) |
| `0C021580` |  |  | application diagnostics | [hardware/diagnostics.h](hardware/diagnostics.h) |
| `0C021860` | `update_frame_gate` |  | application frame gate | [hardware/diagnostics.h](hardware/diagnostics.h) |
| `0C0218E0` |  |  | application reset sequence | [startup/program.h](startup/program.h) |
| `0C021960` |  |  | explicit allocate | [models/model_set.h](models/model_set.h) |
| `0C021A00` |  |  | default configure | [hardware/README.md](hardware/README.md) |
| `0C021A60` |  |  | default allocate | [hardware/files.h](hardware/files.h) |
| `0C021AA0` |  |  | default release | [hardware/files.h](hardware/files.h) |
| `0C021B02` |  |  | default klheap continue | [leftovers/README.md](leftovers/README.md) |
| `0C021E80` |  |  | backing allocate | [hardware/files.h](hardware/files.h) |
| `0C022360` | `put_first` |  | trail insert front | [sequence/lists.h](sequence/lists.h) |
| `0C022380` | `put_last` |  | linked insert back | [sequence/lists.h](sequence/lists.h) |
| `0C0223A0` | `put_behind` |  | linked insert after | [sequence/lists.h](sequence/lists.h) |
| `0C0223C0` | `detach` |  | linked node detach | [sequence/lists.h](sequence/lists.h) |
| `0C022580` |  |  | collision descriptor | [road/road.cpp](road/road.cpp) |
| `0C022CE0` |  |  | collision contact refresh | [road/road.h](road/road.h) |
| `0C022D20` |  |  | collision update | [road/road.h](road/road.h) |
| `0C022E00` |  |  | bounds include minimum | [road/road.cpp](road/road.cpp) |
| `0C0231A0` |  |  | texture view activate | [display/README.md](display/README.md) |
| `0C023380` | `add_first` |  | sequence insert front | [sequence/lists.h](sequence/lists.h) |
| `0C0233E0` | `add_last` |  | sequence insert back | [sequence/lists.h](sequence/lists.h) |
| `0C023440` | `take_out` |  | cursor list detach | [sequence/lists.h](sequence/lists.h) |
| `0C023480` |  |  | mode scheduler update | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `0C023500` | `change_part` |  | mode select | [sequence/turns.h](sequence/turns.h) |
| `0C0236E0` | `reset_part` | `LSeqNode::~LSeqNode` | screen sequence destroy | [sequence/lists.h](sequence/lists.h) |
| `0C023960` | `normalize_plainly` |  | collision normalize | [road/road.cpp](road/road.cpp) |
| `0C0239E0` |  |  | resource descriptor hook | [scenery/README.md](scenery/README.md) |
| `0C023A00` |  |  | collision surface lookup | [road/road.cpp](road/road.cpp) |
| `0C024100` |  |  | view draw | [hardware/README.md](hardware/README.md) |
| `0C024240` |  |  | view event insert front | [display/README.md](display/README.md) |
| `0C024280` |  |  | view event insert back | [display/README.md](display/README.md) |
| `0C0242C0` |  |  | view configure tiles | [display/README.md](display/README.md) |
| `0C024560` |  |  | matrix make cofactors | [models/README.md](models/README.md) |
| `0C024C40` |  |  | matrix to quaternion | [leftovers/README.md](leftovers/README.md) |
| `0C024EA0` |  |  | quaternion interpolate | [leftovers/README.md](leftovers/README.md) |
| `0C0250A0` |  |  | named item set name | [devtools/README.md](devtools/README.md) |
| `0C025460` |  |  | named group append | [devtools/README.md](devtools/README.md) |
| `0C0254C0` | `choose_next` |  | named group next | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C025520` | `choose_before` |  | named group previous | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C0257A0` |  |  | car parts load | [cars/ready.h](cars/ready.h) |
| `0C025980` |  |  | car shadow load | [cars/README.md](cars/README.md) |
| `0C025CC0` | `has_yellow_plate` |  | car numberplate load | [cars/assembly.h](cars/assembly.h) |
| `0C025F60` |  |  | car part word copy | [cars/ready.h](cars/ready.h) |
| `0C025FE0` |  |  | car part draw | [cars/car_drawn.h](cars/car_drawn.h) |
| `0C026040` |  |  | car part draw with instance | [cars/car_drawn.h](cars/car_drawn.h) |
| `0C026100` | `at` |  | car part lookup | [cars/assembly.h](cars/assembly.h) |
| `0C026160` |  |  | car attachment draw | [cars/car_drawn.h](cars/car_drawn.h) |
| `0C026200` |  |  | car reset | [cars/ready.h](cars/ready.h) |
| `0C026360` | `standard_order` |  | car base construct | [cars/assembly.h](cars/assembly.h) |
| `0C0267C0` |  |  | car model prepare | [cars/assembly.h](cars/assembly.h) |
| `0C026D80` | `draw_car` |  | car parts draw | [cars/car_drawn.h](cars/car_drawn.h) |
| `0C0283C0` |  |  | car select fs | [cars/assembly.h](cars/assembly.h) |
| `0C028440` |  |  | car set choice bit6 | [cars/assembly.cpp](cars/assembly.cpp) |
| `0C028760` |  |  | car select e2 | [cars/assembly.h](cars/assembly.h) |
| `0C028940` |  |  | car effect point | [scenery/leaves.h](scenery/leaves.h) |
| `0C028B80` |  |  | car first group parameter | [cars/assembly.h](cars/assembly.h) |
| `0C028C80` |  |  | car second group parameter | [cars/assembly.h](cars/assembly.h) |
| `0C028DA0` | `set_colour` |  | car apply rgb | [cars/assembly.h](cars/assembly.h) |
| `0C028EC0` | `set_highlight` |  | car material grayscale | [cars/assembly.h](cars/assembly.h) |
| `0C029040` |  |  | car refresh | [cars/assembly.h](cars/assembly.h) |
| `0C029BC0` | `finish_body` | `GACar::CheckLoadBG` | car base finish deferred | [cars/ready.h](cars/ready.h) |
| `0C029DA0` |  |  | car texture reload | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C029EE0` |  |  | car alpha draw | [driving/car_state.h](driving/car_state.h) |
| `0C02A920` |  |  | set wheel draw alpha | [cars/README.md](cars/README.md) |
| `0C02A9E0` |  |  | gacar unit value | [cars/README.md](cars/README.md) |
| `0C02AA60` |  |  | menu frame draw text | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C02ABC0` |  |  | advertise controller construct | [attract/attract.h](attract/attract.h) |
| `0C02CA00` |  | `AAdvertise::Exec` | advertise sequence update | [attract/attract.h](attract/attract.h) |
| `0C02D7A0` |  | `AAdvertise::Exit` | credit owner exit | [attract/README.md](attract/README.md) |
| `0C02D860` |  |  | credit resources refresh | [attract/attract.h](attract/attract.h) |
| `0C02DF60` |  |  | advertise sequence transition | [attract/attract.h](attract/attract.h) |
| `0C02E500` |  |  | subsequence accept session | [leftovers/README.md](leftovers/README.md) |
| `0C02E520` |  |  | subsequence finish session | [leftovers/README.md](leftovers/README.md) |
| `0C02E540` |  |  | subsequence session event noop | [leftovers/README.md](leftovers/README.md) |
| `0C02E560` |  |  | screen set local flag | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C02E5A0` |  |  | screen clear local flag | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C02E5E0` |  |  | screen network present | [versus/README.md](versus/README.md) |
| `0C02E620` |  |  | screen query | [attract/demo.h](attract/demo.h) |
| `0C02E6A0` |  |  | current element slot1 | [sequence/race_part.h](sequence/race_part.h) |
| `0C02E6E0` |  |  | current element slot2 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C02E720` |  |  | current element slot3 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C02E760` |  |  | current element slot4 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C02E7A0` |  |  | current element slot5 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C02E7E0` |  |  | current element slot6 | [sequence/race_part.h](sequence/race_part.h) |
| `0C02E880` |  |  | screen empty | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C02EA60` |  | `AAdvRanking::Init` | ranking initialize | [time_attack/ranking_screens.h](time_attack/ranking_screens.h) |
| `0C02F1C0` | `update_ranking_show` | `AAdvRanking::Exec` | ranking update | [time_attack/ranking_screens.h](time_attack/ranking_screens.h) |
| `0C02F8E0` | `draw_ranking_car` |  | ranking draw car scene | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C02FA60` | `draw_ranking_floor` |  | ranking draw ground | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C030040` | `still_invited` | `AAdvWait::Exec` | wait screen update | [sequence/session.h](sequence/session.h) |
| `0C030140` |  | `AAdvWait::Exit` | attract wait leave | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C030220` |  |  | wait screen exit message | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C030520` |  |  | application interface cleanup | [hardware/README.md](hardware/README.md) |
| `0C030560` |  |  | application worker | [startup/program.h](startup/program.h) |
| `0C0305E0` |  |  | application network ready | [sequence/README.md](sequence/README.md) |
| `0C030620` |  |  | application host result | [sequence/README.md](sequence/README.md) |
| `0C030660` |  |  | application accept session | [sequence/README.md](sequence/README.md) |
| `0C0306A0` |  |  | application join result | [sequence/README.md](sequence/README.md) |
| `0C0306E0` |  |  | application session closed | [sequence/README.md](sequence/README.md) |
| `0C030720` |  |  | application session event | [sequence/README.md](sequence/README.md) |
| `0C030760` |  |  | empty function | [hardware/files.h](hardware/files.h) |
| `0C030920` |  | `AAwaiting::Init` | awaiting initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C030E80` | `update_join_screen` | `AAwaiting::Exec` | awaiting update | [sequence/session.h](sequence/session.h) |
| `0C031200` |  |  | awaiting join result | [sequence/README.md](sequence/README.md) |
| `0C0312A0` |  |  | awaiting finish | [sequence/session.h](sequence/session.h) |
| `0C031320` | `stop_waiting` |  | awaiting ready | [versus/versus.h](versus/versus.h) |
| `0C031860` | `set_defaults` |  | card backup defaults | [cards/cabinet.h](cards/cabinet.h) |
| `0C031DE0` | `power_on` |  | card backup startup | [cards/cabinet.h](cards/cabinet.h) |
| `0C032000` | `top_ten_place` |  | record top ten position | [records/ranking.h](records/ranking.h) |
| `0C0320C0` | `attack_place` |  | record extended top ten position | [records/ranking.h](records/ranking.h) |
| `0C032160` | `enter_time` |  | record insert | [records/ranking.h](records/ranking.h) |
| `0C032400` | `enter_attack` |  | insert extended rank record | [records/ranking.h](records/ranking.h) |
| `0C032680` |  |  | record ranked address | [panels/rankings.h](panels/rankings.h) |
| `0C0326C0` |  |  | record indexed address | [panels/rankings.h](panels/rankings.h) |
| `0C032780` | `note_length` |  | record sample statistics | [cards/cabinet.h](cards/cabinet.h) |
| `0C032B40` |  |  | card worker increment | [cards/README.md](cards/README.md) |
| `0C032B80` |  |  | card backup counter reset | [attract/card_cleaning.h](attract/card_cleaning.h) |
| `0C032BC0` |  |  | record identity save | [attract/card_cleaning.h](attract/card_cleaning.h) |
| `0C032DA0` | `number_cars` |  | card backup indices | [cards/cabinet.h](cards/cabinet.h) |
| `0C032E60` | `kept_bits` |  | card backup mask | [cards/cabinet.h](cards/cabinet.h) |
| `0C033160` | `set_up` |  | camera construct | [camera/by_hand.h](camera/by_hand.h) |
| `0C033220` |  |  | camera update from input | [camera/by_hand.h](camera/by_hand.h) |
| `0C033760` | `upright` |  | camera direction basis | [camera/by_hand.h](camera/by_hand.h) |
| `0C033A00` |  |  | car resource construct | [UNUSED.md](UNUSED.md) |
| `0C034840` | `place_car` |  | scene car update | [cars/car_drawn.h](cars/car_drawn.h) |
| `0C034C20` |  |  | scene car draw | [cars/car_drawn.h](cars/car_drawn.h) |
| `0C034DA0` |  |  | car first pair | [cars/ready.h](cars/ready.h) |
| `0C034E00` |  |  | car second pair | [cars/ready.h](cars/ready.h) |
| `0C034E60` |  |  | scene attached matrix | [display/race_picture.h](display/race_picture.h) |
| `0C034EE0` | `finish_car` |  | car finish deferred | [cars/ready.h](cars/ready.h) |
| `0C034FA0` |  |  | car shadow initialize | [cars/ready.h](cars/ready.h) |
| `0C035120` |  |  | scene car activate | [scenery/lamps.h](scenery/lamps.h) |
| `0C035200` |  |  | car flags clear | [attract/scenes.h](attract/scenes.h) |
| `0C0354E0` |  |  | car position store | [scenery/course_view.h](scenery/course_view.h) |
| `0C035500` |  |  | scene car weight | [scenery/shade.h](scenery/shade.h) |
| `0C035520` |  |  | scene car read weight | [cars/README.md](cars/README.md) |
| `0C035540` |  |  | car surface append | [cars/README.md](cars/README.md) |
| `0C0355A0` |  |  | car read ae0 | [cars/assembly.h](cars/assembly.h) |
| `0C035760` | `open_card_cleaning` | `ACardClean::Init` | card cleaning activate | [attract/card_cleaning.h](attract/card_cleaning.h) |
| `0C0357A0` | `update_card_cleaning` | `ACardClean::Exec` | card cleaning update | [attract/card_cleaning.h](attract/card_cleaning.h) |
| `0C035940` |  | `ACardClean::Exit` | card cleaning empty | [attract/README.md](attract/README.md) |
| `0C035960` | `cleaning_due` |  | card cleaning eligible | [cards/cabinet.h](cards/cabinet.h) |
| `0C035A60` |  |  | card cleaning reset | [attract/card_cleaning.cpp](attract/card_cleaning.cpp) |
| `0C035AC0` |  |  | car resource create | [cars/assembly.h](cars/assembly.h) |
| `0C035F00` | `fit_like_rival` |  | car apply preset | [cars/assembly.h](cars/assembly.h) |
| `0C036060` | `car_files` |  | car create | [cars/assembly.h](cars/assembly.h) |
| `0C0365C0` |  |  | showroom car attributes | [cars/README.md](cars/README.md) |
| `0C036640` |  |  | car viewer construct | [devtools/README.md](devtools/README.md) |
| `0C036D40` |  | `ACarViewer::~ACarViewer` | car viewer destroy | [devtools/README.md](devtools/README.md) |
| `0C037220` |  | `ACarViewer::Exec` | car view update | [cars/ASSEMBLY.md](cars/ASSEMBLY.md) |
| `0C037720` |  | `ACarViewer::Exit` | car view shutdown | [cars/README.md](cars/README.md) |
| `0C0377C0` |  |  | car view load model | [cars/viewer.h](cars/viewer.h) |
| `0C037D00` | `viewer_menu` |  | car view menu | [cars/viewer.h](cars/viewer.h) |
| `0C037E40` | `viewer_pick_car` |  | car view select car | [cars/viewer.h](cars/viewer.h) |
| `0C037FE0` | `viewer_light` |  | car view lighting | [cars/viewer.h](cars/viewer.h) |
| `0C0387A0` | `viewer_material` |  | car view colors | [cars/viewer.h](cars/viewer.h) |
| `0C038B60` | `viewer_env_map` |  | car view material | [cars/viewer.h](cars/viewer.h) |
| `0C038CE0` | `viewer_parts` |  | car view parts | [cars/viewer.h](cars/viewer.h) |
| `0C039020` | `viewer_parts_by_points` |  | car view tuning | [cars/viewer.h](cars/viewer.h) |
| `0C039BC0` | `update_notice` | `ACaution::Exec` | caution update | [attract/demo.h](attract/demo.h) |
| `0C03A2C0` |  |  | scene view cursor | [scenery/README.md](scenery/README.md) |
| `0C03A2E0` |  |  | start path cursor set | [hardware/README.md](hardware/README.md) |
| `0C03A360` |  |  | scene view noop | [scenery/README.md](scenery/README.md) |
| `0C03A380` | `ground_file` |  | start root resources load | [loading/course.h](loading/course.h) |
| `0C03A860` | `ground_is_ready` |  | start root ready | [loading/course.h](loading/course.h) |
| `0C03AA20` |  |  | scene view default direction | [scenery/README.md](scenery/README.md) |
| `0C03AA40` |  |  | view parameter update | [scenery/README.md](scenery/README.md) |
| `0C03AA80` |  |  | start path progress | [scenery/course_view.h](scenery/course_view.h) |
| `0C03AE60` |  |  | early course load models | [loading/course.h](loading/course.h) |
| `0C03B120` | `continue_loading` |  | course m early deferred | [loading/course.h](loading/course.h) |
| `0C03BE80` |  |  | early four model loader | [loading/course.h](loading/course.h) |
| `0C03CC20` |  |  | start common direction update | [scenery/README.md](scenery/README.md) |
| `0C03CEE0` |  |  | course apply channel fog | [scenery/README.md](scenery/README.md) |
| `0C03D100` | `light_at` |  | scene curve weight | [scenery/shade.h](scenery/shade.h) |
| `0C03D320` |  |  | start parameter vector | [scenery/README.md](scenery/README.md) |
| `0C03D340` |  |  | start parameter append | [scenery/README.md](scenery/README.md) |
| `0C03D6E0` |  |  | course l bounds | [scenery/README.md](scenery/README.md) |
| `0C03D740` |  |  | course l submit model | [scenery/README.md](scenery/README.md) |
| `0C03D7E0` |  |  | course l submit alternate | [scenery/README.md](scenery/README.md) |
| `0C03D860` |  |  | construct course ez | [UNUSED.md](UNUSED.md) |
| `0C03FA80` |  |  | start group3 update | [scenery/README.md](scenery/README.md) |
| `0C03FC40` |  |  | scene view group3 cursor | [scenery/README.md](scenery/README.md) |
| `0C03FCE0` |  |  | course dfa scenery | [attract/SHOW.md](attract/SHOW.md) |
| `0C03FDE0` |  |  | course dfa backdrop | [attract/SHOW.md](attract/SHOW.md) |
| `0C03FEA0` |  |  | scene vector noop | [scenery/README.md](scenery/README.md) |
| `0C03FEE0` |  |  | start position | [scenery/README.md](scenery/README.md) |
| `0C03FF20` |  |  | start direction | [scenery/README.md](scenery/README.md) |
| `0C0403E0` |  |  | construct course uh2 | [UNUSED.md](UNUSED.md) |
| `0C040760` |  |  | construct course uha | [UNUSED.md](UNUSED.md) |
| `0C041320` |  |  | start group4 select nearest | [scenery/course_view.h](scenery/course_view.h) |
| `0C041700` |  |  | course vh draw main | [scenery/README.md](scenery/README.md) |
| `0C041D20` |  |  | start auxiliary construct | [scenery/crows.h](scenery/crows.h) |
| `0C042440` | `start_crows` |  | start auxiliary randomize | [scenery/crows.h](scenery/crows.h) |
| `0C0424C0` | `move_crows` |  | scene view auxiliary tick | [scenery/crows.h](scenery/crows.h) |
| `0C042520` | `draw_crows` |  | start auxiliary draw | [scenery/crows.h](scenery/crows.h) |
| `0C042700` | `course_models` | `ACrsFactory::Create` | create start object | [scenery/course_view.h](scenery/course_view.h) |
| `0C0445A0` |  |  | recorded demo construct | [attract/SHOW.md](attract/SHOW.md) |
| `0C0448A0` |  |  | setup four car profiles | [loading/race.h](loading/race.h) |
| `0C0459C0` |  |  | demo loading update | [loading/README.md](loading/README.md) |
| `0C046B40` |  | `AReplay::Exec` | replay screen update | [attract/README.md](attract/README.md) |
| `0C046CC0` |  |  | replay screen load | [attract/README.md](attract/README.md) |
| `0C046CE0` |  |  | replay screen unload | [attract/README.md](attract/README.md) |
| `0C046D00` |  |  | replay apply attract record | [leftovers/README.md](leftovers/README.md) |
| `0C046F40` | `driving_line_files` |  | start pair payload load | [loading/course.h](loading/course.h) |
| `0C047520` |  |  | start pair ready | [loading/course.h](loading/course.h) |
| `0C047E80` | `return_card` |  | card eject update | [cards/session.h](cards/session.h) |
| `0C048700` | `make_reflection_table` |  | environment resource build mapping | [effects/reflection.h](effects/reflection.h) |
| `0C048A60` | `paint_reflection` |  | pair output update | [effects/reflection.h](effects/reflection.h) |
| `0C049240` |  |  | pair upload | [effects/reflection.h](effects/reflection.h) |
| `0C049320` | `move_strip` |  | pair channel advance | [effects/reflection.h](effects/reflection.h) |
| `0C049380` | `change_strip` |  | pair channel0 request | [effects/reflection.h](effects/reflection.h) |
| `0C0493C0` |  |  | pair channel1 request | [effects/reflection.h](effects/reflection.h) |
| `0C049400` |  |  | pair channel2 request | [effects/reflection.h](effects/reflection.h) |
| `0C049440` |  |  | pair channel3 request | [effects/reflection.h](effects/reflection.h) |
| `0C0497A0` |  |  | environment finish | [effects/README.md](effects/README.md) |
| `0C049980` |  |  | environment poll | [loading/README.md](loading/README.md) |
| `0C04A100` |  |  | scene pair prepare | [attract/scenes.h](attract/scenes.h) |
| `0C04A5A0` |  |  | scene pair update | [effects/README.md](effects/README.md) |
| `0C04C1C0` |  |  | filesystem registry get | [hardware/README.md](hardware/README.md) |
| `0C04C4A0` |  | `AFileSystem::~AFileSystem` | file system destroy | [hardware/README.md](hardware/README.md) |
| `0C04C620` |  |  | filesystem registry insert | [hardware/files.h](hardware/files.h) |
| `0C04CAC0` |  |  | directory count | [hardware/files.h](hardware/files.h) |
| `0C04CBA0` |  |  | directory name | [hardware/files.h](hardware/files.h) |
| `0C04CE00` |  |  | file source | [hardware/files.h](hardware/files.h) |
| `0C04CE60` |  |  | file construct | [hardware/files.h](hardware/files.h) |
| `0C04CF00` | `full_path` |  | file resolve path | [hardware/files.h](hardware/files.h) |
| `0C04D040` | `change_folder` |  | file change directory | [hardware/files.h](hardware/files.h) |
| `0C04D0C0` |  |  | bundle directory count | [models/README.md](models/README.md) |
| `0C04D120` |  |  | bundle directory name | [models/README.md](models/README.md) |
| `0C04D1A0` | `match_parts` |  | file match components | [hardware/files.h](hardware/files.h) |
| `0C04D340` | `find_matching` |  | file find path | [hardware/files.h](hardware/files.h) |
| `0C04D460` |  |  | file read | [hardware/files.h](hardware/files.h) |
| `0C04D4A0` |  |  | file size | [hardware/files.h](hardware/files.h) |
| `0C04D520` |  |  | bundle directory flagged | [models/README.md](models/README.md) |
| `0C04D600` | `begin_file` |  | file job construct | [hardware/files.h](hardware/files.h) |
| `0C04D960` | `is_packed` |  | file job is compressed | [hardware/files.h](hardware/files.h) |
| `0C04D9C0` |  |  | file job prepare compressed | [hardware/files.h](hardware/files.h) |
| `0C04DCC0` |  |  | file queue exit | [hardware/README.md](hardware/README.md) |
| `0C04DD40` | `load_packed_part` |  | file worker compressed | [hardware/files.h](hardware/files.h) |
| `0C04DEE0` | `load_part` |  | file worker plain | [hardware/files.h](hardware/files.h) |
| `0C04DF80` | `update_files` |  | file worker tick | [hardware/files.h](hardware/files.h) |
| `0C04E100` |  |  | file worker enqueue | [hardware/files.h](hardware/files.h) |
| `0C04E140` |  |  | file worker remove | [hardware/files.h](hardware/files.h) |
| `0C04E220` |  |  | compressed file load | [hardware/files.h](hardware/files.h) |
| `0C04E480` | `load_file` |  | file load | [hardware/files.h](hardware/files.h) |
| `0C04E760` | `load_to_second_heap` |  | backing file load | [hardware/files.h](hardware/files.h) |
| `0C04EAC0` | `share_settings` | `AFirstSync::Init` | first sync enter | [versus/cable.h](versus/cable.h) |
| `0C04EC00` | `take_settings` | `AFirstSync::Exec` | first sync tick | [versus/cable.h](versus/cable.h) |
| `0C04F060` |  |  | frontend root construct | [sequence/session.h](sequence/session.h) |
| `0C04F7A0` | `begin_attract_mode` | `AGame::Init` | application prepare advertise | [startup/program.h](startup/program.h) |
| `0C04F900` | `update_program` | `AGame::Exec` | application late update | [sequence/session.h](sequence/session.h) |
| `0C04FAE0` |  | `AGame::Exit` | application dispatch final | [startup/README.md](startup/README.md) |
| `0C04FB00` |  |  | current element slot1 | [sequence/race_part.h](sequence/race_part.h) |
| `0C04FB40` |  |  | current element slot2 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C04FB80` |  |  | current element slot3 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C04FBC0` |  |  | current element slot4 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C04FC00` |  |  | current element slot5 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C04FC40` |  |  | current element slot6 | [sequence/race_part.h](sequence/race_part.h) |
| `0C04FCC0` |  |  | configuration | [startup/program.h](startup/program.h) |
| `0C04FE20` | `reset_settings` |  | card configuration reset | [startup/program.h](startup/program.h) |
| `0C04FF20` |  |  | card configuration load | [startup/program.h](startup/program.h) |
| `0C0500C0` |  |  | card configuration reset forward | [cards/cabinet.h](cards/cabinet.h) |
| `0C050160` |  |  | versus configured limit | [startup/program.h](startup/program.h) |
| `0C0501A0` |  |  | frontend composite construct | [sequence/session.h](sequence/session.h) |
| `0C050B60` | `open_play` | `AGameMain::Init` | session mode initialize | [sequence/session.h](sequence/session.h) |
| `0C050D20` | `update_play` | `AGameMain::Exec` | session mode update | [sequence/session.h](sequence/session.h) |
| `0C051420` |  |  | mode host result noop | [sequence/README.md](sequence/README.md) |
| `0C051460` |  |  | mode session closed noop | [sequence/README.md](sequence/README.md) |
| `0C051480` |  |  | mode session event noop | [sequence/README.md](sequence/README.md) |
| `0C0514A0` |  |  | current element slot1 | [sequence/race_part.h](sequence/race_part.h) |
| `0C0514E0` |  |  | current element slot2 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C051520` |  |  | current element slot3 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C051560` |  |  | current element slot4 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C0515A0` |  |  | current element slot5 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C0515E0` |  |  | current element slot6 | [sequence/race_part.h](sequence/race_part.h) |
| `0C051860` |  |  | hosting host determined | [versus/README.md](versus/README.md) |
| `0C051CE0` | `first_scene` | `AiRivalScene::Init` | ai rival scene enter | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C051EE0` | `update_talk_scene` | `AiRivalScene::Exec` | ai rival scene update | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C0529C0` |  |  | refresh ai sprite textures | [devtools/README.md](devtools/README.md) |
| `0C052FA0` |  |  | refresh ai polygon textures | [panels/README.md](panels/README.md) |
| `0C0530A0` |  |  | car parameter list construct | [scenery/lamps.h](scenery/lamps.h) |
| `0C053480` |  |  | car parameters from list | [scenery/lamps.h](scenery/lamps.h) |
| `0C0535C0` | `start_lights` |  | car component construct | [scenery/lamps.h](scenery/lamps.h) |
| `0C0538A0` | `hand_lights` |  | car parameters from array | [scenery/lamps.h](scenery/lamps.h) |
| `0C0539E0` | `add_light` |  | car parameter array append | [scenery/lamps.h](scenery/lamps.h) |
| `0C053A20` |  |  | car parameter member construct | [scenery/lamps.h](scenery/lamps.h) |
| `0C053FC0` |  |  | car vector construct from | [scenery/course_light.h](scenery/course_light.h) |
| `0C054380` | `give_parallel` |  | car vector export | [scenery/lamps.h](scenery/lamps.h) |
| `0C054980` | `give_point` |  | car spatial export | [scenery/lamps.h](scenery/lamps.h) |
| `0C054C60` |  |  | car directional construct from | [scenery/course_light.h](scenery/course_light.h) |
| `0C054F80` | `give_spot` |  | car directional export | [scenery/lamps.h](scenery/lamps.h) |
| `0C055920` | `open_link` | `ALinkSeq::Init` | link sequence enter | [sequence/session.h](sequence/session.h) |
| `0C0559E0` | `link_step` | `ALinkSeq::Exec` | link sequence tick | [sequence/session.h](sequence/session.h) |
| `0C055B40` |  | `ALinkSeq::Exit` | link sequence exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C055BA0` |  |  | current element slot1 | [sequence/race_part.h](sequence/race_part.h) |
| `0C055BE0` |  |  | current element slot2 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C055C20` |  |  | current element slot3 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C055C60` |  |  | current element slot4 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C055CA0` |  |  | current element slot5 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C055CE0` |  |  | current element slot6 | [sequence/race_part.h](sequence/race_part.h) |
| `0C055D40` |  |  | disabled diagnostic output | [devtools/README.md](devtools/README.md) |
| `0C055D60` |  |  | disabled diagnostic | [devtools/README.md](devtools/README.md) |
| `0C055FA0` |  |  | deferred video control | [startup/main_loop.h](startup/main_loop.h) |
| `0C05604E` |  |  | menu window resume | [devtools/README.md](devtools/README.md) |
| `0C056120` |  |  | menu window set state | [devtools/README.md](devtools/README.md) |
| `0C056140` | `width_of` |  | menu window measure width | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C0561A0` | `height_of` |  | menu window measure height | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C0561E0` |  |  | menu window notify | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C056260` | `open` |  | menu window open | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C0562A0` | `close` |  | menu window close | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C0562E0` | `activate` |  | menu window activate | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C056340` | `go_back` |  | menu window back | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C0563A0` |  |  | menu window next | [devtools/README.md](devtools/README.md) |
| `0C0563C0` |  |  | menu window previous | [devtools/README.md](devtools/README.md) |
| `0C0563E0` | `back_to_root` |  | menu window reset to root | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C056400` | `update` |  | menu window update and draw | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C056640` |  |  | menu window selected item | [devtools/README.md](devtools/README.md) |
| `0C0566C0` |  |  | application member construct | [hardware/README.md](hardware/README.md) |
| `0C056D80` | `update_main_loop` | `AMiddleSeq::Exec` | middle sequence update | [startup/main_loop.h](startup/main_loop.h) |
| `0C057100` |  |  | member network ready | [sequence/README.md](sequence/README.md) |
| `0C057140` |  |  | member host result | [sequence/README.md](sequence/README.md) |
| `0C057160` |  |  | member accept session | [sequence/README.md](sequence/README.md) |
| `0C057180` |  |  | member join result | [sequence/README.md](sequence/README.md) |
| `0C0571A0` |  |  | member session closed | [sequence/README.md](sequence/README.md) |
| `0C0571C0` |  |  | member session event | [sequence/README.md](sequence/README.md) |
| `0C057200` |  |  | network service controls | [hardware/README.md](hardware/README.md) |
| `0C057280` | `plate_from_name` |  | weighted code digits | [cars/assembly.h](cars/assembly.h) |
| `0C057380` |  |  | expand five symbols | [attract/relay.h](attract/relay.h) |
| `0C0573E0` | `check_button_board` |  | io board check | [hardware/diagnostics.h](hardware/diagnostics.h) |
| `0C057660` | `buttons_lost` |  | io watchdog update | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C0576C0` |  |  | io member clear | [hardware/README.md](hardware/README.md) |
| `0C057700` |  |  | input mode | [loading/race.h](loading/race.h) |
| `0C057720` | `collect_presses` |  | application input collect | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C057880` |  |  | application input clear | [startup/main_loop.h](startup/main_loop.h) |
| `0C057920` |  |  | model resource construct | [loading/course.h](loading/course.h) |
| `0C057DC0` |  |  | model resource from bundle | [models/README.md](models/README.md) |
| `0C058400` |  |  | model resource release data | [models/model_set.h](models/model_set.h) |
| `0C0584A0` | `load_models` | `AModel::Load` | model load now | [models/model_set.h](models/model_set.h) |
| `0C058740` |  |  | model resource release | [models/model_set.h](models/model_set.h) |
| `0C058860` | `begin_loading` |  | model load deferred | [models/model_set.h](models/model_set.h) |
| `0C058D20` | `finish_loading` |  | model finalize deferred | [models/model_set.h](models/model_set.h) |
| `0C059240` |  | `ANameEntry::Init` | ta name entry open | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C059C00` |  | `ANameEntry::Exit` | ta name entry close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C05A240` | `arrive` |  | call | [versus/link.h](versus/link.h) |
| `0C05A280` | `both_here` |  | netsync poll | [versus/link.h](versus/link.h) |
| `0C05A340` |  |  | application prepare | [startup/program.h](startup/program.h) |
| `0C05A3A0` |  |  | network update slot | [startup/program.h](startup/program.h) |
| `0C05A600` |  |  | call | [attract/first_screens.h](attract/first_screens.h) |
| `0C05A640` |  |  | netsync peer tag | [attract/first_screens.h](attract/first_screens.h) |
| `0C05A6A0` | `both_at` |  | netsync tag agreement | [versus/link.h](versus/link.h) |
| `0C05AC20` |  |  | countdown event construct | [loading/race.h](loading/race.h) |
| `0C05AE20` | `update_countdown` |  | countdown event update | [rules/finish.h](rules/finish.h) |
| `0C05B0E0` |  |  | time extension update | [rules/events.h](rules/events.h) |
| `0C05B340` |  |  | different update | [rules/events.h](rules/events.h) |
| `0C05B3E0` | `draw_main_view` |  | race primary view present | [display/race_picture.h](display/race_picture.h) |
| `0C05B4C0` |  |  | race screen secondary scene | [display/race_picture.h](display/race_picture.h) |
| `0C05B520` |  |  | race screen car matrix | [display/race_picture.h](display/race_picture.h) |
| `0C05B580` | `draw_flat_view` |  | race screen auxiliary display | [display/race_picture.h](display/race_picture.h) |
| `0C05B680` |  | `ARaceStandby::init` | race standby enter | [versus/versus.h](versus/versus.h) |
| `0C05B760` | `update_standby` | `ARaceStandby::Exec` | race standby update | [rules/race_flow.h](rules/race_flow.h) |
| `0C05BBE0` | `enter_countdown` | `ARaceCountdown::init` | race countdown enter | [loading/race.h](loading/race.h) |
| `0C05BE00` | `update_countdown_phase` | `ARaceCountdown::Exec` | race countdown update | [rules/race_flow.h](rules/race_flow.h) |
| `0C05BEE0` | `enter_race` | `ARaceMain::Init` | race main enter | [loading/race.h](loading/race.h) |
| `0C05C040` | `update_race_phase` | `ARaceMain::Exec` | race main update | [rules/race_flow.h](rules/race_flow.h) |
| `0C05C280` | `enter_finish` | `ARaceFinish::Init` | race finish enter | [loading/race.h](loading/race.h) |
| `0C05C4A0` | `update_finish` | `ARaceFinish::Exec` | race finish update | [rules/race_flow.h](rules/race_flow.h) |
| `0C05CC60` | `carry_over` | `ARaceFinish::Exit` | race finish exit | [rules/race_flow.h](rules/race_flow.h) |
| `0C05CE60` | `finish_race` | `ARaceFinish::SetResult` | race finish set result | [rules/finish.h](rules/finish.h) |
| `0C05D120` |  | `ARaceEffect::Init` | race effect enter | [rules/race_flow.cpp](rules/race_flow.cpp) |
| `0C05D180` | `update_fade` | `ARaceEffect::Exec` | race effect update | [rules/race_flow.h](rules/race_flow.h) |
| `0C05D200` |  | `ARaceEffect::Exit` | race effect exit | [rules/race_flow.cpp](rules/race_flow.cpp) |
| `0C05D240` |  |  | race construct | [sequence/race_part.h](sequence/race_part.h) |
| `0C05FAE0` |  | `ARace::Init` | race session initialize | [cards/cabinet.h](cards/cabinet.h) |
| `0C05FDC0` | `share_race` | `ARace::Exec` | race core tick | [versus/link.h](versus/link.h) |
| `0C060860` | `update_tyre_smoke` |  | race contact effects | [effects/tyre_effects.h](effects/tyre_effects.h) |
| `0C0610C0` | `update_skid_marks` |  | race point trails | [effects/tyre_effects.h](effects/tyre_effects.h) |
| `0C061520` |  |  | race create event list | [loading/race.h](loading/race.h) |
| `0C061660` |  |  | race update events | [rules/race_flow.h](rules/race_flow.h) |
| `0C0616E0` |  |  | race install action | [loading/race.h](loading/race.h) |
| `0C061A60` |  |  | race scene source present | [display/race_picture.h](display/race_picture.h) |
| `0C061A80` |  |  | call | [loading/race.h](loading/race.h) |
| `0C061B00` |  |  | race begin | [loading/race.h](loading/race.h) |
| `0C062480` |  |  | construct start object | [rules/rules.h](rules/rules.h) |
| `0C0625E0` |  |  | prepare start positions | [loading/race.h](loading/race.h) |
| `0C062DE0` |  |  | race preparation publish | [versus/linked_race.h](versus/linked_race.h) |
| `0C062FA0` |  |  | race primary car setup | [cars/ASSEMBLY.md](cars/ASSEMBLY.md) |
| `0C063280` | `player_car_light` |  | race primary car presentation update | [rules/lights.h](rules/lights.h) |
| `0C0633C0` |  |  | race primary car bind | [cars/README.md](cars/README.md) |
| `0C063420` |  |  | race primary car bind payload | [cars/README.md](cars/README.md) |
| `0C063480` | `shade_cars` |  | race primary car curve weight | [scenery/shade.h](scenery/shade.h) |
| `0C0634E0` | `story_look` |  | race secondary car setup | [loading/race.h](loading/race.h) |
| `0C0638C0` | `rival_car_light` |  | race secondary car presentation update | [rules/lights.h](rules/lights.h) |
| `0C063B60` |  |  | race secondary car bind | [cars/README.md](cars/README.md) |
| `0C063BE0` |  |  | race secondary car bind payload | [cars/README.md](cars/README.md) |
| `0C063C20` |  |  | race secondary car curve weight | [scenery/shade.h](scenery/shade.h) |
| `0C063CA0` |  |  | race car setup sequence | [loading/race.h](loading/race.h) |
| `0C063CE0` |  |  | race car presentation update | [loading/race.h](loading/race.h) |
| `0C063D20` |  |  | race mode1 setup sequence | [loading/race.h](loading/race.h) |
| `0C063D60` |  |  | race auxiliary payload setup | [cars/README.md](cars/README.md) |
| `0C063F80` |  |  | race view setup | [loading/race.h](loading/race.h) |
| `0C064260` |  |  | race camera pair start | [camera/director.h](camera/director.h) |
| `0C064680` |  |  | race configure paired views | [loading/race.h](loading/race.h) |
| `0C0647A0` |  |  | race configure primary view | [loading/race.h](loading/race.h) |
| `0C064820` |  |  | race 2d setup | [display/race_display.h](display/race_display.h) |
| `0C0654E0` | `update_display` |  | race status publish | [rules/display.h](rules/display.h) |
| `0C0661A0` |  |  | race effect setup | [loading/race.h](loading/race.h) |
| `0C066840` |  |  | race contact effects tick | [rules/race_flow.h](rules/race_flow.h) |
| `0C066880` |  |  | race prepare configuration | [loading/race.h](loading/race.h) |
| `0C067000` |  |  | race publish car states | [camera/replay.h](camera/replay.h) |
| `0C0671A0` | `start_race` |  | race initialize runtime | [rules/setup.h](rules/setup.h) |
| `0C067A00` | `choose_engine_sound` |  | race select audio | [sound/engine_sound.h](sound/engine_sound.h) |
| `0C067A80` | `linked_lines` |  | race course outcomes | [versus/link.h](versus/link.h) |
| `0C067D00` | `update_linked_clocks` |  | race timer update | [versus/link.h](versus/link.h) |
| `0C0680C0` | `update_progress` |  | race progress update | [rules/rules.h](rules/rules.h) |
| `0C0683C0` |  |  | race control policy | [versus/cable.cpp](versus/cable.cpp) |
| `0C068520` |  |  | race apply goal boundary | [rules/rules.h](rules/rules.h) |
| `0C068620` |  |  | race apply first boundary | [rules/rules.h](rules/rules.h) |
| `0C068680` |  |  | race advance time threshold | [rules/rules.h](rules/rules.h) |
| `0C0688A0` | `cross_lines` |  | race advance marker threshold | [rules/rules.h](rules/rules.h) |
| `0C068A60` | `linked_places` |  | race finish state update | [versus/link.h](versus/link.h) |
| `0C068BA0` | `player_ahead` |  | race primary progress ahead | [rules/rules.h](rules/rules.h) |
| `0C068BE0` |  |  | race record indicator update | [display/README.md](display/README.md) |
| `0C068C80` |  |  | race scene effect setup | [rules/rules.h](rules/rules.h) |
| `0C069020` |  |  | race curve and texture update | [rules/race_flow.h](rules/race_flow.h) |
| `0C069060` |  |  | race environment prepare | [loading/race.h](loading/race.h) |
| `0C0693C0` |  |  | race pair texture update | [effects/reflection.h](effects/reflection.h) |
| `0C069C40` | `watch_direction` |  | race direction warning | [rules/rules.h](rules/rules.h) |
| `0C069E40` | `share_cars` |  | race network records | [versus/link.h](versus/link.h) |
| `0C069EC0` | `draw_race` |  | race scene present | [display/race_picture.h](display/race_picture.h) |
| `0C06A2E0` |  |  | race secondary scene | [display/race_picture.h](display/race_picture.h) |
| `0C06A420` | `gap_in_metres` |  | race scalar | [rules/rules.h](rules/rules.h) |
| `0C06A520` |  |  | store field | [loading/race.h](loading/race.h) |
| `0C06A540` | `update_leaves` |  | race car effects | [scenery/leaves.h](scenery/leaves.h) |
| `0C06BC60` |  |  | race clear low stage | [display/race_picture.h](display/race_picture.h) |
| `0C06BC80` |  |  | race request stage | [display/race_picture.h](display/race_picture.h) |
| `0C06C120` |  |  | polygon texture load now | [models/README.md](models/README.md) |
| `0C06C280` |  |  | polygon texture deferred | [models/README.md](models/README.md) |
| `0C06C9C0` |  |  | scene bundle finalize | [models/model_file.h](models/model_file.h) |
| `0C06CB60` |  |  | ranking construct | [leftovers/README.md](leftovers/README.md) |
| `0C06D2E0` |  | `ARanking::~ARanking` | ranking destroy | [panels/rankings.h](panels/rankings.h) |
| `0C06D580` |  |  | ranking draw ten records | [panels/rankings.h](panels/rankings.h) |
| `0C06D720` |  |  | ranking draw page layout | [panels/rankings.h](panels/rankings.h) |
| `0C06DAA0` |  |  | ranking draw record | [leftovers/README.md](leftovers/README.md) |
| `0C06E1A0` | `relay_text` | `ARelay::Init` | relay prepare presentation | [attract/relay.h](attract/relay.h) |
| `0C06EC00` | `relay_goes_on` | `ARelay::Exec` | relay update | [sequence/session.h](sequence/session.h) |
| `0C06EF20` |  |  | relay peer records | [attract/relay.h](attract/relay.h) |
| `0C06EFC0` |  |  | relay loading step | [loading/README.md](loading/README.md) |
| `0C06F5C0` |  |  | relay animate number display | [attract/relay.h](attract/relay.h) |
| `0C06F920` |  |  | relay update text labels | [attract/SHOW.md](attract/SHOW.md) |
| `0C06FA00` | `choose_offer` |  | visit result initialize | [garage/garage.h](garage/garage.h) |
| `0C0709E0` | `update_result_screen` |  | visit result update | [story/screens_result.h](story/screens_result.h) |
| `0C070FA0` |  |  | visit result release | [hardware/README.md](hardware/README.md) |
| `0C0710E0` | `raise_engine` |  | result commit level | [garage/garage.h](garage/garage.h) |
| `0C071160` | `buy_dress_up` |  | result purchase selected | [garage/garage.h](garage/garage.h) |
| `0C0712C0` | `show_next_dress_up` |  | result next purchase | [garage/garage.h](garage/garage.h) |
| `0C071300` | `fit_tuning_step` |  | result commit progress | [garage/garage.h](garage/garage.h) |
| `0C071B00` |  |  | road path construct | [leftovers/README.md](leftovers/README.md) |
| `0C071D00` | `is_inside` |  | road region accepts point | [road/old_path.h](road/old_path.h) |
| `0C071D60` |  |  | road segment distance squared | [road/old_path.h](road/old_path.h) |
| `0C071FC0` |  |  | road load geometry | [road/old_path.h](road/old_path.h) |
| `0C0726E0` |  |  | road query position | [road/old_path.h](road/old_path.h) |
| `0C072E40` |  |  | road sample position | [road/old_path.h](road/old_path.h) |
| `0C0733A0` |  |  | road report region ranges | [road/old_path.h](road/old_path.h) |
| `0C073960` | `update_rosso_logo` | `ARossoLogo::Exec` | rosso logo update | [attract/demo.h](attract/demo.h) |
| `0C073F60` |  |  | sega logo wait for peer | [attract/demo.h](attract/demo.h) |
| `0C0746E0` | `update_sega_logo` | `ASegaLogo::Exec` | sega logo update | [attract/demo.h](attract/demo.h) |
| `0C075480` |  |  | selection inner leave | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C075920` |  | `ASelect::Init` | selection parent enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C075940` |  | `ASelect::Exec` | selection parent tick | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C0759A0` |  | `ASelect::Exit` | selection parent leave | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C0759C0` | `change_part_or_go_on` |  | mode children select | [sequence/turns.h](sequence/turns.h) |
| `0C075A60` | `close_all` |  | mode release all children | [sequence/lists.h](sequence/lists.h) |
| `0C075CA0` | `ask_to_end` |  | mode request exit | [sequence/lists.h](sequence/lists.h) |
| `0C075D60` |  |  | mode children update | [sequence/turns.h](sequence/turns.h) |
| `0C075DA0` |  |  | mode clear children | [leftovers/README.md](leftovers/README.md) |
| `0C075DC0` | `nothing_behind` |  | mode child is last | [sequence/lists.h](sequence/lists.h) |
| `0C075DE0` |  |  | mode network ready noop | [sequence/README.md](sequence/README.md) |
| `0C075E20` |  |  | mode reject session | [sequence/README.md](sequence/README.md) |
| `0C075EA0` |  |  | return zero | [devtools/conditions.h](devtools/conditions.h) |
| `0C075F20` | `show_board_numbers` |  | board id overlay update | [hardware/diagnostics.h](hardware/diagnostics.h) |
| `0C076980` | `open_single` | `ASingleSeq::Init` | single sequence initialize | [sequence/session.h](sequence/session.h) |
| `0C076A40` | `update_single` | `ASingleSeq::Exec` | single sequence update | [sequence/session.h](sequence/session.h) |
| `0C076B80` |  |  | single sequence choose game | [sequence/session.h](sequence/session.h) |
| `0C076C20` |  |  | current element slot1 | [sequence/race_part.h](sequence/race_part.h) |
| `0C076C60` |  |  | current element slot2 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C076CA0` |  |  | current element slot3 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C076CE0` |  |  | current element slot4 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C076D20` |  |  | current element slot5 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C076D60` |  |  | current element slot6 | [sequence/race_part.h](sequence/race_part.h) |
| `0C077880` |  | `ASsnClose::Exec` | session close count tick | [sequence/session.h](sequence/session.h) |
| `0C077940` |  |  | application transition reset | [sequence/session.h](sequence/session.h) |
| `0C077980` | `note_game` |  | application record statistics | [cards/cabinet.h](cards/cabinet.h) |
| `0C077BC0` |  |  | application record restart | [cards/cabinet.h](cards/cabinet.h) |
| `0C078A60` |  |  | diagnostic menu home construct | [devtools/README.md](devtools/README.md) |
| `0C078EA0` |  | `ATestMenu::~ATestMenu` | diagnostic home destroy | [devtools/README.md](devtools/README.md) |
| `0C078F00` | `enter_home` | `ATestMenu::Init` | diagnostic home enter | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C078F40` | `update_home` | `ATestMenu::Exec` | diagnostic home update | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C079080` | `chosen_screen` |  | diagnostic menu selected id | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C079100` | `hear` |  | diagnostic home window event | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C07AB60` |  | `ATimeAttack::Exec` | time attack update | [versus/lobby.h](versus/lobby.h) |
| `0C07B160` |  |  | ta result record address | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07B1A0` |  |  | time attack check required | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07B1E0` |  |  | time attack prepare next course | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07B540` |  |  | current element slot5 | [sequence/race_part.h](sequence/race_part.h) |
| `0C07B580` |  |  | current element slot6 | [sequence/race_part.h](sequence/race_part.h) |
| `0C07B7E0` |  | `ASelectTACrs::Init` | ta selection initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07BD60` |  | `ASelectTACrs::Exec` | ta selection update | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07C0A0` |  | `ALoadTACrs::Init` | ta loading initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07C2E0` |  | `ALoadTACrs::Exec` | ta loading update | [loading/scenes.h](loading/scenes.h) |
| `0C07C8A0` |  |  | ta race prepare | [sequence/race_part.h](sequence/race_part.h) |
| `0C07CA40` |  | `ARaceTA::Init` | ta race initialize | [sequence/race_part.h](sequence/race_part.h) |
| `0C07CB00` |  | `ARaceTA::Exec` | ta race update | [sequence/race_part.h](sequence/race_part.h) |
| `0C07CB60` |  | `ARaceTA::Exit` | ta race release | [sequence/race_part.h](sequence/race_part.h) |
| `0C07CC20` |  |  | ta race begin action | [sequence/race_part.h](sequence/race_part.h) |
| `0C07CC60` | `compare_sections` |  | time attack receive finish | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07D0E0` |  | `ASSNCloseTA::Init` | ta session close enter | [leftovers/README.md](leftovers/README.md) |
| `0C07D140` |  | `ASSNCloseTA::Exec` | ta session close update | [hardware/README.md](hardware/README.md) |
| `0C07D1A0` |  | `ASSNCloseTA::Exit` | ta session close leave | [leftovers/README.md](leftovers/README.md) |
| `0C07D5C0` | `keep_sections` | `AResultTA::Init` | time attack result initialize | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07D960` | `answer_keep_sections` | `AResultTA::Exec` | time attack result update order | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07DD00` |  |  | time attack score write | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07E2A0` |  | `ACheckTA::Init` | ta check enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07E300` |  | `ACheckTA::Exec` | time attack check records | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07E500` |  | `ACheckTA::Exit` | ta check leave | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07E780` |  | `ARegistTA::Init` | ta regist enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07E7E0` | `register_time` | `ARegistTA::update` | time attack register update | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07EB80` |  | `ARegistTA::Exit` | ta regist leave | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07EE00` | `open_own_ranking` | `ARankinTA::Init` | ta ranking enter | [time_attack/opening.h](time_attack/opening.h) |
| `0C07F340` | `own_row_lit` | `ARankinTA::Exec` | ta ranking update | [time_attack/ranking_screens.h](time_attack/ranking_screens.h) |
| `0C07F520` |  | `ARankinTA::Exit` | ta ranking leave | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07F860` | `shows_password` | `APasswordTA::Init` | ta password enter | [time_attack/opening.h](time_attack/opening.h) |
| `0C07FA40` |  | `APasswordTA::Exec` | ta password tick | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07FAC0` |  | `APasswordTA::Exit` | ta password leave | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C07FDA0` |  | `AContinueTA::Init` | ta continue initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C080DA0` | `draw_continue_time_attack` |  | ta continue draw choices | [panels/questions.h](panels/questions.h) |
| `0C081060` | `update_continue` | `AContinueTA::Exec` | ta continue update | [credits/credits.h](credits/credits.h) |
| `0C0818A0` |  | `AEjectCardTA::Init` | ta card eject enter | [leftovers/README.md](leftovers/README.md) |
| `0C081A60` |  | `AEjectCardTA::Exec` | ta card eject update | [leftovers/README.md](leftovers/README.md) |
| `0C081D60` |  | `AGameOverTA::Init` | ta game over initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C081F40` | `update_game_over` | `AGameOverTA::Exec` | ta game over update | [credits/credits.h](credits/credits.h) |
| `0C0829E0` | `update_special_result` | `AResultExTA::Exec` | ta extended result update | [time_attack/opening.h](time_attack/opening.h) |
| `0C082D00` |  |  | ta take result flag | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C083340` |  | `ATitle1::Exec` | first title update | [attract/first_screens.h](attract/first_screens.h) |
| `0C083DC0` | `update_title` | `ATitleMain::Exec` | title main draw | [attract/demo.h](attract/demo.h) |
| `0C0842E0` |  |  | tree path position set | [scenery/README.md](scenery/README.md) |
| `0C084320` |  |  | tree path present | [scenery/trees.h](scenery/trees.h) |
| `0C084740` |  |  | start component records | [leftovers/README.md](leftovers/README.md) |
| `0C084780` |  |  | start component grid | [scenery/trees.h](scenery/trees.h) |
| `0C087860` |  | `AUserSeq::Init` | user sequence enter | [leftovers/README.md](leftovers/README.md) |
| `0C087880` | `update_developer_menu` | `AUserSeq::Exec` | user sequence update | [devtools/window_menu.h](devtools/window_menu.h) |
| `0C087980` |  | `AUserSeq::Exit` | user sequence exit | [leftovers/README.md](leftovers/README.md) |
| `0C0879A0` |  |  | diagnostic menu register screen | [devtools/README.md](devtools/README.md) |
| `0C087CA0` | `name_matches` |  | name matches | [hardware/files.h](hardware/files.h) |
| `0C088F60` | `first_versus_screen` | `AVersus::Init` | versus initialize | [versus/versus.h](versus/versus.h) |
| `0C089140` | `next_versus_screen` | `AVersus::Exec` | versus update | [versus/versus.h](versus/versus.h) |
| `0C0895C0` |  |  | current element slot5 | [sequence/race_part.h](sequence/race_part.h) |
| `0C089600` |  |  | current element slot6 | [sequence/race_part.h](sequence/race_part.h) |
| `0C0899A0` |  | `AVersusSelect::Init` | versus select enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C089E40` |  | `AVersusWaiting::Init` | versus waiting enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08A040` | `update_wait_for_him` | `AVersusWaiting::Exec` | versus waiting tick | [versus/opening.h](versus/opening.h) |
| `0C08A100` |  | `AVersusWaiting::Exit` | versus waiting close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08A380` |  | `AVersusEnemyInfo::Init` | versus enemy info enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08A580` |  | `AVersusEnemyInfo::Exec` | versus enemy info tick | [versus/opening.h](versus/opening.h) |
| `0C08A620` |  | `AVersusEnemyInfo::Exit` | versus enemy info close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08A8A0` | `agree_on_race` | `AVersusConfirm::Init` | versus confirm enter | [versus/versus.h](versus/versus.h) |
| `0C08AD00` | `update_confirm` | `AVersusConfirm::Exec` | versus confirm tick | [versus/opening.h](versus/opening.h) |
| `0C08ADE0` |  | `AVersusConfirm::Exit` | versus confirm close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08AE80` |  |  | versus course load construct | [UNUSED.md](UNUSED.md) |
| `0C08B0E0` |  | `AVersusCourseLoading::Init` | versus course load setup | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08B500` | `update_linked_loading` | `AVersusCourseLoading::Exec` | versus course load update | [versus/link.h](versus/link.h) |
| `0C08BCA0` |  |  | versus race create race | [sequence/race_part.h](sequence/race_part.h) |
| `0C08BE20` |  | `AVersusRace::Init` | versus race enter | [sequence/race_part.h](sequence/race_part.h) |
| `0C08BE80` |  | `AVersusRace::Exec` | versus race update | [sequence/race_part.h](sequence/race_part.h) |
| `0C08BEE0` |  | `AVersusRace::Exit` | versus race release | [sequence/race_part.h](sequence/race_part.h) |
| `0C08BF60` |  |  | versus race begin from load | [sequence/race_part.h](sequence/race_part.h) |
| `0C08BFA0` |  |  | versus race receive result | [sequence/race_part.h](sequence/race_part.h) |
| `0C08C280` |  | `AVersusSSNClose::Init` | versus session close enter | [hardware/README.md](hardware/README.md) |
| `0C08C420` |  | `AVersusSSNClose::Exec` | versus session close update | [hardware/README.md](hardware/README.md) |
| `0C08C500` |  |  | versus session closed event | [hardware/README.md](hardware/README.md) |
| `0C08C680` |  | `AVersusEjectCard::Exec` | versus card eject tick | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08C980` |  | `AVersusGameOver::Init` | versus game over open | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08CB20` | `update_linked_game_over` | `AVersusGameOver::Exec` | versus game over tick | [credits/credits.h](credits/credits.h) |
| `0C08CC20` |  | `AVersusGameOver::Exit` | versus game over close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08E1C0` | `open_story` | `AVisit::Init` | visit start | [sequence/session.h](sequence/session.h) |
| `0C08E400` | `update_story` | `AVisit::Exec` | visit update | [sequence/session.h](sequence/session.h) |
| `0C08E900` |  | `AVisit::Exit` | visit end | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08EF60` |  | `AVisitSelect::Init` | visit select enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08F100` |  | `AVisitSelect::Exec` | visit select update | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C08F780` |  | `AVisitRivalAppear::Exec` | visit rival appear update | [story/first_draft.h](story/first_draft.h) |
| `0C08FE00` |  | `AVisitCourseLoading::Init` | visit course load enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C090040` |  | `AVisitCourseLoading::Exec` | visit course load update | [loading/scenes.h](loading/scenes.h) |
| `0C0907E0` | `race_mode` |  | rival race create child | [sequence/race_part.h](sequence/race_part.h) |
| `0C090960` | `open_race` | `ARivalRace::Init` | rival race enter | [sequence/race_part.h](sequence/race_part.h) |
| `0C0909A0` | `update_race_part` | `ARivalRace::Exec` | rival race update | [sequence/race_part.h](sequence/race_part.h) |
| `0C090A00` | `close_race` | `ARivalRace::Exit` | rival race release | [sequence/race_part.h](sequence/race_part.h) |
| `0C090A80` | `load_race` |  | rival race begin from load | [sequence/race_part.h](sequence/race_part.h) |
| `0C090AC0` | `keep_result` |  | rival race receive result | [sequence/race_part.h](sequence/race_part.h) |
| `0C090EE0` |  | `AVisitSSNClose::Exec` | visit session close update | [hardware/README.md](hardware/README.md) |
| `0C0915C0` | `story_points` |  | build race result | [story/rivals.h](story/rivals.h) |
| `0C091E20` |  | `AVisitRivalWon::Exec` | visit rival won update | [story/SCREENS.md](story/SCREENS.md) |
| `0C092520` |  | `AVisitRivalLost::Exec` | visit rival lost update | [story/SCREENS.md](story/SCREENS.md) |
| `0C092A20` |  | `AVisitConquestPass::Exec` | visit conquest pass update | [story/first_draft.h](story/first_draft.h) |
| `0C092E80` |  | `AVisitContinue::Exec` | visit continue update | [story/first_draft.h](story/first_draft.h) |
| `0C093380` |  | `AVisitRivalChallenge1::Exec` | visit rival challenge1 update | [story/first_draft.h](story/first_draft.h) |
| `0C0939C0` |  | `AVisitRivalChallenge2::Exec` | visit challenge2 update | [story/first_draft.h](story/first_draft.h) |
| `0C0940C0` |  | `AVisitRivalChallenge3::Exec` | visit challenge3 update | [story/first_draft.h](story/first_draft.h) |
| `0C094600` |  | `AVisitActionSelect::Exec` | visit action update | [story/first_draft.h](story/first_draft.h) |
| `0C094B00` |  | `AVisitEnding::Exec` | visit ending update | [story/first_draft.h](story/first_draft.h) |
| `0C094F80` |  | `AVisitBuyCard::Exec` | visit buy card update | [story/first_draft.h](story/first_draft.h) |
| `0C095180` |  | `AVisitEjectCard::Exec` | visit eject update | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C0955E0` |  | `AVisitGameOver::Init` | visit game over initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C095780` |  | `AVisitGameOver::Exec` | visit game over update | [credits/credits.h](credits/credits.h) |
| `0C095D80` |  | `AWarningSeq::Exec` | warning sequence update | [attract/first_screens.h](attract/first_screens.h) |
| `0C096200` |  |  | start position query | [rules/course_path.h](rules/course_path.h) |
| `0C099360` | `distance_along` |  | start position progress distance | [rules/course_path.h](rules/course_path.h) |
| `0C099460` | `centre_point` |  | start sequence position | [rules/course_path.h](rules/course_path.h) |
| `0C099540` | `direction_at` |  | start position direction | [rules/course_path.h](rules/course_path.h) |
| `0C0998E0` | `path_files` |  | start position payload load | [loading/course.h](loading/course.h) |
| `0C09A300` |  |  | start position ready | [loading/course.h](loading/course.h) |
| `0C09AF60` |  |  | start sequence period | [scenery/README.md](scenery/README.md) |
| `0C09BBE0` |  |  | set | [cards/name_entry.h](cards/name_entry.h) |
| `0C09BC00` |  |  | selection controller reset | [story/SCREENS.md](story/SCREENS.md) |
| `0C09BC20` |  |  | set | [cards/name_entry.h](cards/name_entry.h) |
| `0C09BC40` |  |  | selection controller update | [cards/counter.h](cards/counter.h) |
| `0C09C0E0` |  |  | selection position set | [cards/name_entry.h](cards/name_entry.h) |
| `0C09C140` |  |  | selection position update | [cards/name_entry.h](cards/name_entry.h) |
| `0C09C200` | `lay_out_dial` |  | threshold selection construct | [story/selection.h](story/selection.h) |
| `0C09C580` | `turn_dial` |  | threshold selection step | [story/selection.h](story/selection.h) |
| `0C09C960` | `blend` |  | motion vector blend | [camera/camera.h](camera/camera.h) |
| `0C09C9C0` |  |  | camera shake step | [camera/camera.h](camera/camera.h) |
| `0C09CBC0` |  |  | camera state construct | [camera/camera.h](camera/camera.h) |
| `0C09D020` | `stop_shaking` |  | controller motion reset | [camera/camera.h](camera/camera.h) |
| `0C09D100` |  |  | controller motion matrix | [camera/camera.h](camera/camera.h) |
| `0C09D2C0` | `place_of` |  | motion matrix | [camera/camera.h](camera/camera.h) |
| `0C09D5C0` |  |  | race camera load record | [camera/shots.h](camera/shots.h) |
| `0C09D640` | `set_up` |  | race camera apply record | [camera/camera.h](camera/camera.h) |
| `0C09D7C0` | `update` |  | race camera update | [camera/camera.h](camera/camera.h) |
| `0C09DA80` | `place_of` |  | race camera matrix | [camera/camera.h](camera/camera.h) |
| `0C09DBC0` | `cut_to_wanted` |  | race camera transition end | [camera/camera.h](camera/camera.h) |
| `0C09DC80` |  |  | fixed camera load record | [camera/shots.h](camera/shots.h) |
| `0C09DCE0` | `set_up` |  | fixed camera apply preset | [camera/camera.h](camera/camera.h) |
| `0C09DF00` | `update` |  | motion response update | [camera/camera.h](camera/camera.h) |
| `0C09E020` | `glide_from` |  | motion transition begin | [camera/camera.h](camera/camera.h) |
| `0C09E0C0` | `cut_to_wanted` |  | motion transition end | [camera/camera.h](camera/camera.h) |
| `0C09E160` | `update_by_hand` |  | control camera update | [camera/by_hand.h](camera/by_hand.h) |
| `0C09E380` | `hang_at` |  | control camera2 set base position | [camera/by_hand.h](camera/by_hand.h) |
| `0C09E3C0` | `update_by_hand` |  | control camera2 update | [camera/by_hand.h](camera/by_hand.h) |
| `0C09E880` |  |  | lating camera load record | [camera/shots.h](camera/shots.h) |
| `0C09E8E0` | `set_up` |  | lating camera apply record | [camera/trackside.h](camera/trackside.h) |
| `0C09EB00` | `looked_at` |  | lating camera world offset | [camera/trackside.h](camera/trackside.h) |
| `0C09EC00` | `update` |  | lating camera update | [camera/trackside.h](camera/trackside.h) |
| `0C09F040` | `cut_to_wanted` |  | lating camera transition end | [camera/trackside.h](camera/trackside.h) |
| `0C09F340` | `zoomed_position` |  | camera zoom position | [camera/trackside.cpp](camera/trackside.cpp) |
| `0C09F600` |  |  | two pose shake position | [leftovers/README.md](leftovers/README.md) |
| `0C09F860` |  |  | zoom camera load record | [camera/shots.h](camera/shots.h) |
| `0C09F8E0` | `set_up` |  | zoom camera apply record | [camera/trackside.h](camera/trackside.h) |
| `0C09FBA0` | `update` |  | zoom camera update | [camera/trackside.h](camera/trackside.h) |
| `0C09FD00` | `glide_from` |  | zoom camera transition begin | [camera/trackside.h](camera/trackside.h) |
| `0C09FD40` | `cut_to_wanted` |  | zoom camera transition end | [camera/trackside.h](camera/trackside.h) |
| `0C09FF20` |  |  | zoom size camera load record | [camera/shots.h](camera/shots.h) |
| `0C09FFA0` | `set_up` |  | zoom size camera apply record | [camera/trackside.h](camera/trackside.h) |
| `0C0A0040` |  |  | zoom size camera position | [camera/trackside.h](camera/trackside.h) |
| `0C0A0160` |  |  | size fix camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A01C0` | `set_up` |  | size fix camera apply record | [camera/trackside.h](camera/trackside.h) |
| `0C0A02E0` | `cut_to_wanted` |  | sizefix camera transition end | [camera/trackside.h](camera/trackside.h) |
| `0C0A03C0` | `update` |  | sizefix camera update | [camera/trackside.h](camera/trackside.h) |
| `0C0A0460` |  |  | car around camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A04E0` | `set_up` |  | car around camera apply record | [camera/camera.h](camera/camera.h) |
| `0C0A05E0` | `update` |  | car around camera update | [camera/camera.h](camera/camera.h) |
| `0C0A0640` | `cut_to_wanted` |  | car around camera transition end | [camera/camera.h](camera/camera.h) |
| `0C0A06A0` | `place_of` |  | car around camera matrix | [camera/camera.h](camera/camera.h) |
| `0C0A0780` |  |  | car to car camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A0800` |  |  | car to car camera bind cars | [camera/shots.h](camera/shots.h) |
| `0C0A0840` | `set_up` |  | car to car camera apply record | [camera/trackside.h](camera/trackside.h) |
| `0C0A0C40` | `update` |  | car to car camera update | [camera/trackside.h](camera/trackside.h) |
| `0C0A0EE0` |  |  | count change camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A0F20` | `set_up` |  | count change camera apply record | [camera/camera.h](camera/camera.h) |
| `0C0A1040` | `update` |  | count change camera update | [camera/camera.h](camera/camera.h) |
| `0C0A11E0` |  |  | homing car camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A12E0` | `other_car_is_nearer` |  | homing car camera update | [camera/trackside.h](camera/trackside.h) |
| `0C0A1480` |  |  | one frame camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A1580` | `frame_two_cars` |  | one frame camera world target | [camera/trackside.h](camera/trackside.h) |
| `0C0A1A80` |  |  | fixed shake camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A1AE0` |  |  | fixed shake camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A1B20` | `set_up` |  | fixed shake camera apply record | [camera/camera.h](camera/camera.h) |
| `0C0A1C20` | `update` |  | fixed shake camera update | [camera/camera.h](camera/camera.h) |
| `0C0A1F40` |  |  | rail camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A1FA0` | `set_up` |  | rail camera apply record | [camera/trackside.h](camera/trackside.h) |
| `0C0A2080` | `cut_to_wanted` |  | rail camera transition end | [camera/trackside.h](camera/trackside.h) |
| `0C0A2120` | `update` |  | rail camera update | [camera/trackside.h](camera/trackside.h) |
| `0C0A2220` | `set_up` |  | race camera pair apply record | [camera/camera.h](camera/camera.h) |
| `0C0A23E0` | `update` |  | rail camera2 update | [camera/camera.h](camera/camera.h) |
| `0C0A2640` |  |  | garage camera load preset | [camera/shots.h](camera/shots.h) |
| `0C0A26C0` | `set_up` |  | garage camera apply preset | [camera/camera.h](camera/camera.h) |
| `0C0A2880` | `update` |  | garage camera update | [camera/camera.h](camera/camera.h) |
| `0C0A2A00` | `place_of` |  | garage camera matrix | [camera/camera.h](camera/camera.h) |
| `0C0A2C00` |  |  | rotation camera load preset | [camera/shots.h](camera/shots.h) |
| `0C0A2C60` | `set_up_rotating` |  | rotation camera apply preset | [camera/camera.h](camera/camera.h) |
| `0C0A2D80` | `update_rotating` |  | update | [camera/camera.h](camera/camera.h) |
| `0C0A2DA0` | `place_of_rotating` |  | rotate camera matrix | [camera/camera.h](camera/camera.h) |
| `0C0A2F80` |  |  | updown camera load preset | [camera/shots.h](camera/shots.h) |
| `0C0A2FE0` | `set_up_nodding` |  | updown camera apply preset | [camera/camera.h](camera/camera.h) |
| `0C0A3100` | `update_nodding` |  | updown camera advance | [camera/camera.h](camera/camera.h) |
| `0C0A3140` | `place_of_nodding` |  | updown camera matrix | [camera/camera.h](camera/camera.h) |
| `0C0A3320` |  |  | load car camera load record | [camera/shots.h](camera/shots.h) |
| `0C0A3380` | `set_up` |  | load car camera apply record | [camera/trackside.h](camera/trackside.h) |
| `0C0A33E0` |  |  | load car camera position | [loading/cameras.h](loading/cameras.h) |
| `0C0A34E0` | `update` |  | load car camera update | [camera/trackside.h](camera/trackside.h) |
| `0C0A3760` |  |  | motion base update | [leftovers/README.md](leftovers/README.md) |
| `0C0A37C0` |  |  | empty function | [camera/shots.h](camera/shots.h) |
| `0C0A37E0` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A3920` |  |  | empty function | [camera/shots.h](camera/shots.h) |
| `0C0A3A00` |  |  | race camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A3A40` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A3B80` |  |  | set | [camera/shots.h](camera/shots.h) |
| `0C0A3CE0` |  |  | copy block f8 | [camera/shots.h](camera/shots.h) |
| `0C0A3D20` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A3E80` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A3FC0` | `write_place_into_shot` |  | control camera2 write preset | [camera/by_hand.h](camera/by_hand.h) |
| `0C0A4040` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A4180` |  |  | lating camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A41C0` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A4300` |  |  | set | [camera/shots.h](camera/shots.h) |
| `0C0A44E0` |  |  | zoom camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A4520` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A4680` |  |  | zoom camera bind car | [camera/shots.h](camera/shots.h) |
| `0C0A4880` |  |  | zoom size camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A48C0` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A4B40` |  |  | size fix camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A4B80` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A4E00` |  |  | car around camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A4E40` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A5140` |  |  | copy block f8 | [camera/shots.h](camera/shots.h) |
| `0C0A5180` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A5460` | `restart` |  | count change camera transition end | [camera/camera.h](camera/camera.h) |
| `0C0A5540` |  |  | count change camera transition begin | [camera/camera.h](camera/camera.h) |
| `0C0A5620` |  |  | count change camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A5660` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A5C40` |  |  | homing car camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A5C80` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A6260` |  |  | one frame camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A62A0` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A6680` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A68E0` | `glide_from` |  | rail camera transition begin | [camera/trackside.h](camera/trackside.h) |
| `0C0A69A0` |  |  | rail camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A69E0` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A6D20` |  |  | garage camera write preset | [camera/shots.h](camera/shots.h) |
| `0C0A6D60` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A6F40` |  |  | copy block f8 | [camera/shots.h](camera/shots.h) |
| `0C0A6F80` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A7160` |  |  | copy block f8 | [camera/shots.h](camera/shots.h) |
| `0C0A71A0` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A7360` |  |  | load car camera write record | [camera/shots.h](camera/shots.h) |
| `0C0A73A0` |  |  | pool create | [camera/shots.h](camera/shots.h) |
| `0C0A7D80` |  |  | dual sizefix camera setup | [loading/cameras.h](loading/cameras.h) |
| `0C0A87C0` |  |  | install count change camera pair | [loading/README.md](loading/README.md) |
| `0C0A8C60` |  |  | race camera pair setup | [camera/director.h](camera/director.h) |
| `0C0A91E0` |  |  | camera manager select index | [camera/README.md](camera/README.md) |
| `0C0A9220` | `camera_at` |  | camera manager camera at | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0A9260` | `add_camera` |  | camera manager attach | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0A92A0` | `add_in_front` |  | camera manager prepend | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0A92E0` | `insert_after` |  | camera manager insert after | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0A9380` |  |  | camera manager replace selected | [camera/README.md](camera/README.md) |
| `0C0A9420` | `remove_camera` |  | camera manager remove | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0A9900` |  |  | race manager initialize | [camera/camera.h](camera/camera.h) |
| `0C0A9DA0` | `next_camera` |  | record cursor advance | [camera/director.h](camera/director.h) |
| `0C0A9E40` | `previous_camera` |  | camera manager step backward | [camera/director.h](camera/director.h) |
| `0C0A9EE0` | `update_current` |  | controller mode matrix | [camera/director.h](camera/director.h) |
| `0C0AA000` |  |  | camera element create | [loading/cameras.h](loading/cameras.h) |
| `0C0ABF00` | `write_camera_file` |  | camera manager write records | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0ABFA0` |  |  | camera manager load records | [loading/cameras.h](loading/cameras.h) |
| `0C0AC080` |  |  | live camera construct | [devtools/README.md](devtools/README.md) |
| `0C0AC2C0` |  | `CLiveCamMgr::~CLiveCamMgr` | live camera manager destroy | [devtools/README.md](devtools/README.md) |
| `0C0AC320` |  |  | camera set progress | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0AC380` |  |  | live camera area at | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0AC3C0` | `close_gaps` |  | live camera recompute area endpoints | [camera/director.h](camera/director.h) |
| `0C0AC440` | `add_camera` |  | live camera insert | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0AC5E0` | `add_in_front` |  | live camera prepend | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0AC780` | `insert_after` |  | live camera insert after | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0AC960` | `remove_camera` |  | live camera remove | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0ACA20` | `choose_by_progress` |  | live camera update | [camera/director.h](camera/director.h) |
| `0C0ACB20` |  |  | live camera write records | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0ACBA0` |  |  | live camera load records | [loading/cameras.h](loading/cameras.h) |
| `0C0ACDE0` |  |  | area node construct | [loading/cameras.h](loading/cameras.h) |
| `0C0AD0C0` |  |  | area node get first bits | [devtools/README.md](devtools/README.md) |
| `0C0AD120` |  |  | area node direction | [devtools/README.md](devtools/README.md) |
| `0C0AD160` |  |  | attract camera construct | [devtools/README.md](devtools/README.md) |
| `0C0AD3A0` |  | `CAdvCamMgr::~CAdvCamMgr` | attract camera manager destroy | [devtools/README.md](devtools/README.md) |
| `0C0AD480` |  |  | attract camera insert | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0AD620` |  |  | attract camera prepend | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0AD7C0` |  |  | attract camera insert after | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0AD9A0` |  |  | attract camera remove | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0ADA60` |  |  | scene controller matrix | [leftovers/README.md](leftovers/README.md) |
| `0C0ADAC0` |  |  | attract camera write records | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0ADCE0` |  |  | attract camera load records | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0AE9A0` |  |  | card reader upload records | [hardware/card_tests.cpp](hardware/card_tests.cpp) |
| `0C0AEAA0` | `prepare_star` |  | card record progress | [cards/printing.h](cards/printing.h) |
| `0C0AEF80` |  |  | card cleaning insert state | [attract/card_cleaning.h](attract/card_cleaning.h) |
| `0C0AEFA0` |  |  | card prompt ready | [cards/counter.h](cards/counter.h) |
| `0C0AF3E0` |  |  | card reader notice draw | [cards/session.h](cards/session.h) |
| `0C0AF440` | `card_message` |  | card reader error ui | [cards/session.h](cards/session.h) |
| `0C0AF820` |  |  | card reader poll | [cards/counter.h](cards/counter.h) |
| `0C0AF860` |  |  | card reader notice acknowledge | [cards/counter.h](cards/counter.h) |
| `0C0AF900` | `ask_new_card` |  | card reader try command2 | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C0AF960` | `ask_eject` |  | card finish request | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C0AF9A0` | `ask_open_shutter` |  | card reader acknowledge | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C0AFA20` | `ask_close_shutter` |  | card reader alternate acknowledge | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C0AFAA0` | `ask_take_in` |  | card reader conditional read | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C0AFB00` |  |  | card pack current | [cards/session.h](cards/session.h) |
| `0C0AFB20` |  |  | card apply bfs0 | [cards/session.h](cards/session.h) |
| `0C0AFB60` |  |  | call | [cards/session.h](cards/session.h) |
| `0C0AFB80` |  |  | call | [cards/session.h](cards/session.h) |
| `0C0AFC60` | `make_stripe` |  | card prepare save | [cards/tracks.h](cards/tracks.h) |
| `0C0AFD00` | `read_stripe` |  | card load bff7 | [cards/tracks.h](cards/tracks.h) |
| `0C0AFDC0` |  |  | card load bfs0 | [cards/tracks.h](cards/tracks.h) |
| `0C0AFE80` |  |  | card load bhr3 | [cards/tracks.h](cards/tracks.h) |
| `0C0AFF20` |  |  | card submit read | [cards/session.h](cards/session.h) |
| `0C0AFF80` |  |  | card submit write | [cards/session.h](cards/session.h) |
| `0C0AFFE0` |  |  | card text from five bit record | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C0B02A0` | `print_front` |  | card text output | [cards/printing.h](cards/printing.h) |
| `0C0B0580` |  |  | card control line output | [cards/session.h](cards/session.h) |
| `0C0B0620` | `print_courses` |  | card group output | [cards/printing.h](cards/printing.h) |
| `0C0B0780` | `print_stars` |  | card save finalize | [cards/printing.h](cards/printing.h) |
| `0C0B0920` |  |  | card reader status | [cards/README.md](cards/README.md) |
| `0C0B09C0` | `reader_empty` |  | card reader idle | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C0B0A20` | `card_ready` |  | card output ready | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C0B0AE0` |  |  | card reader enabled | [attract/demo.h](attract/demo.h) |
| `0C0B0B20` |  |  | card cleaning begin | [attract/card_cleaning.h](attract/card_cleaning.h) |
| `0C0B0B80` |  |  | card cleaning clear state | [startup/program.h](startup/program.h) |
| `0C0B0BC0` |  |  | read global early | [panels/card.h](panels/card.h) |
| `0C0B0BE0` |  |  | card cleaning phase | [attract/card_cleaning.h](attract/card_cleaning.h) |
| `0C0B0C00` |  |  | set | [cards/counter.h](cards/counter.h) |
| `0C0B0C40` | `return_any_card` |  | card completion poll | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C0B0DE0` | `test_reading` |  | card restore bhr poll | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C0B0F40` | `test_writing` |  | card write record poll | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C0B1080` | `test_printing` |  | card write text poll | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C0B1220` | `take_card` |  | card insert poll | [cards/session.h](cards/session.h) |
| `0C0B1380` | `read_card_data` |  | card read poll | [cards/session.h](cards/session.h) |
| `0C0B15C0` | `give_card_back` |  | card notice recovery poll | [cards/session.h](cards/session.h) |
| `0C0B1700` | `first_save` |  | card command2 sequence poll | [cards/session.h](cards/session.h) |
| `0C0B1820` | `replace_card` |  | card hosi save poll | [cards/session.h](cards/session.h) |
| `0C0B1C20` | `renew_in_place` |  | card flag rewrite poll | [cards/session.h](cards/session.h) |
| `0C0B1DA0` | `replace_old_version` |  | card delayed save poll | [cards/session.h](cards/session.h) |
| `0C0B2160` | `finish_game` |  | card progress outer | [cards/session.h](cards/session.h) |
| `0C0B2600` | `go_on_without_card` |  | card without card poll | [cards/session.h](cards/session.h) |
| `0C0B2720` | `finish_without_saving` |  | card idle finish poll | [cards/session.h](cards/session.h) |
| `0C0B2880` | `start_card_reader` |  | card record upload poll | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C0B2A00` | `clean_reader` |  | card cleaning step | [cards/counter.h](cards/counter.h) |
| `0C0B2C00` | `test_everything` |  | card readback test poll | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C0B2EE0` | `endurance_step` |  | card mechanical step | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C0B3140` | `check_card_reader` |  | card notice recovery poll | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C0B37C0` |  |  | cam apl manager construct | [devtools/README.md](devtools/README.md) |
| `0C0B4200` |  | `iCamAplMgr::~iCamAplMgr` | cam apl manager destroy | [devtools/README.md](devtools/README.md) |
| `0C0B4260` |  | `iCamAplMgr::Init` | cam apl manager initialize sound | [devtools/README.md](devtools/README.md) |
| `0C0B4280` | `update_camera_setting` | `iCamAplMgr::Exec` | cam apl manager update | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0B44E0` |  | `iCamAplMgr::Exit` | cam apl manager release camera | [devtools/README.md](devtools/README.md) |
| `0C0B4540` |  |  | cam apl mode construct | [devtools/README.md](devtools/README.md) |
| `0C0B4660` |  | `iCamAplMode::~iCamAplMode` | cam apl mode destroy | [devtools/README.md](devtools/README.md) |
| `0C0B46E0` |  |  | cam apl check buffer | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0B4740` |  |  | cam apl submit buffer | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0B47C0` |  |  | cam apl mode ctr cam construct | [devtools/README.md](devtools/README.md) |
| `0C0B4BC0` | `step_course_point` |  | cam apl control update | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0B4CC0` |  |  | cam apl control draw label | [devtools/README.md](devtools/README.md) |
| `0C0B4D00` |  |  | cam apl control submit matrix | [devtools/README.md](devtools/README.md) |
| `0C0B4D60` |  |  | cam apl control reset | [devtools/README.md](devtools/README.md) |
| `0C0B4DA0` |  |  | cam apl mode car vtr construct | [devtools/README.md](devtools/README.md) |
| `0C0B5B20` |  | `iCamAplModeCarVTR::~iCamAplModeCarVTR` | cam apl recording destroy | [devtools/README.md](devtools/README.md) |
| `0C0B5C60` | `update_recorder` |  | cam apl car vtr update | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0B66C0` |  |  | cam apl recording draw label | [devtools/README.md](devtools/README.md) |
| `0C0B6700` |  |  | cam apl recording submit matrix | [devtools/README.md](devtools/README.md) |
| `0C0B6740` |  |  | cam apl recording reset | [devtools/README.md](devtools/README.md) |
| `0C0B67A0` |  |  | cam apl node scene delegate | [devtools/README.md](devtools/README.md) |
| `0C0B6860` |  |  | cam apl node action delegate | [devtools/README.md](devtools/README.md) |
| `0C0B6880` |  |  | cam apl node begin | [devtools/README.md](devtools/README.md) |
| `0C0B6AB6` |  |  | cam apl node course | [devtools/README.md](devtools/README.md) |
| `0C0B6D7A` |  |  | cam apl node finish | [devtools/README.md](devtools/README.md) |
| `0C0B7BA0` |  | `iCamAplNode::~iCamAplNode` | cam apl node destroy | [devtools/README.md](devtools/README.md) |
| `0C0B7C60` |  |  | cam apl node effect lifecycle | [devtools/README.md](devtools/README.md) |
| `0C0B7F20` |  |  | cam apl node effects | [devtools/README.md](devtools/README.md) |
| `0C0B8300` | `next_mode` |  | cam apl node update | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0B84C0` |  |  | cam apl node select | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0B8500` |  |  | cam apl node selected action | [devtools/README.md](devtools/README.md) |
| `0C0B8540` |  |  | cam apl rel construct | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0B8A20` |  | `iCamAplRel::~iCamAplRel` | cam apl rel destroy | [devtools/README.md](devtools/README.md) |
| `0C0B8A60` |  |  | load recorded camera application | [leftovers/README.md](leftovers/README.md) |
| `0C0B91A0` |  |  | camera parameter construct normal | [devtools/README.md](devtools/README.md) |
| `0C0BBB00` |  | `iCamAplModeParam::~iCamAplModeParam` | camera parameter destroy | [devtools/README.md](devtools/README.md) |
| `0C0BBC20` | `fields_of` |  | camera parameter mask | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0BBE40` | `write_shot` |  | camera parameter serialize | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0BBF80` | `read_shot` |  | camera parameter apply | [devtools/camera_shots.h](devtools/camera_shots.h) |
| `0C0BC080` |  |  | camera parameter create selected | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0BC0C0` |  |  | camera parameter replace actions | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0BC140` | `update_editor` |  | camera parameter update | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0BCAC0` |  |  | camera parameter load matrix | [devtools/README.md](devtools/README.md) |
| `0C0BCB20` |  |  | camera parameter reset view | [devtools/README.md](devtools/README.md) |
| `0C0BCB80` |  |  | camera parameter set pair | [devtools/README.md](devtools/README.md) |
| `0C0BCBA0` |  |  | camp relay construct | [devtools/README.md](devtools/README.md) |
| `0C0BDB80` |  | `iCAMPRelay::~iCAMPRelay` | camp relay destroy | [devtools/README.md](devtools/README.md) |
| `0C0BDBC0` | `update_stretch_editor` |  | camp relay update | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0BE080` |  |  | recorded camera find frame | [devtools/README.md](devtools/README.md) |
| `0C0BE1C0` |  |  | camp advanced construct | [devtools/README.md](devtools/README.md) |
| `0C0BEF60` |  | `iCAMPAdv::~iCAMPAdv` | camp advanced destroy | [devtools/README.md](devtools/README.md) |
| `0C0BEF80` |  |  | camp advanced export channels | [devtools/README.md](devtools/README.md) |
| `0C0BF120` |  |  | camp advanced update | [devtools/README.md](devtools/README.md) |
| `0C0BF9A0` |  |  | camp advanced bind views | [devtools/README.md](devtools/README.md) |
| `0C0BF9E0` |  |  | set | [race/collision.h](race/collision.h) |
| `0C0C0840` |  |  | surface find triangle | [UNUSED.md](UNUSED.md) |
| `0C0C0A40` |  |  | surface height normal | [cars/ASSEMBLY.md](cars/ASSEMBLY.md) |
| `0C0C12C0` |  |  | surface trace point | [cars/ASSEMBLY.md](cars/ASSEMBLY.md) |
| `0C0C15E0` |  |  | surface query height or wall | [UNUSED.md](UNUSED.md) |
| `0C0C16A0` |  |  | surface query segment | [UNUSED.md](UNUSED.md) |
| `0C0C1920` |  |  | surface relocate mesh | [UNUSED.md](UNUSED.md) |
| `0C0C1D20` |  | `iConquer::~iConquer` | conquer destroy | [devtools/README.md](devtools/README.md) |
| `0C0C1FC0` |  |  | navigation construct | [display/course_map.h](display/course_map.h) |
| `0C0C24C0` | `measure_route` |  | navigation initialize | [display/course_map.h](display/course_map.h) |
| `0C0C2EC0` | `rival_dot` |  | navigation present | [display/course_map.h](display/course_map.h) |
| `0C0C3240` | `place_on_map` |  | navigation place | [display/course_map.h](display/course_map.h) |
| `0C0C3B60` | `follow` |  | evaluate race audio curve | [sound/engine_sound.h](sound/engine_sound.h) |
| `0C0C3C60` | `choose_engine_equipment` |  | select race audio mode | [sound/engine_sound.h](sound/engine_sound.h) |
| `0C0C3E20` |  |  | load race audio | [loading/race.h](loading/race.h) |
| `0C0C4200` |  |  | reset race audio channels | [sound/README.md](sound/README.md) |
| `0C0C4360` | `update_engine_sound` |  | update race audio | [sound/engine_sound.h](sound/engine_sound.h) |
| `0C0C5200` |  |  | transient overlay draw | [versus/versus.h](versus/versus.h) |
| `0C0C5380` |  |  | copy clipped packed rectangle | [models/README.md](models/README.md) |
| `0C0C5420` |  |  | font factory construct | [panels/text.h](panels/text.h) |
| `0C0C5C20` |  |  | font resource load | [panels/README.md](panels/README.md) |
| `0C0C5EE0` |  |  | card error notice factory | [cards/counter.h](cards/counter.h) |
| `0C0C60C0` |  |  | ifont talk factory | [panels/README.md](panels/README.md) |
| `0C0C64C0` | `empty_text` |  | ifont reset | [panels/text.h](panels/text.h) |
| `0C0C6540` |  |  | ifont set depth | [panels/README.md](panels/README.md) |
| `0C0C6560` | `draw_text` |  | ifont half angle draw | [panels/text.h](panels/text.h) |
| `0C0C66E0` | `draw_text_in_colour` |  | ifont draw | [panels/text.h](panels/text.h) |
| `0C0C68A0` |  |  | ifont draw snapshot | [panels/README.md](panels/README.md) |
| `0C0C68C0` |  |  | ifont draw snapshot alternate | [panels/README.md](panels/README.md) |
| `0C0C68E0` | `write_text` |  | ifont enqueue | [panels/text.h](panels/text.h) |
| `0C0C6A00` | `write_text` |  | ifont enqueue mode | [panels/text.h](panels/text.h) |
| `0C0C6C20` | `place_text` |  | card error notice position | [panels/text.h](panels/text.h) |
| `0C0C6CC0` | `new_line` |  | ifont advance line | [panels/text.h](panels/text.h) |
| `0C0C6D20` | `step` |  | ifont advance character | [panels/text.cpp](panels/text.cpp) |
| `0C0C6D60` |  |  | ifont advance character scaled | [panels/text.cpp](panels/text.cpp) |
| `0C0C6DA0` |  |  | set | [panels/text.h](panels/text.h) |
| `0C0C6FA0` | `still_reading` |  | ifont talk update pending | [panels/talk.h](panels/talk.h) |
| `0C0C6FE0` | `read_out` |  | ifont talk update reveal | [panels/talk.h](panels/talk.h) |
| `0C0C7080` |  |  | ifont talk draw current | [panels/README.md](panels/README.md) |
| `0C0C70A0` |  |  | ifont talk draw all temporarily | [panels/README.md](panels/README.md) |
| `0C0C7400` |  |  | igame2d construct | [display/RACE_DISPLAY.md](display/RACE_DISPLAY.md) |
| `0C0C8A80` | `update_start_signal` |  | igame2d animation update | [display/race_display.h](display/race_display.h) |
| `0C0C8D80` |  |  | igame2d alternate hud draw | [display/race_display.h](display/race_display.h) |
| `0C0C9540` |  |  | igame2d lap marker update | [display/race_display.h](display/race_display.h) |
| `0C0C96A0` | `draw_race_display` |  | igame2d race hud draw | [display/race_display.h](display/race_display.h) |
| `0C0C9F20` |  |  | game2d visit construct | [display/RACE_DISPLAY.md](display/RACE_DISPLAY.md) |
| `0C0CAE20` | `draw_race_with_rival` |  | visit race hud present | [display/race_display.h](display/race_display.h) |
| `0C0CB4C0` |  |  | game2d ta construct | [display/RACE_DISPLAY.md](display/RACE_DISPLAY.md) |
| `0C0CEB20` | `draw_time_attack` |  | ta race hud present | [display/race_display.h](display/race_display.h) |
| `0C0CF620` |  |  | visit character text query | [panels/README.md](panels/README.md) |
| `0C0CF700` |  |  | visit character text output | [panels/README.md](panels/README.md) |
| `0C0CF960` |  |  | visit selected text query | [panels/README.md](panels/README.md) |
| `0C0CFA60` |  |  | visit selected text output | [panels/README.md](panels/README.md) |
| `0C0CFF60` | `update_letters` |  | game over animate | [credits/letters.h](credits/letters.h) |
| `0C0D0400` |  |  | scene object flag set | [leftovers/README.md](leftovers/README.md) |
| `0C0D0440` | `open_station` | `iGasStand::Init` | gas stand initialize | [attract/petrol_station.h](attract/petrol_station.h) |
| `0C0D0D20` | `update_station` | `iGasStand::Exec` | gas stand update | [attract/petrol_station.h](attract/petrol_station.h) |
| `0C0D0F60` |  |  | gas stand present | [attract/station_page.h](attract/station_page.h) |
| `0C0D2900` |  |  | grid uv select cell | [models/screen_picture.h](models/screen_picture.h) |
| `0C0D29A0` |  |  | scene highlight owner | [effects/README.md](effects/README.md) |
| `0C0D2E20` |  |  | scene shadow group construct | [cars/ASSEMBLY.md](cars/ASSEMBLY.md) |
| `0C0D36A0` | `update_glare` |  | collision objects update | [effects/glare.h](effects/glare.h) |
| `0C0D3B00` |  |  | collision objects draw | [display/race_picture.h](display/race_picture.h) |
| `0C0D3B80` |  |  | scene flash flush | [effects/glare.h](effects/glare.h) |
| `0C0D3BE0` |  |  | scene shadow record construct | [cars/ASSEMBLY.md](cars/ASSEMBLY.md) |
| `0C0D40A0` |  |  | collision object draw | [effects/README.md](effects/README.md) |
| `0C0D41A0` |  |  | initialize analog channel order | [devtools/README.md](devtools/README.md) |
| `0C0D4260` | `start_pedals` |  | three channel snapshot | [story/selection.h](story/selection.h) |
| `0C0D42C0` |  |  | analog history update | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C0D4300` | `pressed` |  | analog latch press | [story/selection.h](story/selection.h) |
| `0C0D43A0` | `wheel_position` |  | analog primary offset | [story/selection.h](story/selection.h) |
| `0C0D4400` |  |  | analog objects lifetime | [devtools/README.md](devtools/README.md) |
| `0C0D4960` |  |  | leaf effect replace | [attract/film.h](attract/film.h) |
| `0C0D4B60` | `throw_up_leaves` |  | particle three model burst | [scenery/leaves.h](scenery/leaves.h) |
| `0C0D4C80` |  |  | shadow construct | [cars/ASSEMBLY.md](cars/ASSEMBLY.md) |
| `0C0D4EA0` |  |  | base light default construct | [cars/headlights.h](cars/headlights.h) |
| `0C0D50A0` | `light_the_road` |  | base light project | [cars/headlights.h](cars/headlights.h) |
| `0C0D5320` |  |  | collision record fanout | [cars/README.md](cars/README.md) |
| `0C0D5380` |  |  | wall light construct | [cars/headlights.h](cars/headlights.h) |
| `0C0D55A0` |  | `iLightObjWall::~iLightObjWall` | wall light destroy | [cars/README.md](cars/README.md) |
| `0C0D5620` | `light_the_walls` |  | wall light project | [cars/headlights.h](cars/headlights.h) |
| `0C0D5E40` | `smoke_of` |  | manga smoke draw | [devtools/manga.h](devtools/manga.h) |
| `0C0D60E0` |  |  | manga scene construct | [devtools/manga.h](devtools/manga.h) |
| `0C0D6920` | `remember_cars` |  | manga scene capture | [devtools/manga.h](devtools/manga.h) |
| `0C0D6BC0` |  |  | manga scene transition | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C0D6DA0` |  |  | test run sample camera | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C0D6DE0` |  |  | manga scene apply camera | [devtools/README.md](devtools/README.md) |
| `0C0D6E40` | `next_exposure` |  | manga scene step | [devtools/manga.h](devtools/manga.h) |
| `0C0D6EA0` | `update_manga_page` |  | manga scene control | [devtools/manga.h](devtools/manga.h) |
| `0C0D7020` |  |  | manga scene begin side | [devtools/manga.h](devtools/manga.h) |
| `0C0D70A0` |  |  | manga scene end side | [devtools/manga.h](devtools/manga.h) |
| `0C0D70E0` |  |  | manga scene submit nodes | [devtools/manga.h](devtools/manga.h) |
| `0C0D7340` |  |  | manga scene refresh nodes | [devtools/manga.h](devtools/manga.h) |
| `0C0D7540` |  |  | manga scene draw opposite | [devtools/manga.h](devtools/manga.h) |
| `0C0D76A0` |  |  | manga scene present final | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C0D7700` |  |  | manga scene capture framebuffer | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C0D7780` |  |  | framebuffer grayscale | [models/screen_picture.h](models/screen_picture.h) |
| `0C0D7D60` | `first_material` |  | shadow find record | [models/edit.h](models/edit.h) |
| `0C0D7DE0` | `colour_of` |  | shadow bind model | [models/edit.h](models/edit.h) |
| `0C0D7E80` | `set_colour_of` |  | model color apply | [models/edit.h](models/edit.h) |
| `0C0D7EC0` |  |  | shadow submit model | [models/README.md](models/README.md) |
| `0C0D8240` |  |  | shadow load data | [models/README.md](models/README.md) |
| `0C0D8400` | `look_at_corners` |  | shadow scan model | [models/edit.h](models/edit.h) |
| `0C0D84A0` |  |  | shadow update vertices | [models/edit.h](models/edit.h) |
| `0C0D8A80` |  | `iModel::load` | scene bundle load | [models/model_file.h](models/model_file.h) |
| `0C0D9200` | `set_limits` |  | float record set limits | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D92A0` | `raise_number` |  | float record increment | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D92E0` | `lower_number` |  | float record decrement | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D9320` |  |  | float record print element | [devtools/README.md](devtools/README.md) |
| `0C0D9560` |  |  | unsigned record set limits | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D9600` |  |  | unsigned record increment | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D9640` |  |  | unsigned record decrement | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D9680` |  |  | unsigned record print element | [devtools/README.md](devtools/README.md) |
| `0C0D98C0` |  |  | signed record set limits | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D9960` |  |  | signed record increment | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D99A0` |  |  | signed record decrement | [devtools/value_page.h](devtools/value_page.h) |
| `0C0D99E0` |  |  | signed record print element | [devtools/README.md](devtools/README.md) |
| `0C0DA440` | `draw_course_name` |  | crs name position item | [panels/title.h](panels/title.h) |
| `0C0DA520` | `draw_which_rival` |  | crs name draw default | [panels/title.h](panels/title.h) |
| `0C0DA700` | `draw_race_words` |  | crs name draw selected | [panels/title.h](panels/title.h) |
| `0C0DACA0` | `draw_sprite_number` |  | sprite number draw packed | [panels/sprites.h](panels/sprites.h) |
| `0C0DAD20` | `draw_sprite_dashes` |  | sprite number draw alternate | [panels/sprites.h](panels/sprites.h) |
| `0C0DB0C0` | `draw_part` |  | sprite real number draw marker | [panels/sprites.h](panels/sprites.h) |
| `0C0DB120` | `draw_sprite_real_dashes` |  | sprite real number draw alternate | [panels/sprites.h](panels/sprites.h) |
| `0C0DB160` | `draw_sprite_real_number` |  | sprite real number draw | [panels/sprites.h](panels/sprites.h) |
| `0C0DB3C0` |  |  | sprite time draw markers | [panels/sprites.h](panels/sprites.h) |
| `0C0DB440` | `draw_sprite_no_time` |  | sprite time draw alternate | [panels/sprites.h](panels/sprites.h) |
| `0C0DB480` | `draw_sprite_time` |  | call | [panels/sprites.h](panels/sprites.h) |
| `0C0DB6C0` |  |  | sprite plus minus draw | [panels/sprites.h](panels/sprites.h) |
| `0C0DBB20` | `draw_number` |  | packed digit draw | [panels/numbers.h](panels/numbers.h) |
| `0C0DBC40` | `draw_no_number` |  | polygon number draw alternate | [panels/numbers.h](panels/numbers.h) |
| `0C0DBF80` | `draw_real_number` |  | ipolrealnum draw | [panels/numbers.h](panels/numbers.h) |
| `0C0DC1E0` |  |  | moving polygon number draw | [display/RACE_DISPLAY.md](display/RACE_DISPLAY.md) |
| `0C0DC780` |  |  | ipoltime construct | [panels/numbers.h](panels/numbers.h) |
| `0C0DCB80` | `draw_time` |  | ipoltime packed draw | [panels/numbers.h](panels/numbers.h) |
| `0C0DCBE0` |  |  | ipolplusminus construct | [panels/numbers.h](panels/numbers.h) |
| `0C0DCE80` | `draw_no_lead` |  | ipolplusminus marker row | [panels/numbers.h](panels/numbers.h) |
| `0C0DCF40` | `draw_lead` |  | ipolplusminus draw value | [panels/numbers.h](panels/numbers.h) |
| `0C0DD540` | `draw_no_time` |  | ipoltime bar draw | [panels/numbers.h](panels/numbers.h) |
| `0C0DD620` | `split_decimal` |  | decimal record set | [panels/numbers.h](panels/numbers.h) |
| `0C0DDA80` |  |  | car course count | [devtools/conditions.h](devtools/conditions.h) |
| `0C0DDAA0` |  |  | car tuning count | [devtools/conditions.h](devtools/conditions.h) |
| `0C0DDB60` |  |  | model color lookup | [panels/README.md](panels/README.md) |
| `0C0DDBA0` |  |  | table entry | [devtools/conditions.h](devtools/conditions.h) |
| `0C0DDBE0` | `password_picture` |  | card code to glyph | [panels/password.h](panels/password.h) |
| `0C0DDCE0` |  |  | record checksum | [records/README.md](records/README.md) |
| `0C0DE100` | `make_password` |  | record pack fields | [records/password.h](records/password.h) |
| `0C0DE2C0` | `read_password` |  | record unpack fields | [records/password.h](records/password.h) |
| `0C0DE6E0` | `make_password` |  | record pack sixteen | [records/password.h](records/password.h) |
| `0C0DE860` | `read_password` |  | record unpack sixteen | [records/password.h](records/password.h) |
| `0C0DE9A0` |  |  | path resource construct | [files/README.md](files/README.md) |
| `0C0DFB20` | `start_segment` |  | record range start | [camera/replay.h](camera/replay.h) |
| `0C0DFB40` |  |  | record range resume | [camera/replay.h](camera/replay.h) |
| `0C0DFBE0` | `advance` |  | record cursor advance | [camera/replay.cpp](camera/replay.cpp) |
| `0C0DFC20` | `rewind` |  | set | [camera/replay.cpp](camera/replay.cpp) |
| `0C0DFC60` | `next_segment` |  | record cursor next segment | [camera/replay.cpp](camera/replay.cpp) |
| `0C0DFDE0` | `rewind_all` |  | call | [camera/replay.h](camera/replay.h) |
| `0C0DFFE0` |  |  | call | [camera/replay.h](camera/replay.h) |
| `0C0E01E0` |  |  | call | [camera/replay.h](camera/replay.h) |
| `0C0E06E0` |  |  | record continuous initialize | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C0E0720` | `write_down` |  | record car pair | [camera/replay.h](camera/replay.h) |
| `0C0E0780` | `end_segment` |  | call | [camera/replay.h](camera/replay.h) |
| `0C0E0C40` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C0E0C60` | `record_last_minute` |  | record consumer update | [camera/replay.h](camera/replay.h) |
| `0C0E0D20` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C0E11C0` | `start_gate` |  | record gated initialize | [camera/replay.h](camera/replay.h) |
| `0C0E1200` | `record_after_gate` |  | record gated update | [camera/replay.h](camera/replay.h) |
| `0C0E1320` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C0E1340` |  |  | record adv construct | [camera/replay.h](camera/replay.h) |
| `0C0E17C0` | `record_shots` |  | record adv update | [camera/replay.h](camera/replay.h) |
| `0C0E1D40` |  |  | attract apply record | [attract/attract.h](attract/attract.h) |
| `0C0E1E00` |  |  | attract finish resources | [cars/assembly.h](cars/assembly.h) |
| `0C0E21C0` |  |  | ending car name attributes | [cars/README.md](cars/README.md) |
| `0C0E2560` |  | `iADemo::Init` | scene construct | [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md) |
| `0C0E31A0` |  |  | scene record activation | [attract/scenes.h](attract/scenes.h) |
| `0C0E3260` |  | `iADemo::Exec` | scene update | [attract/scenes.h](attract/scenes.h) |
| `0C0E3900` | `update_scene_smoke` |  | scene after car | [attract/scenes.h](attract/scenes.h) |
| `0C0E4000` | `update_scene_marks` |  | scene later trails | [attract/scenes.h](attract/scenes.h) |
| `0C0E4320` | `update_scene_leaves` |  | scene later particles | [attract/scenes.h](attract/scenes.h) |
| `0C0E49A0` |  |  | attract ready step | [loading/scenes.h](loading/scenes.h) |
| `0C0E4FC0` | `light_scene` |  | scene mode one pair | [attract/scenes.h](attract/scenes.h) |
| `0C0E5440` |  |  | scene record channels | [attract/SHOW.md](attract/SHOW.md) |
| `0C0E54A0` |  |  | scene record setup | [attract/SHOW.md](attract/SHOW.md) |
| `0C0E56A0` |  |  | attract base update | [attract/README.md](attract/README.md) |
| `0C0E5A20` |  |  | attract request selection | [attract/README.md](attract/README.md) |
| `0C0E5A40` |  |  | attract configure | [attract/README.md](attract/README.md) |
| `0C0E5B60` |  |  | attract load step | [loading/README.md](loading/README.md) |
| `0C0E6280` |  |  | attract initialize | [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md) |
| `0C0E6FA0` |  |  | scene collision selector noop | [attract/SHOW.md](attract/SHOW.md) |
| `0C0E6FC0` | `update_film` |  | attract update | [attract/film.h](attract/film.h) |
| `0C0E8040` |  |  | scene mode one member | [attract/scenes.h](attract/scenes.h) |
| `0C0E8900` |  |  | replay scene load | [loading/README.md](loading/README.md) |
| `0C0E8C00` |  | `iReplayScene::Init` | replay scene setup | [attract/SHOW.md](attract/SHOW.md) |
| `0C0E8F60` |  | `iReplayScene::Exec` | replay scene update | [camera/replay.h](camera/replay.h) |
| `0C0EA9C0` |  | `iEndingScene::Init` | ending scene setup | [loading/README.md](loading/README.md) |
| `0C0EB220` |  |  | scene copy selected recording | [attract/SHOW.md](attract/SHOW.md) |
| `0C0EB2C0` |  | `iEndingScene::Exec` | ending scene update | [story/ending.h](story/ending.h) |
| `0C0EBF20` |  |  | scene first index | [attract/SHOW.md](attract/SHOW.md) |
| `0C0EBF40` |  |  | scene second index | [attract/SHOW.md](attract/SHOW.md) |
| `0C0EC0A0` |  |  | scene record pair count | [attract/SHOW.md](attract/SHOW.md) |
| `0C0EC0E0` |  |  | scene record segment count | [attract/SHOW.md](attract/SHOW.md) |
| `0C0EC100` |  |  | scene record payload | [attract/SHOW.md](attract/SHOW.md) |
| `0C0EC120` |  |  | scene record table | [attract/SHOW.md](attract/SHOW.md) |
| `0C0EC1A0` |  |  | result sprite construct | [panels/README.md](panels/README.md) |
| `0C0EC480` | `lay_out_times` |  | result time layout | [panels/results.h](panels/results.h) |
| `0C0ECD20` | `draw_result_times` |  | result draw times | [panels/results.h](panels/results.h) |
| `0C0ECF60` | `lay_out_points` |  | result points layout | [panels/results.h](panels/results.h) |
| `0C0EDFE0` | `draw_result_points` |  | result draw points | [panels/results.h](panels/results.h) |
| `0C0EE600` | `open_race_result` |  | versus display construct | [panels/results.h](panels/results.h) |
| `0C0EEC80` | `draw_race_result` |  | versus result draw | [panels/results.h](panels/results.h) |
| `0C0EEDA0` | `open_time_attack_result` |  | result ta construct | [panels/results.h](panels/results.h) |
| `0C0EEFC0` | `draw_time_attack_result` |  | result ta draw | [panels/results.h](panels/results.h) |
| `0C0EF020` | `open_times_only` |  | result all construct | [panels/results.h](panels/results.h) |
| `0C0EF220` |  |  | result all draw | [panels/results.h](panels/results.h) |
| `0C0EF240` |  |  | visit result construct | [panels/README.md](panels/README.md) |
| `0C0EF620` |  | `iRivalAfter::Init` | visit result setup | [story/screens.cpp](story/screens.cpp) |
| `0C0F0560` |  | `iRivalAfter::Exec` | visit result update input | [leftovers/small_methods.h](leftovers/small_methods.h) |
| `0C0F0600` | `draw_clock` |  | visit result draw countdown | [panels/questions.h](panels/questions.h) |
| `0C0F0760` |  |  | visit result store group | [leftovers/small_methods.h](leftovers/small_methods.h) |
| `0C0F0B40` | `open_lost_screen` | `iRivalWon::Init` | visit win start | [story/screens.h](story/screens.h) |
| `0C0F0C00` | `draw_continue_after_loss` |  | visit win first choices | [panels/questions.h](panels/questions.h) |
| `0C0F0F20` | `draw_who_next` |  | visit win second choices | [panels/questions.h](panels/questions.h) |
| `0C0F12A0` | `update_lost_screen` | `iRivalWon::Exec` | visit win update | [story/screens.h](story/screens.h) |
| `0C0F1900` |  |  | record construct | [devtools/README.md](devtools/README.md) |
| `0C0F1A40` | `open_won_screen` | `iRivalLost::Init` | visit loss start | [story/screens.h](story/screens.h) |
| `0C0F1BC0` | `draw_continue_after_win` |  | visit loss first choices | [panels/questions.h](panels/questions.h) |
| `0C0F1EC0` |  |  | visit loss second choices | [panels/questions.h](panels/questions.h) |
| `0C0F2240` | `update_won_screen` | `iRivalLost::Exec` | visit loss update | [story/screens.h](story/screens.h) |
| `0C0F4400` |  |  | rival name set shadow color | [panels/README.md](panels/README.md) |
| `0C0F4640` | `talk_exists` |  | result panel allows next index | [panels/talk_files.h](panels/talk_files.h) |
| `0C0F4660` |  |  | scene component construct | [panels/talk_files.h](panels/talk_files.h) |
| `0C0F4B40` |  |  | rival list set picture number | [panels/talk.h](panels/talk.h) |
| `0C0F4BC0` |  |  | rival list switch textures | [panels/talk.h](panels/talk.h) |
| `0C0F4D20` | `prepare_picture` |  | rival scene cell construct | [panels/talk.h](panels/talk.h) |
| `0C0F53C0` | `update_movement` |  | rival scene update motion | [panels/talk.h](panels/talk.h) |
| `0C0F5600` |  |  | rival scene prepare textures | [panels/README.md](panels/README.md) |
| `0C0F56E0` |  |  | rival scene finalize resources | [panels/README.md](panels/README.md) |
| `0C0F5F40` |  |  | presentation component construct | [panels/talk_files.h](panels/talk_files.h) |
| `0C0F69E0` | `update_talk` |  | visit presentation update | [panels/talk.h](panels/talk.h) |
| `0C0F6D40` | `run_script` |  | visit decode commands | [story/script.h](story/script.h) |
| `0C0F8160` |  |  | visit presentation find first picture | [panels/talk_files.h](panels/talk_files.h) |
| `0C0F81A0` |  |  | rival presentation clear state | [panels/README.md](panels/README.md) |
| `0C0F8780` | `place_of_talk` |  | result panel initialize | [panels/talk_files.h](panels/talk_files.h) |
| `0C0F88C0` | `place_of_bunta_talk` |  | result panel prepare course scene | [panels/talk_files.h](panels/talk_files.h) |
| `0C0F8940` |  |  | result panel construct scene | [panels/README.md](panels/README.md) |
| `0C0F8B00` | `name_talk_files` | `iRivalScene::Init` | result panel load rival resources | [panels/talk_files.h](panels/talk_files.h) |
| `0C0F9A00` |  |  | result panel load course resources | [panels/talk_files.h](panels/talk_files.h) |
| `0C0FA540` |  |  | result panel seed small effects | [panels/README.md](panels/README.md) |
| `0C0FA5E0` | `exchange_talk` |  | result panel replace scene | [panels/talk_files.h](panels/talk_files.h) |
| `0C0FAA40` |  |  | result panel change scene | [panels/talk_files.h](panels/talk_files.h) |
| `0C0FAA80` |  |  | result panel is state two | [leftovers/small_methods.h](leftovers/small_methods.h) |
| `0C0FAAA0` |  |  | set | [leftovers/small_methods.h](leftovers/small_methods.h) |
| `0C0FAD20` |  |  | result panel refresh state flag | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C0FAD60` | `update_rival_scene` | `iRivalScene::Exec` | result panel update | [panels/talk.h](panels/talk.h) |
| `0C0FB0C0` | `draw_rival_scene` | `iRivalScene::Draw` | result panel draw | [panels/talk.h](panels/talk.h) |
| `0C0FB360` | `scatter_snow` |  | result panel seed large effects | [panels/talk.h](panels/talk.h) |
| `0C0FE660` | `insert_card` | `iSelCardIn::Exec` | card input update | [cards/session.h](cards/session.h) |
| `0C0FEEC0` |  | `iSelCardIn::Draw` | card input draw | [panels/README.md](panels/README.md) |
| `0C100420` | `open_buy_screen` | `iSelCardBuy::Init` | card buy open | [panels/card.h](panels/card.h) |
| `0C102B80` | `update_buy_screen` | `iSelCardBuy::Exec` | card buy update | [cards/counter.h](cards/counter.h) |
| `0C102F40` | `draw_buy_screen` | `iSelCardBuy::Draw` | card buy draw | [panels/card.h](panels/card.h) |
| `0C1030A0` |  | `iSelCardBuy::Exit` | card buy exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1037E0` | `open_renew_screen` | `iSelCardRenew::Init` | card renew open | [panels/card.h](panels/card.h) |
| `0C104E40` | `update_replace_screen` | `iSelCardRenew::Exec` | card renew update | [cards/counter.h](cards/counter.h) |
| `0C105560` | `draw_renew_screen` | `iSelCardRenew::Draw` | card renew draw | [panels/card.h](panels/card.h) |
| `0C1057E0` |  | `iSelCardRenew::Exit` | card renew exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C105F20` | `open_old_card_screen` | `iSelCardSucceed::Init` | card success open | [panels/card.h](panels/card.h) |
| `0C107A60` |  | `iSelCardSucceed::Exec` | card success update | [cards/counter.h](cards/counter.h) |
| `0C108060` | `draw_old_card_screen` | `iSelCardSucceed::Draw` | sel card succeed draw | [panels/card.h](panels/card.h) |
| `0C109240` | `show_higher` |  | sel check draw symbol | [panels/card.cpp](panels/card.cpp) |
| `0C109300` | `draw_name_and_car` |  | sel check draw profile | [panels/card.h](panels/card.h) |
| `0C109520` | `update_check_screen` | `iSelCheck::Exec` | sel check tick | [cards/counter.h](cards/counter.h) |
| `0C109680` | `fade_colour` | `iSelCheck::Draw` | screen draw transition fade | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C109A40` |  | `iSelCardCheck::Init` | sel card check initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C10A580` |  |  | sel card check scan categories | [cards/counter.h](cards/counter.h) |
| `0C10A700` | `light_part` |  | sel card check mark category | [panels/card.h](panels/card.h) |
| `0C10A8E0` |  |  | sel card check initialize records | [panels/README.md](panels/README.md) |
| `0C10B000` | `versus_statistics` |  | sel card check initialize totals | [panels/card.h](panels/card.h) |
| `0C10BC80` |  |  | sel card check initialize codes | [records/password.h](records/password.h) |
| `0C10C6C0` | `update_settings_page` | `iSelCardCheck::Exec` | sel card check tick | [cards/counter.h](cards/counter.h) |
| `0C10CE60` |  | `iSelCardCheck::Draw` | sel card check display | [panels/README.md](panels/README.md) |
| `0C10D080` | `draw_summary_page` |  | sel card check draw summary | [panels/card.h](panels/card.h) |
| `0C10D1E0` | `draw_tuning_page` |  | sel card check draw status | [panels/card.h](panels/card.h) |
| `0C10D620` | `draw_times_page` |  | sel card check draw records | [panels/card.h](panels/card.h) |
| `0C10D900` | `draw_versus_page` |  | sel card check draw statistics | [panels/card.h](panels/card.h) |
| `0C10DA00` | `draw_passwords_page` |  | sel card check draw labels | [panels/card.h](panels/card.h) |
| `0C10DD00` | `draw_settings_page` |  | sel card check draw detail | [panels/card.h](panels/card.h) |
| `0C10E700` |  | `iSelSaveCheck::Init` | sel save check initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C10E800` |  | `iSelSaveCheck::Draw` | sel save check draw | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C10E8C0` |  |  | sel save check draw profile | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C10EBC0` |  | `iSelRenewCardCheck::Init` | sel renew card check initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C10ECC0` | `update_renewed_check` | `iSelRenewCardCheck::Exec` | sel renew card check update | [cards/counter.h](cards/counter.h) |
| `0C10EE60` |  | `iSelRenewCardCheck::Draw` | sel renew card check draw | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C10EF40` |  |  | sel renew card check draw profile | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C10F420` | `turn_shown_car` |  | name model phase advance | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C10F480` |  |  | name model two pass draw | [panels/password.h](panels/password.h) |
| `0C10F840` |  |  | name model position set | [panels3d/README.md](panels3d/README.md) |
| `0C10F8C0` | `draw_shown_car` |  | name model draw | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C10FA00` | `draw_shown_shadow` |  | name model auxiliary draw | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C10FB40` |  |  | name model batch auxiliary draw | [panels/password.h](panels/password.h) |
| `0C110560` |  |  | selection number draw | [panels/README.md](panels/README.md) |
| `0C111000` | `draw_menu_clock` |  | continue countdown display | [panels/menus.h](panels/menus.h) |
| `0C111080` |  |  | selection course face construct | [UNUSED.md](UNUSED.md) |
| `0C111340` |  |  | selection all face construct | [UNUSED.md](UNUSED.md) |
| `0C111DA0` |  |  | selection all face present | [panels/questions.h](panels/questions.h) |
| `0C1121C0` |  |  | selection view draw | [panels3d/README.md](panels3d/README.md) |
| `0C112220` |  |  | selection view load matrix | [panels3d/README.md](panels3d/README.md) |
| `0C112D40` |  |  | screen car parameters publish | [scenery/README.md](scenery/README.md) |
| `0C112E60` |  |  | sprite grid draw update | [attract/station_page.h](attract/station_page.h) |
| `0C1136E0` |  |  | shift lever publish parameters | [scenery/README.md](scenery/README.md) |
| `0C113700` | `lever_angle` |  | sel card check draw shift animation | [panels/card.h](panels/card.h) |
| `0C113EE0` | `draw_credits` |  | continue credit display | [panels/menus.h](panels/menus.h) |
| `0C1141E0` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C114B20` | `open_course_menu` | `iSelCrs::Init` | rival course picker enter | [story/opening.h](story/opening.h) |
| `0C114EE0` | `update_course_menu` | `iSelCrs::Exec` | rival course picker update | [story/selection.h](story/selection.h) |
| `0C115160` |  | `iSelCrs::Draw` | course selection draw | [panels3d/README.md](panels3d/README.md) |
| `0C115500` |  |  | result equipment construct | [story/screens_upgrade.h](story/screens_upgrade.h) |
| `0C115A20` | `open_step_page` |  | parts equipment construct | [story/screens_upgrade.h](story/screens_upgrade.h) |
| `0C115B80` |  |  | parts equipment bind | [panels/README.md](panels/README.md) |
| `0C115F60` | `update_step_page` |  | result parts update | [story/screens_upgrade.h](story/screens_upgrade.h) |
| `0C116360` | `draw_step_page` |  | parts display | [panels/parts.h](panels/parts.h) |
| `0C116A20` |  |  | maintenance construct | [story/screens_upgrade.h](story/screens_upgrade.h) |
| `0C116C60` |  |  | maintenance bind | [panels/README.md](panels/README.md) |
| `0C116EA0` | `update_engine_page` |  | maintenance update | [story/screens_upgrade.h](story/screens_upgrade.h) |
| `0C1170C0` | `draw_engine_page` |  | maintenance display | [panels/parts.h](panels/parts.h) |
| `0C1175A0` | `open_part_counter` |  | wheel equipment construct | [story/screens_result.h](story/screens_result.h) |
| `0C117B60` |  |  | wheel equipment bind label | [panels/README.md](panels/README.md) |
| `0C117C00` |  |  | wheel equipment discard font | [panels/README.md](panels/README.md) |
| `0C117D20` |  |  | wheel equipment terminate bind | [panels/README.md](panels/README.md) |
| `0C117F40` | `update_part_counter` |  | wheel equipment input | [story/screens_result.h](story/screens_result.h) |
| `0C118100` | `draw_shop_page` |  | wheel equipment draw | [panels/parts.h](panels/parts.h) |
| `0C118A60` |  |  | selection main construct | [devtools/README.md](devtools/README.md) |
| `0C118F60` | `run_selection` | `D2S_SelMain00::Exec` | selection main tick | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `0C1192E0` |  | `iSelMain01::Init` | selection main01 start | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `0C11A140` |  | `iSelMain0102::Init` | selection main0102 start | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `0C11A4A0` |  | `iSelMain02::Init` | selection main02 enter | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `0C11A780` |  | `iSelMainAfter::Init` | after menu open | [sequence/README.md](sequence/README.md) |
| `0C11B900` |  | `iSelSub::Exec` | selection sub update | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `0C11BB20` |  |  | selection sub jump check | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `0C11CC00` |  | `iSelSub01::Exit` | sel sub01 exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C11D340` |  | `iSelSub02::Exec` | forward | [hardware/README.md](hardware/README.md) |
| `0C11DDA0` |  | `iSelSub03::Exec` | forward | [hardware/README.md](hardware/README.md) |
| `0C11EEE0` |  | `iSelSub0302::Exec` | forward | [hardware/README.md](hardware/README.md) |
| `0C11FB60` |  | `iSelSub0303::Exec` | forward | [hardware/README.md](hardware/README.md) |
| `0C120080` |  | `iSelSub04::Init` | card save step enter | [versus/link.cpp](versus/link.cpp) |
| `0C120C40` |  | `iSelSub04::Exit` | sel sub04 exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C121520` |  | `iSelSub0402::Exit` | sel sub0402 exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C121F80` |  | `iSelSub05::Exec` | forward | [hardware/README.md](hardware/README.md) |
| `0C123200` | `update_card_box` | `iSelSub10::Exec` | after card step update | [cards/counter.h](cards/counter.h) |
| `0C123400` |  | `iSelSub10::Exit` | after card step exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C124440` | `open_transmission_menu` | `iSelMission::Init` | mission screen enter | [story/opening.h](story/opening.h) |
| `0C1249A0` | `update_transmission_menu` | `iSelMission::Exec` | mission screen update | [story/selection.h](story/selection.h) |
| `0C124C80` |  | `iSelMission::Draw` | mission selection draw | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C1259C0` | `open_mode_menu` | `iSelGameMode::Init` | game mode open | [story/opening.h](story/opening.h) |
| `0C125E20` |  |  | game mode confirm | [story/selection.h](story/selection.h) |
| `0C125F40` | `update_mode_menu` | `iSelGameMode::Exec` | game mode update | [story/selection.h](story/selection.h) |
| `0C1261C0` | `draw_mode_menu` | `iSelGameMode::Draw` | game mode draw | [panels/menus.h](panels/menus.h) |
| `0C126C20` | `open_name_entry` | `iSelName::Init` | name entry initialize | [story/opening.h](story/opening.h) |
| `0C127920` | `type` |  | name entry append | [story/selection_name.cpp](story/selection_name.cpp) |
| `0C1279C0` | `enter_name` |  | name entry update | [cards/name_entry.h](cards/name_entry.h) |
| `0C1281E0` |  | `iSelName::Exec` | name entry lifecycle | [versus/link.cpp](versus/link.cpp) |
| `0C128500` |  | `iSelName::Draw` | name entry draw | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C1287A0` |  |  | name entry car parameters publish | [scenery/README.md](scenery/README.md) |
| `0C128BA0` |  |  | selection resource load | [story/SCREENS.md](story/SCREENS.md) |
| `0C129000` |  |  | collection set item position | [hardware/README.md](hardware/README.md) |
| `0C129CC0` |  | `iSelOptCrs::Init` | course options enter | [story/opening.h](story/opening.h) |
| `0C12AD80` | `update_tuning_course_menu` | `iSelOptCrs::Exec` | course options update | [story/selection.h](story/selection.h) |
| `0C12BA00` | `draw_course_sign` | `iSelOptCrs::Draw` | option course draw | [panels/menus.h](panels/menus.h) |
| `0C12C800` | `open_maker_menu` | `iSelMaker::Init` | maker selection open | [story/opening.h](story/opening.h) |
| `0C12CB80` | `read_code` |  | maker input sequence | [story/selection.h](story/selection.h) |
| `0C12CCC0` | `update_maker_menu` | `iSelMaker::Exec` | maker selection update | [story/selection.h](story/selection.h) |
| `0C12CFA0` | `draw_maker_menu` | `iSelMaker::Draw` | maker selection draw | [panels/menus.h](panels/menus.h) |
| `0C12D100` |  | `iSelMaker::Exit` | maker screen exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C12DC60` | `open_car_menu` | `iSelCar::Init` | player car choice enter | [story/selection.h](story/selection.h) |
| `0C12E520` | `update_car_menu` | `iSelCar::Exec` | retail iselcar update | [story/selection.h](story/selection.h) |
| `0C12EB20` |  | `iSelCar::Draw` | player car choice draw | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C12ED00` |  |  | player car choice view | [panels3d/README.md](panels3d/README.md) |
| `0C12EE00` |  | `iSelCar::Exit` | player car choice close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C12EF60` |  |  | ta password panel construct | [devtools/README.md](devtools/README.md) |
| `0C12F560` |  | `iSelPassword::Init` | ta password panel initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1307E0` |  | `iSelPassword::Exec` | ta password panel update | [time_attack/opening.h](time_attack/opening.h) |
| `0C130980` | `draw_password` | `iSelPassword::Draw` | ta password panel draw | [panels/password.h](panels/password.h) |
| `0C131AE0` | `opponents_on_offer` | `iSelRival::Init` | rival opponent picker enter | [story/selection.h](story/selection.h) |
| `0C1320C0` | `update_opponent_menu` | `iSelRival::Exec` | rival opponent picker update | [story/selection.h](story/selection.h) |
| `0C132380` | `beaten_signs` | `iSelRival::Draw` | rival selection draw | [panels/menus.h](panels/menus.h) |
| `0C132C20` | `open_save_screen` | `iSelSave::Init` | save screen open | [story/opening.h](story/opening.h) |
| `0C132F40` | `update_save_screen` | `iSelSave::Exec` | save screen update | [cards/counter.h](cards/counter.h) |
| `0C133100` |  | `iSelSave::Draw` | save screen draw | [panels3d/README.md](panels3d/README.md) |
| `0C133180` |  | `iSelSave::Exit` | save screen exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C133240` |  |  | object setup settings | [driving/start.h](driving/start.h) |
| `0C133640` |  | `iSelSeq::Init` | selection sequence enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1336C0` |  | `iSelSeq::Exec` | selection sequence tick | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C133720` |  | `iSelSeq::Exit` | selection sequence leave | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C133800` |  |  | selection reset records | [sequence/session.h](sequence/session.h) |
| `0C133840` |  |  | call | [cards/session.h](cards/session.h) |
| `0C133880` |  |  | call | [cards/counter.h](cards/counter.h) |
| `0C1338C0` |  |  | card select manufacturer | [cards/card.h](cards/card.h) |
| `0C1339A0` |  |  | selection maker value | [story/SCREENS.md](story/SCREENS.md) |
| `0C133A60` | `take_car` |  | update | [story/selection.cpp](story/selection.cpp) |
| `0C133AA0` |  |  | get | [cards/counter.h](cards/counter.h) |
| `0C133B00` |  |  | forward | [story/selection_colour.h](story/selection_colour.h) |
| `0C133B40` | `opponent_at` |  | card rival index | [story/selection.h](story/selection.h) |
| `0C133CA0` | `set_up_rival` |  | rival profile publish | [story/rivals.h](story/rivals.h) |
| `0C133DE0` | `choose_maker` |  | card text category | [cards/card.h](cards/card.h) |
| `0C1341A0` | `run_menu_clock` |  | name entry countdown tick | [story/selection.h](story/selection.h) |
| `0C1341C0` | `hurry_clock` |  | continue counter rewind | [story/screens.h](story/screens.h) |
| `0C134200` | `course_cleared` |  | card progress group complete | [rules/finish.h](rules/finish.h) |
| `0C1342C0` | `course_was_cleared_before` |  | visit rival group complete | [story/rivals.h](story/rivals.h) |
| `0C1343A0` | `beat_rival` |  | card increment rival high | [rules/finish.cpp](rules/finish.cpp) |
| `0C134480` | `lose_to_rival` |  | card increment rival low | [rules/finish.cpp](rules/finish.cpp) |
| `0C134520` |  |  | card progress low nibble | [cards/README.md](cards/README.md) |
| `0C1345C0` |  |  | rival result id | [panels/README.md](panels/README.md) |
| `0C134600` | `next_rival` |  | visit loss next rival | [story/rivals.h](story/rivals.h) |
| `0C134680` |  |  | get | [cards/name_entry.h](cards/name_entry.h) |
| `0C1346C0` |  |  | selection snapshot | [sequence/session.h](sequence/session.h) |
| `0C134700` | `restore_choice` |  | selection restore | [sequence/session.h](sequence/session.h) |
| `0C134760` |  |  | constant | [hardware/README.md](hardware/README.md) |
| `0C1347A0` |  |  | constant | [hardware/README.md](hardware/README.md) |
| `0C1347C0` | `bunta_menu_course` |  | bunta course lookup | [story/rivals.h](story/rivals.h) |
| `0C134820` | `variant_of` |  | selection grid index | [cards/player_data.h](cards/player_data.h) |
| `0C1348A0` |  |  | initialize selection profile defaults | [loading/race.cpp](loading/race.cpp) |
| `0C1355C0` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C1355E0` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C135600` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C135620` |  | `iSelTACrs::Exec` | ta course screen update | [panels3d/README.md](panels3d/README.md) |
| `0C1356C0` |  | `iSelTACrs::Draw` | ta course selection draw | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C135880` |  | `iSelTACrs::Exit` | forward | [hardware/README.md](hardware/README.md) |
| `0C135A00` |  |  | selection versus main start | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `0C1375E0` | `open_course_screen` | `iSelVsCrs::Init` | vs course screen initialize | [time_attack/opening.h](time_attack/opening.h) |
| `0C137C40` | `choose_course` |  | vs course confirm course | [time_attack/course_choice.h](time_attack/course_choice.h) |
| `0C137DA0` |  |  | vs course activate selection12 | [hardware/README.md](hardware/README.md) |
| `0C138040` |  |  | vs course activate selection8 | [hardware/README.md](hardware/README.md) |
| `0C1382A0` |  |  | vs course activate selection32 | [hardware/README.md](hardware/README.md) |
| `0C138540` | `next_question` | `iSelVsCrs::Exec` | vs course screen update | [time_attack/course_choice.h](time_attack/course_choice.h) |
| `0C138AE0` | `draw_course_menu` | `iSelVsCrs::Draw` | vs course screen draw | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C138C80` |  | `iSelVsCrs::Exit` | vs course screen release | [hardware/README.md](hardware/README.md) |
| `0C139380` | `update_confirm_page` | `iSelVsConfirm::Exec` | versus confirm panel tick | [versus/opening.h](versus/opening.h) |
| `0C1394A0` | `draw_coming_race` | `iSelVsConfirm::Draw` | versus confirm panel draw | [versus/pages.h](versus/pages.h) |
| `0C139AE0` |  |  | vs wait construct | [devtools/README.md](devtools/README.md) |
| `0C139E40` |  |  | vs wait set panel parameter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C139E80` | `open_waiting_page` | `iSelVsWait::Init` | vs wait initialize | [versus/opening.h](versus/opening.h) |
| `0C13A880` | `slide_words` | `iSelVsWait::Exec` | vs wait update | [versus/pages.h](versus/pages.h) |
| `0C13AAA0` | `move_waiting_car` |  | vs wait view | [versus/pages.h](versus/pages.h) |
| `0C13B180` |  |  | vs wait prepare glyphs | [versus/README.md](versus/README.md) |
| `0C13B6A0` | `card_places` |  | vs wait summary displays | [versus/pages.h](versus/pages.h) |
| `0C13C180` | `card_time_places` |  | vs wait record displays | [versus/pages.h](versus/pages.h) |
| `0C13C700` | `look_at_other_player` |  | vs wait collect opponent | [versus/pages.h](versus/pages.h) |
| `0C13C8E0` |  |  | vs wait draw opponent page | [versus/pages.h](versus/pages.h) |
| `0C13CEE0` |  |  | vs wait information page | [versus/pages.h](versus/pages.h) |
| `0C13D380` |  |  | card record pack bitmap | [cards/printing.h](cards/printing.h) |
| `0C13D800` | `update_puff` |  | effect particle update | [effects/smoke.h](effects/smoke.h) |
| `0C13E160` | `move_smoke_trail` |  | effect position | [effects/smoke.h](effects/smoke.h) |
| `0C13E240` |  |  | scene effect tick | [effects/smoke.h](effects/smoke.h) |
| `0C13E940` |  |  | effect retire | [effects/tyre_effects.h](effects/tyre_effects.h) |
| `0C13E960` |  |  | scene effect owner | [effects/smoke_drawn.h](effects/smoke_drawn.h) |
| `0C13EFC0` |  |  | scene effect list | [display/race_picture.h](display/race_picture.h) |
| `0C13F9E0` |  |  | effect instance attach | [effects/README.md](effects/README.md) |
| `0C13FBE0` |  |  | effect instance scalar | [effects/README.md](effects/README.md) |
| `0C13FC00` |  |  | effect density update | [effects/smoke.h](effects/smoke.h) |
| `0C1401E0` | `hang_sheet` |  | effect masked model draw | [effects/smoke_drawn.h](effects/smoke_drawn.h) |
| `0C140320` |  |  | car effect allocate | [effects/tyre_effects.h](effects/tyre_effects.h) |
| `0C140660` |  |  | effect emit instances | [effects/smoke_drawn.h](effects/smoke_drawn.h) |
| `0C140980` |  |  | effect matrix position | [effects/tyre_effects.h](effects/tyre_effects.h) |
| `0C140B80` |  |  | effect instance configure | [effects/README.md](effects/README.md) |
| `0C140BC0` |  |  | effect bounds select | [effects/smoke_drawn.h](effects/smoke_drawn.h) |
| `0C1416A0` | `change_sounds` | `iSndMgr::ChangeSndSeq` | sound change sequence | [hardware/sound.h](hardware/sound.h) |
| `0C141CC0` |  |  | sound replace current channel | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C141D40` |  |  | call if global | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C141D80` |  |  | call if global | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C141E40` |  |  | sound current channel parameter | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C141EC0` |  |  | sound load current stream | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C141F00` |  |  | sound reload default bank | [hardware/README.md](hardware/README.md) |
| `0C141F40` |  |  | call | [cards/session.h](cards/session.h) |
| `0C141F80` |  |  | optional ui sound | [cards/counter.h](cards/counter.h) |
| `0C141FC0` |  |  | singleton sound command | [effects/backfire.cpp](effects/backfire.cpp) |
| `0C142000` |  |  | secondary sound command | [hardware/README.md](hardware/README.md) |
| `0C142040` |  |  | sound event command | [sound/tyre_sound.h](sound/tyre_sound.h) |
| `0C1420C0` |  |  | optional timer sound | [loading/race.h](loading/race.h) |
| `0C142100` |  |  | call | [loading/race.h](loading/race.h) |
| `0C142120` | `update_tyre_sound` |  | sound update event level | [sound/tyre_sound.h](sound/tyre_sound.h) |
| `0C142400` |  |  | race write event | [driving/driving.cpp](driving/driving.cpp) |
| `0C142460` |  |  | gated sound command | [contact/contact.h](contact/contact.h) |
| `0C1424E0` |  |  | gate race audio secondary event | [hardware/README.md](hardware/README.md) |
| `0C142520` |  |  | race gate motion event | [driving/driving.cpp](driving/driving.cpp) |
| `0C142580` |  |  | sound prepare shared race audio | [loading/race.h](loading/race.h) |
| `0C142680` |  |  | sound release shared banks | [hardware/sound.h](hardware/sound.h) |
| `0C1427E0` |  |  | call | [sound/README.md](sound/README.md) |
| `0C142860` |  |  | forward | [contact/contact.h](contact/contact.h) |
| `0C142940` |  |  | sound object construct | [hardware/sound.h](hardware/sound.h) |
| `0C1429E0` |  |  | sound object report | [hardware/README.md](hardware/README.md) |
| `0C142A60` | `choose_tune` |  | sound select stream | [hardware/sound.h](hardware/sound.h) |
| `0C142B00` | `load_tune` |  | sound load stream file | [hardware/sound.h](hardware/sound.h) |
| `0C142D60` |  |  | sound load stream data | [hardware/README.md](hardware/README.md) |
| `0C142EA0` |  |  | sound object destroy | [hardware/sound.h](hardware/sound.h) |
| `0C142F00` | `unload_tune` |  | sound object unload | [hardware/sound.h](hardware/sound.h) |
| `0C143240` |  |  | sound command construct | [hardware/sound.h](hardware/sound.h) |
| `0C143280` |  |  | sound command destroy | [hardware/sound.h](hardware/sound.h) |
| `0C1432E0` |  |  | sound command report | [hardware/README.md](hardware/README.md) |
| `0C143340` | `unload_effects` |  | sound unload command | [hardware/sound.h](hardware/sound.h) |
| `0C1433C0` | `stop_effects` |  | sound stop command | [hardware/sound.h](hardware/sound.h) |
| `0C143400` | `set_effect_volume` |  | sound command parameter | [hardware/sound.h](hardware/sound.h) |
| `0C143F40` |  |  | indicator load assets | [panels/sprites.h](panels/sprites.h) |
| `0C1444A0` | `with_texture_of` |  | indicator draw retextured | [panels/sprites.h](panels/sprites.h) |
| `0C144600` | `put_sprite` |  | indicator record position | [panels/sprites.h](panels/sprites.h) |
| `0C145220` |  | `iSprPol::init` | sprite polygon initialize | [panels/sprites.h](panels/sprites.h) |
| `0C1458C0` |  |  | sprite polygon parameter | [loading/scenes.h](loading/scenes.h) |
| `0C145900` |  |  | sprite polygon set scale xy | [panels/sprites.h](panels/sprites.h) |
| `0C145920` | `show_picture` |  | sprite polygon draw index | [panels/sprites.h](panels/sprites.h) |
| `0C145A00` | `stand_at` |  | sprite polygon transform | [panels/sprites.h](panels/sprites.h) |
| `0C145AE0` |  |  | sprite indexed model submit | [panels/title.h](panels/title.h) |
| `0C145B00` | `show_model_in_place_of` |  | sprite polygon draw model | [panels/sprites.h](panels/sprites.h) |
| `0C145DC0` | `show_whole_sheet` |  | sprite polygon draw all | [panels/sprites.h](panels/sprites.h) |
| `0C145EC0` | `show_picture_moved` |  | sprite polygon draw offset | [panels/sprites.h](panels/sprites.h) |
| `0C1461E0` |  |  | sprite polygon delayed prepare | [panels/README.md](panels/README.md) |
| `0C146540` |  |  | sprite position from stack | [panels/README.md](panels/README.md) |
| `0C146580` |  |  | sprite record position copy | [panels/README.md](panels/README.md) |
| `0C1466E0` |  |  | sprite polygon position | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C146720` |  |  | sprite polygon set position | [panels/pictures.h](panels/pictures.h) |
| `0C1467C0` |  |  | sprite viewer construct | [devtools/README.md](devtools/README.md) |
| `0C146A40` |  | `CSpriteViewer::~CSpriteViewer` | sprite viewer destroy | [devtools/README.md](devtools/README.md) |
| `0C146AA0` |  |  | sprite browser scan folder | [devtools/README.md](devtools/README.md) |
| `0C146E20` |  | `CSpriteViewer::Init` | sprite model browser initialize | [devtools/README.md](devtools/README.md) |
| `0C1473C0` | `browse_pictures` | `CSpriteViewer::Exec` | sprite model preview | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C147BE0` |  | `CSpriteViewer::Exit` | sprite model view release | [devtools/README.md](devtools/README.md) |
| `0C147CC0` |  |  | sprite model view event | [devtools/README.md](devtools/README.md) |
| `0C147F00` |  |  | card reader disable configured | [hardware/README.md](hardware/README.md) |
| `0C147F40` | `start_unit` |  | card reader reset session | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C147FC0` |  |  | card reader start session | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C1480A0` | `throw_away_input` |  | card reader drain | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C1480E0` |  |  | card reader fail | [hardware/card_reader.cpp](hardware/card_reader.cpp) |
| `0C148120` | `job_failed` |  | card reader command failure | [hardware/card_reader.cpp](hardware/card_reader.cpp) |
| `0C148160` | `forget_fault` |  | call | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C1481A0` | `believe_shutter` |  | card reader reset handshake | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C1481E0` | `packet_check` |  | card reader checksum | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C148220` | `take_status` |  | card reader decode status | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C1482A0` |  |  | card reader lookup12 | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C1482E0` |  |  | card reader lookup5 | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C148340` | `update_exchange` |  | card reader receive | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C148820` | `request` |  | card reader request | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C148860` | `update_reader` |  | card reader dispatch | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C148AE0` |  |  | card reader resend | [hardware/card_reader.cpp](hardware/card_reader.cpp) |
| `0C148B40` | `send_packet` |  | card reader prepare packet | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C148C60` |  |  | card reader display diagnostics | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C1492E0` |  |  | call | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149480` |  |  | card command5 | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149600` | `read_stripe` |  | card read destination | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149740` | `write_stripe` |  | card write payload | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149860` | `cancel` |  | call | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149940` |  |  | card command7 | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149A00` |  |  | card command8 | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149AC0` | `print_text` |  | card output request | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149BC0` | `load_letter` |  | card reader request record | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149CE0` | `move_shutter` |  | card reader request11 | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149D20` |  |  | call | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149E20` |  |  | call | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149F00` |  |  | card reader periodic | [hardware/README.md](hardware/README.md) |
| `0C149F40` |  |  | card reader service | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C149F80` |  |  | card reader settle wait | [hardware/README.md](hardware/README.md) |
| `0C149FC0` |  |  | card reader baud divisor | [hardware/README.md](hardware/README.md) |
| `0C14A000` |  |  | card reader initialize | [hardware/README.md](hardware/README.md) |
| `0C14A200` |  |  | card reader reinitialize | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C14A240` |  |  | card reader clear port error | [hardware/README.md](hardware/README.md) |
| `0C14A2A0` |  |  | card reader receive port | [hardware/README.md](hardware/README.md) |
| `0C14A3C0` |  |  | card reader transmit port | [hardware/README.md](hardware/README.md) |
| `0C14A480` |  |  | card reader disable | [hardware/README.md](hardware/README.md) |
| `0C14A4C0` | `send` |  | card reader queue byte | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C14A520` | `send` |  | card reader queue block | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C14A660` | `next_byte` |  | card reader pop | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C14A6C0` |  |  | card reader port ready | [hardware/card_reader.h](hardware/card_reader.h) |
| `0C14A6E0` |  |  | card reader dump transport | [hardware/README.md](hardware/README.md) |
| `0C14A8A0` | `timer_round` |  | periodic callback tick | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C14A9C0` | `add_routine` |  | periodic callback register | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C14AA40` | `remove_routine` |  | periodic callback remove | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C14AAA0` |  |  | periodic callback set interval | [hardware/README.md](hardware/README.md) |
| `0C14B700` | `move_title` |  | start2d advance animation | [panels/title.h](panels/title.h) |
| `0C14B860` |  |  | start2d dispatch background | [panels/README.md](panels/README.md) |
| `0C14B880` |  |  | start2d 1p construct | [loading/race.h](loading/race.h) |
| `0C14C1E0` | `update_title` |  | start2d 1p update names | [panels/title.h](panels/title.h) |
| `0C14C380` | `draw_rival_title` |  | start2d 1p draw | [panels/title.h](panels/title.h) |
| `0C14C4C0` | `start_versus_numbers` |  | start2d vs construct | [panels/title.h](panels/title.h) |
| `0C14D4C0` | `update_versus_title` |  | start2d vs update number opacity | [panels/title.h](panels/title.h) |
| `0C14D560` |  |  | start2d vs draw | [panels/title.h](panels/title.h) |
| `0C14D760` |  |  | record construct | [loading/race.h](loading/race.h) |
| `0C14D8E0` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C14D900` | `draw_time_attack_title` |  | start hud ta draw | [panels/title.h](panels/title.h) |
| `0C14D9A0` |  |  | sound channel construct | [hardware/sound.h](hardware/sound.h) |
| `0C14D9E0` | `replace_stream` |  | sound channel replace | [hardware/sound.h](hardware/sound.h) |
| `0C14DA20` | `choose_stream` |  | sound stream select | [hardware/sound.h](hardware/sound.h) |
| `0C14DC40` | `release_stream` |  | sound channel release | [hardware/sound.h](hardware/sound.h) |
| `0C14DCA0` |  |  | sound channel destroy | [hardware/sound.h](hardware/sound.h) |
| `0C14DCE0` | `begin_stream` |  | sound channel start | [hardware/sound.h](hardware/sound.h) |
| `0C14DD40` | `stop_stream` |  | sound stop channel object | [hardware/sound.h](hardware/sound.h) |
| `0C14DD80` | `set_stream_volume` |  | sound channel set volume | [hardware/sound.h](hardware/sound.h) |
| `0C14DDA0` | `fade_stream_back` |  | sound channel fade to requested volume | [hardware/sound.h](hardware/sound.h) |
| `0C14DDE0` |  |  | sound channel report | [hardware/README.md](hardware/README.md) |
| `0C14DE40` | `fade_stream_out` |  | sound channel fade to zero | [hardware/sound.h](hardware/sound.h) |
| `0C14E0A0` |  |  | menu component previous | [leftovers/README.md](leftovers/README.md) |
| `0C14E0C0` |  |  | menu print label | [leftovers/README.md](leftovers/README.md) |
| `0C14E0E0` |  |  | menu print components | [devtools/value_page.h](devtools/value_page.h) |
| `0C14E1A0` |  |  | menu value increment | [devtools/value_page.h](devtools/value_page.h) |
| `0C14E1E0` |  |  | menu value decrement | [devtools/value_page.h](devtools/value_page.h) |
| `0C14E4E0` |  |  | menu print choice | [leftovers/README.md](leftovers/README.md) |
| `0C14E860` |  |  | menu selected item | [leftovers/README.md](leftovers/README.md) |
| `0C14E880` |  |  | menu find index | [leftovers/README.md](leftovers/README.md) |
| `0C14E8A0` |  |  | menu row next | [leftovers/README.md](leftovers/README.md) |
| `0C14E8C0` |  |  | menu row previous | [leftovers/README.md](leftovers/README.md) |
| `0C14E8E0` |  |  | menu selected value increment | [leftovers/README.md](leftovers/README.md) |
| `0C14E900` |  |  | menu selected value decrement | [leftovers/README.md](leftovers/README.md) |
| `0C14E920` | `update_value_page` |  | menu poll input | [devtools/value_page.h](devtools/value_page.h) |
| `0C14EC80` |  |  | menu present | [devtools/value_page.h](devtools/value_page.h) |
| `0C14EEC0` |  |  | test run construct | [devtools/README.md](devtools/README.md) |
| `0C14F1A0` |  | `iTestRun::~iTestRun` | test run destroy | [devtools/README.md](devtools/README.md) |
| `0C14F220` |  | `iTestRun::Init` | test run initialize | [devtools/manga.h](devtools/manga.h) |
| `0C14F9C0` | `update_test_run` | `iTestRun::Exec` | test run update | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C14FBC0` |  | `iTestRun::Exit` | test run shutdown | [devtools/README.md](devtools/README.md) |
| `0C150B80` | `extend_skid_mark` |  | trail update | [effects/skid_marks.h](effects/skid_marks.h) |
| `0C151120` |  |  | trail draw visible | [effects/skid_marks.h](effects/skid_marks.h) |
| `0C1514E0` |  |  | trail acquire | [effects/tyre_effects.h](effects/tyre_effects.h) |
| `0C151700` |  |  | scene matrix effect list | [display/race_picture.h](display/race_picture.h) |
| `0C1517C0` |  |  | test3 setup indicator | [devtools/README.md](devtools/README.md) |
| `0C151960` |  |  | test3 apply view | [devtools/README.md](devtools/README.md) |
| `0C151BC0` |  |  | card test enter | [devtools/README.md](devtools/README.md) |
| `0C151D60` | `update_card_test` |  | card test update | [hardware/card_tests.h](hardware/card_tests.h) |
| `0C152020` |  |  | generate test card record | [devtools/README.md](devtools/README.md) |
| `0C152220` |  |  | sound test player enter | [devtools/README.md](devtools/README.md) |
| `0C1522A0` | `update_sound_test` |  | sound test player update | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C152600` |  |  | sound test player exit | [devtools/README.md](devtools/README.md) |
| `0C1527C0` |  | `iUserTestA::Init` | garage fade test enter | [devtools/README.md](devtools/README.md) |
| `0C152BC0` |  | `iUserTestA::Exec` | garage fade test update | [devtools/README.md](devtools/README.md) |
| `0C152BE0` |  | `iUserTestA::Draw` | garage fade test draw | [devtools/README.md](devtools/README.md) |
| `0C152E60` |  |  | conquer test enter | [devtools/README.md](devtools/README.md) |
| `0C152FE0` |  |  | conquer test present | [devtools/README.md](devtools/README.md) |
| `0C153040` |  |  | conquer test exit | [devtools/README.md](devtools/README.md) |
| `0C153180` |  |  | car rpm sound test enter | [devtools/README.md](devtools/README.md) |
| `0C1531E0` | `update_engine_sound_test` |  | car rpm sound test update | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C153580` |  |  | ending test construct | [devtools/README.md](devtools/README.md) |
| `0C1536C0` |  |  | ending load files | [devtools/README.md](devtools/README.md) |
| `0C1539C0` |  |  | ending test update | [devtools/README.md](devtools/README.md) |
| `0C153A40` |  |  | ending test exit | [devtools/README.md](devtools/README.md) |
| `0C153C40` |  | `iUserTestF::Init` | rival scene enter | [devtools/README.md](devtools/README.md) |
| `0C154CA0` |  | `iUserTestF::Exec` | rival scene sequence update | [devtools/conditions.h](devtools/conditions.h) |
| `0C154F80` | `open_rival_conditions` | `SelectCondition::Init` | select condition enter | [devtools/conditions.h](devtools/conditions.h) |
| `0C154FC0` | `update_rival_conditions` | `SelectCondition::Exec` | select condition update | [devtools/conditions.h](devtools/conditions.h) |
| `0C156260` |  |  | camera print vector | [camera/README.md](camera/README.md) |
| `0C1565A0` | `looking_at` |  | motion look at | [camera/camera.cpp](camera/camera.cpp) |
| `0C156660` |  |  | empty function | [devtools/camera_tool.cpp](devtools/camera_tool.cpp) |
| `0C1566C0` |  |  | indicator round coordinate | [panels/sprites.h](panels/sprites.h) |
| `0C156720` | `packed_decimal` |  | pack display decimal | [panels/numbers.h](panels/numbers.h) |
| `0C156800` |  |  | packed clock to ticks | [cards/time_digits.h](cards/time_digits.h) |
| `0C1568A0` | `clock_digits` |  | ranking time pack | [display/race_display.h](display/race_display.h) |
| `0C1569A0` | `packed_seconds` |  | time three digit pack | [panels/numbers.h](panels/numbers.h) |
| `0C156A40` | `time_text` |  | ranking time text | [panels/numbers.h](panels/numbers.h) |
| `0C156B00` |  |  | continue mode one | [cards/counter.h](cards/counter.h) |
| `0C156B40` |  |  | course option space row | [panels/README.md](panels/README.md) |
| `0C156BA0` |  |  | transformed plane depth | [effects/glare.h](effects/glare.h) |
| `0C156C40` | `coins_missing` |  | continue remaining units | [credits/credits.h](credits/credits.h) |
| `0C1572C0` | `scramble` |  | card encode setup | [cards/tracks.h](cards/tracks.h) |
| `0C157520` | `load` |  | record player configure | [camera/replay.h](camera/replay.h) |
| `0C157560` |  |  | set | [attract/film.h](attract/film.h) |
| `0C157580` |  |  | record player copy channel | [devtools/camera_tool.h](devtools/camera_tool.h) |
| `0C157640` | `next_frame` |  | record player advance | [camera/replay.h](camera/replay.h) |
| `0C1576A0` | `frames_left` |  | record player advance remaining | [camera/replay.h](camera/replay.h) |
| `0C157880` |  |  | race response | [race/race.cpp](race/race.cpp) |
| `0C157A80` |  |  | object templates | [driving/start.h](driving/start.h) |
| `0C157AE0` | `update_player` |  | race state publish | [race/race.h](race/race.h) |
| `0C157EE0` |  |  | indexed contact query | [contact/contact.cpp](contact/contact.cpp) |
| `0C158000` |  |  | movement impact update | [contact/contact.cpp](contact/contact.cpp) |
| `0C158200` |  |  | race contact update | [contact/contact.h](contact/contact.h) |
| `0C1594A0` |  |  | contact weighted response | [contact/contact.cpp](contact/contact.cpp) |
| `0C1595C0` |  |  | primary object setup | [driving/start.h](driving/start.h) |
| `0C159720` | `start_driving` |  | object setup | [driving/start.h](driving/start.h) |
| `0C159920` |  |  | race shared state | [race/race.h](race/race.h) |
| `0C159C00` |  |  | peripheral query | [controls/endurance.h](controls/endurance.h) |
| `0C159C40` |  |  | peripheral switches | [hardware/README.md](hardware/README.md) |
| `0C159D40` |  |  | kickback steering command | [controls/force_feedback.h](controls/force_feedback.h) |
| `0C159D80` |  |  | peripheral command5 | [controls/force_feedback.h](controls/force_feedback.h) |
| `0C159DC0` |  |  | peripheral command6 | [controls/endurance.h](controls/endurance.h) |
| `0C159F40` |  |  | peripheral reset state | [loading/race.h](loading/race.h) |
| `0C159FA0` |  |  | kickback startup step | [startup/main_loop.h](startup/main_loop.h) |
| `0C15A1A0` |  |  | mechanical sequence reset | [controls/endurance.h](controls/endurance.h) |
| `0C15A1C0` |  |  | kickback repeat step | [controls/endurance.h](controls/endurance.h) |
| `0C15A440` |  |  | kickback centering | [controls/force_feedback.h](controls/force_feedback.h) |
| `0C15A520` | `steer_target` |  | cabinet update clamped steering | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C15A5E0` |  |  | kickback dynamic | [controls/force_feedback.h](controls/force_feedback.h) |
| `0C15AB40` | `wheel_position` |  | peripheral pump | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C15AC80` | `send_to_motor` |  | peripheral enqueue | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C15AD00` |  |  | peripheral tick | [hardware/README.md](hardware/README.md) |
| `0C15AD60` |  |  | peripheral register | [hardware/README.md](hardware/README.md) |
| `0C15ADC0` |  |  | secondary objects reset | [driving/start.h](driving/start.h) |
| `0C15AE00` |  |  | secondary object setup | [driving/start.h](driving/start.h) |
| `0C15B0A0` |  |  | race route update | [rival/rival.h](rival/rival.h) |
| `0C15CEC0` |  |  | race dynamics update | [driving/driving.h](driving/driving.h) |
| `0C15ECE0` |  |  | race publish statistics | [driving/driving.cpp](driving/driving.cpp) |
| `0C15EE00` |  |  | primary object state | [driving/start.h](driving/start.h) |
| `0C15F280` |  |  | network active | [hardware/README.md](hardware/README.md) |
| `0C15F340` |  |  | network mode three | [hardware/README.md](hardware/README.md) |
| `0C15F5C0` | `step` |  | network complete | [versus/cable.h](versus/cable.h) |
| `0C15F760` | `link_accepted` |  | network start | [hardware/network.h](hardware/network.h) |
| `0C15F900` |  |  | local packet | [hardware/README.md](hardware/README.md) |
| `0C15F920` |  |  | receive packet | [hardware/README.md](hardware/README.md) |
| `0C15F980` |  |  | network clear local | [hardware/README.md](hardware/README.md) |
| `0C15F9C0` |  |  | network reset | [hardware/README.md](hardware/README.md) |
| `0C15FB20` |  |  | network packet size | [hardware/README.md](hardware/README.md) |
| `0C15FBA0` | `checksum_of` |  | network checksum | [versus/cable.h](versus/cable.h) |
| `0C15FBE0` | `seal` |  | network seal outgoing | [versus/cable.h](versus/cable.h) |
| `0C15FC40` |  |  | network clear outgoing size | [hardware/network.h](hardware/network.h) |
| `0C15FCC0` |  |  | network accept packets | [versus/cable.h](versus/cable.h) |
| `0C15FDC0` | `poll_link` |  | network poll | [hardware/network.h](hardware/network.h) |
| `0C15FE80` |  |  | network callback set | [hardware/README.md](hardware/README.md) |
| `0C15FEC0` |  |  | network empty setup | [hardware/README.md](hardware/README.md) |
| `0C160020` |  |  | challenge print status text | [leftovers/README.md](leftovers/README.md) |
| `0C1600C0` |  |  | silent fatal | [hardware/README.md](hardware/README.md) |
| `0C160160` |  |  | network mode | [sequence/session.h](sequence/session.h) |
| `0C160180` |  |  | network capture platform | [hardware/README.md](hardware/README.md) |
| `0C1601A0` |  |  | challenge network construct manager | [UNUSED.md](UNUSED.md) |
| `0C1601E0` |  | `ChaApp::Initialize` | challenge network initialize manager | [UNUSED.md](UNUSED.md) |
| `0C161860` |  |  | challenge discard signal | [UNUSED.md](UNUSED.md) |
| `0C1618C0` |  | `ChaGameState::FinishSession` | fixed first | [UNUSED.md](UNUSED.md) |
| `0C1618E0` |  |  | network construct | [hardware/README.md](hardware/README.md) |
| `0C161920` |  |  | network manager | [hardware/README.md](hardware/README.md) |
| `0C161960` |  |  | network configure | [hardware/README.md](hardware/README.md) |
| `0C1619E0` |  |  | network restart | [hardware/README.md](hardware/README.md) |
| `0C161A60` |  |  | network update | [hardware/README.md](hardware/README.md) |
| `0C161C20` |  |  | sessions configure | [hardware/README.md](hardware/README.md) |
| `0C161D00` |  |  | challenge disable network | [hardware/README.md](hardware/README.md) |
| `0C161D60` |  |  | challenge change interface | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C161D80` |  |  | network initial interface | [hardware/README.md](hardware/README.md) |
| `0C161DC0` |  |  | challenge show network disabled | [hardware/README.md](hardware/README.md) |
| `0C161E20` |  |  | network active interface | [hardware/README.md](hardware/README.md) |
| `0C161E60` |  |  | challenge show network enabled | [hardware/README.md](hardware/README.md) |
| `0C161EC0` |  |  | network updates | [hardware/README.md](hardware/README.md) |
| `0C161F20` |  |  | updates reset | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C161FC0` | `take_commands` |  | sessions update | [versus/cable.h](versus/cable.h) |
| `0C162380` | `close` |  | host close | [versus/session.h](versus/session.h) |
| `0C1624E0` |  |  | host set second countdown | [hardware/README.md](hardware/README.md) |
| `0C162620` |  | `ambssHostNull::OpenSession` | host open | [versus/session.h](versus/session.h) |
| `0C1629E0` | `unanswered` |  | host pending count | [versus/session.h](versus/session.h) |
| `0C162B80` | `stop_inviting` |  | host finish invitation | [versus/session.h](versus/session.h) |
| `0C162EE0` |  | `ambGuestState::Update` | guest common update | [hardware/README.md](hardware/README.md) |
| `0C163060` |  |  | guest notify closed | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C163400` | `answer` |  | guest wait setting | [versus/session.h](versus/session.h) |
| `0C1638A0` | `update` |  | coordinator update | [versus/session.h](versus/session.h) |
| `0C163A00` | `open` |  | coordinator open transport | [versus/session.h](versus/session.h) |
| `0C163AC0` |  |  | coordinator finish request | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C163B40` | `start_timer_left` |  | coordinator user timer | [versus/session.h](versus/session.h) |
| `0C163B80` |  |  | coordinator guest setting | [hardware/README.md](hardware/README.md) |
| `0C163E00` | `is_member` |  | coordinator has member | [versus/session.h](versus/session.h) |
| `0C164040` |  |  | session open transport two | [credits/credits.h](credits/credits.h) |
| `0C1640A0` |  |  | open single game session | [sequence/README.md](sequence/README.md) |
| `0C1642C0` |  |  | session set user timer | [sequence/session.h](sequence/session.h) |
| `0C1642E0` |  |  | session user timer | [versus/opening.h](versus/opening.h) |
| `0C164300` |  |  | session finish request | [sequence/session.h](sequence/session.h) |
| `0C164320` |  |  | session guest setting | [credits/credits.h](credits/credits.h) |
| `0C164B80` |  |  | card write bff record | [cards/old_formats.h](cards/old_formats.h) |
| `0C165120` | `take_over` |  | card apply bff record | [cards/old_cards.h](cards/old_cards.h) |
| `0C1658A0` |  |  | card pack name base78 | [cards/old_formats.h](cards/old_formats.h) |
| `0C165940` |  |  | card unpack bff name | [cards/README.md](cards/README.md) |
| `0C1659E0` |  |  | card reset bff parts | [cards/README.md](cards/README.md) |
| `0C165A80` |  |  | card pack bff parts | [cards/old_formats.h](cards/old_formats.h) |
| `0C165C20` |  |  | card convert bff name code | [cards/README.md](cards/README.md) |
| `0C165C60` |  |  | card convert bff model | [cards/README.md](cards/README.md) |
| `0C165CE0` |  | `D2S_CardVer2::initRatioTable` | card init legacy ratio table | [cards/old_formats.h](cards/old_formats.h) |
| `0C165E20` |  |  | card pack legacy snapshot | [cards/old_formats.h](cards/old_formats.h) |
| `0C166460` | `take_over` |  | card apply bfs0 record | [cards/old_cards.h](cards/old_cards.h) |
| `0C1666A0` |  |  | card encode legacy courses | [cards/old_formats.h](cards/old_formats.h) |
| `0C1669E0` | `pack_section` |  | card quantize | [cards/card.h](cards/card.h) |
| `0C166B20` | `old_code` |  | card encode legacy total | [cards/old_formats.h](cards/old_formats.h) |
| `0C166B60` |  |  | card encode legacy special total | [cards/old_formats.h](cards/old_formats.h) |
| `0C166BA0` |  |  | card decode legacy courses | [cards/old_formats.h](cards/old_formats.h) |
| `0C1670E0` | `unpack_section` |  | card decode section code | [cards/card.h](cards/card.h) |
| `0C1671E0` | `old_time` |  | card expand legacy total | [cards/old_formats.h](cards/old_formats.h) |
| `0C167200` |  |  | card expand legacy special total | [cards/old_formats.h](cards/old_formats.h) |
| `0C167220` | `restore_section_times` |  | card resume section times | [cards/card.h](cards/card.h) |
| `0C167A80` |  |  | card make sample course times | [cards/time_digits.h](cards/time_digits.h) |
| `0C168280` |  |  | initialize legacy card time limits | [cards/old_formats.h](cards/old_formats.h) |
| `0C1685A0` |  | `D2S_EnemyInfo::Init` | challenge base initialize | [versus/pages.h](versus/pages.h) |
| `0C168600` |  |  | challenge build number displays | [versus/pages.h](versus/pages.h) |
| `0C1690A0` |  |  | challenge build timer grid | [versus/pages.h](versus/pages.h) |
| `0C169620` |  | `D2S_EnemyInfo::Exec` | challenge base update | [versus/pages.h](versus/pages.h) |
| `0C169B00` | `draw_other_player` |  | challenge draw summary | [versus/pages.h](versus/pages.h) |
| `0C16A100` | `draw_other_times` |  | challenge draw record grid | [versus/pages.h](versus/pages.h) |
| `0C16A5A0` |  |  | equip car construct | [devtools/README.md](devtools/README.md) |
| `0C16A740` |  | `D2S_EquipCar::Init` | equip car enter | [devtools/README.md](devtools/README.md) |
| `0C16ABE0` |  | `D2S_EquipCar::Exec` | equip car update | [devtools/conditions.h](devtools/conditions.h) |
| `0C16AF60` | `open_upgrade_conditions` | `AContinueEC::Init` | continue ec enter | [devtools/conditions.h](devtools/conditions.h) |
| `0C16AFA0` | `update_upgrade_conditions` | `AContinueEC::Exec` | continue ec update | [devtools/conditions.h](devtools/conditions.h) |
| `0C16B640` |  |  | game2d auxiliary construct | [display/race_display.h](display/race_display.h) |
| `0C16BF00` |  |  | game2d auxiliary parameter | [display/README.md](display/README.md) |
| `0C16BF40` | `draw_invitation` |  | game2d auxiliary dispatch | [display/race_display.h](display/race_display.h) |
| `0C16BFA0` |  |  | game2d auxiliary position | [display/race_display.h](display/race_display.h) |
| `0C16C080` | `draw_events` |  | game2d auxiliary notice update | [display/race_display.h](display/race_display.h) |
| `0C16C460` |  | `D2S_Interrupt::~D2S_Interrupt` | vtable destroy | [hardware/README.md](hardware/README.md) |
| `0C16C4A0` |  | `D2S_Interrupt::Init` | interrupt open | [hardware/README.md](hardware/README.md) |
| `0C16C720` |  |  | interrupt capture texture | [versus/break_in.h](versus/break_in.h) |
| `0C16C860` | `update_break_in` | `D2S_Interrupt::Exec` | interrupt tick | [versus/break_in.h](versus/break_in.h) |
| `0C16C8C0` |  | `D2S_Interrupt::Exit` | interrupt close | [hardware/README.md](hardware/README.md) |
| `0C16C940` |  |  | interrupt draw | [versus/break_in.h](versus/break_in.h) |
| `0C16C980` | `draw_frozen_picture` |  | interrupt draw strip | [versus/break_in.h](versus/break_in.h) |
| `0C16CBA0` | `draw_challenger_sign` |  | interrupt draw model | [versus/break_in.h](versus/break_in.h) |
| `0C16CD20` | `random_loading_picture` |  | time attack loading background | [loading/scenes.h](loading/scenes.h) |
| `0C16CD80` | `loading_picture` |  | loading background sprite | [loading/scenes.h](loading/scenes.h) |
| `0C16D020` |  |  | loading common sprite | [loading/README.md](loading/README.md) |
| `0C16D1E0` | `on` |  | mode flag | [versus/versus.h](versus/versus.h) |
| `0C16D400` |  |  | session flag assign | [hardware/README.md](hardware/README.md) |
| `0C16D440` | `set` |  | mode flag enable | [versus/versus.h](versus/versus.h) |
| `0C16D500` | `clear` |  | selection flag disable | [versus/versus.h](versus/versus.h) |
| `0C16D5C0` |  |  | session flag toggle | [hardware/README.md](hardware/README.md) |
| `0C16D600` |  |  | selection flags reset | [sequence/session.h](sequence/session.h) |
| `0C16D740` | `share_standing` |  | selection packet parameters | [versus/link.h](versus/link.h) |
| `0C16D940` |  |  | other effect value | [attract/SHOW.md](attract/SHOW.md) |
| `0C16DB80` | `share_player` |  | selection mode | [versus/link.h](versus/link.h) |
| `0C16DCA0` | `count_frame` |  | update peer frame difference | [versus/link.h](versus/link.h) |
| `0C16DD40` | `count_boost_votes` |  | check peer boost | [versus/link.h](versus/link.h) |
| `0C16DE40` |  |  | call | [cards/cabinet.h](cards/cabinet.h) |
| `0C16DE80` | `challenge_accepted` |  | mode finish requested | [versus/versus.h](versus/versus.h) |
| `0C16E020` | `count_levels` |  | race finish update progression | [rules/finish.cpp](rules/finish.cpp) |
| `0C16E820` | `set_opacity` |  | model set alpha ratio | [models/model_file.h](models/model_file.h) |
| `0C16E860` | `set_opacity` |  | model set material alpha | [models/model_file.h](models/model_file.h) |
| `0C16E980` | `set_edge_mode` |  | model set polygon mode | [models/model_file.h](models/model_file.h) |
| `0C16EA20` |  |  | model offset vertex scalar | [models/edit.h](models/edit.h) |
| `0C16EC00` |  |  | sample user counter | [devtools/README.md](devtools/README.md) |
| `0C16F2E0` | `question_clock` | `D2S_SelChallenge::Init` | sel challenge initialize | [versus/opening.h](versus/opening.h) |
| `0C16F640` |  | `D2S_SelChallenge::Exec` | sel challenge update | [versus/lobby.h](versus/lobby.h) |
| `0C16FAA0` |  | `D2S_SelChallenge::Draw` | sel challenge draw | [versus/pages.h](versus/pages.h) |
| `0C1703C0` | `open_colour_menu` | `D2S_SelColor::Init` | saved color open | [story/opening.h](story/opening.h) |
| `0C170C40` |  | `D2S_SelColor::Exec` | saved color update | [story/selection_colour.h](story/selection_colour.h) |
| `0C171E20` |  | `D2S_SelReceive::Init` | sel receive enter | [versus/opening.h](versus/opening.h) |
| `0C172880` |  | `D2S_SelReceive::Exec` | sel receive tick | [versus/lobby.h](versus/lobby.h) |
| `0C172A80` |  | `D2S_SelReceive::Draw` | sel receive draw | [versus/pages.h](versus/pages.h) |
| `0C172FC0` |  | `D2S_SelMain00::Init` | d2s main open | [devtools/README.md](devtools/README.md) |
| `0C173400` |  |  | d2s wait construct | [devtools/README.md](devtools/README.md) |
| `0C1735E0` |  | `D2S_SelSubWait::Init` | d2s wait enter | [devtools/README.md](devtools/README.md) |
| `0C173940` |  | `D2S_SelSubWait::Exec` | d2s wait update | [devtools/README.md](devtools/README.md) |
| `0C173980` |  | `D2S_SelSubWait::Exit` | d2s wait exit | [devtools/README.md](devtools/README.md) |
| `0C173B20` |  |  | d2s challenge construct | [devtools/README.md](devtools/README.md) |
| `0C173D20` |  | `D2S_SelSubChallenge::Init` | d2s challenge enter | [devtools/README.md](devtools/README.md) |
| `0C1744E0` |  | `D2S_SelSubChallenge::Exec` | d2s challenge update | [devtools/README.md](devtools/README.md) |
| `0C174520` |  | `D2S_SelSubChallenge::Exit` | d2s challenge exit | [devtools/README.md](devtools/README.md) |
| `0C1747A0` |  |  | record construct | [devtools/README.md](devtools/README.md) |
| `0C1749A0` |  | `D2S_SelSubReceive::Init` | d2s receive enter | [devtools/README.md](devtools/README.md) |
| `0C174CE0` |  | `D2S_SelSubReceive::Exec` | d2s receive update | [devtools/README.md](devtools/README.md) |
| `0C174D20` |  | `D2S_SelSubReceive::Exit` | d2s receive exit | [devtools/README.md](devtools/README.md) |
| `0C175100` |  | `D2S_SelSub02::Init` | d2s maker parent open | [devtools/README.md](devtools/README.md) |
| `0C175460` |  | `D2S_SelSub02::Exec` | d2s maker parent update | [devtools/README.md](devtools/README.md) |
| `0C1754A0` |  | `D2S_SelSub02::Exit` | d2s maker parent exit | [devtools/README.md](devtools/README.md) |
| `0C175520` |  | `D2S_SelMain00::~D2S_SelMain00` | d2s main destroy | [devtools/README.md](devtools/README.md) |
| `0C175BA0` | `update_lobby` | `D2S_SelPreWait::Exec` | sel pre wait tick | [versus/lobby.h](versus/lobby.h) |
| `0C1763A0` |  | `D2S_SelWait::Init` | sel wait enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1767A0` |  | `D2S_SelWait::Exec` | sel wait tick | [versus/lobby.h](versus/lobby.h) |
| `0C176940` | `draw_waiting_for_other` | `D2S_SelWait::Draw` | sel wait draw | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C176D20` |  |  | sample media blocks | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C176DE0` |  |  | display media samples | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C177080` |  |  | capture or dual banks | [models/screen_picture.h](models/screen_picture.h) |
| `0C177340` | `packed_size` |  | card backup size | [cards/cabinet.h](cards/cabinet.h) |
| `0C1773A0` |  |  | card backup prefix size | [cards/README.md](cards/README.md) |
| `0C177400` | `pack` |  | card backup pack | [cards/cabinet.h](cards/cabinet.h) |
| `0C1774A0` | `unpack` |  | card backup unpack | [cards/cabinet.h](cards/cabinet.h) |
| `0C1778A0` |  | `D2S_VersusResult::Init` | versus result enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1778C0` |  | `D2S_VersusResult::Exec` | versus result update | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C177A60` | `versus_points` |  | versus build score record | [story/rivals.h](story/rivals.h) |
| `0C178360` | `first_continue_step` | `D2S_VersusContinue::Init` | versus continue enter | [versus/opening.h](versus/opening.h) |
| `0C179500` |  | `D2S_VersusContinue::Exec` | versus continue update | [credits/credits.h](credits/credits.h) |
| `0C179CE0` |  | `D2S_VersusContinue::Exit` | versus continue close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C17A1A0` |  | `D2S_VersusLoserWait::Init` | versus loser wait enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C17A500` | `loser_may_leave` | `D2S_VersusLoserWait::Exec` | versus loser wait tick | [versus/versus.h](versus/versus.h) |
| `0C17A6A0` |  | `D2S_VersusLoserWait::Exit` | versus loser wait close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C17ABA0` |  | `D2S_VersusEnemyInfo::Init` | versus enemy info open | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C17AC00` |  | `D2S_VersusEnemyInfo::Exec` | versus enemy info tick | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C17AD00` |  | `D2S_VersusEnemyInfo::Exit` | versus enemy info close | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C17B0A0` | `aura_for` |  | race aura initialize | [display/aura.h](display/aura.h) |
| `0C17B7E0` |  |  | race aura update colors | [display/aura.h](display/aura.h) |
| `0C17B900` | `draw_glow` |  | race aura draw | [display/cup_and_glow.h](display/cup_and_glow.h) |
| `0C17C580` |  |  | surface attach | [effects/README.md](effects/README.md) |
| `0C17C5E0` | `light_flame` |  | surface effect update | [effects/backfire.h](effects/backfire.h) |
| `0C17C840` |  |  | surface construct | [effects/backfire.h](effects/backfire.h) |
| `0C17CB00` |  |  | surface effect draw | [effects/backfire.h](effects/backfire.h) |
| `0C17D020` | `draw_cup` |  | cup water draw | [display/cup_and_glow.h](display/cup_and_glow.h) |
| `0C17D2A0` | `update_cup` |  | cup water update | [display/cup_of_water.h](display/cup_of_water.h) |
| `0C17D560` |  |  | scene effect manager construct | [effects/light_trails.h](effects/light_trails.h) |
| `0C17D600` | `spits_flames` |  | primary surface policy | [effects/backfire.h](effects/backfire.h) |
| `0C17D660` |  |  | secondary surface policy | [effects/backfire.h](effects/backfire.h) |
| `0C17DFE0` |  |  | scene dynamic effect list | [display/race_picture.h](display/race_picture.h) |
| `0C17E040` |  |  | scene effect insert | [effects/README.md](effects/README.md) |
| `0C17E0E0` |  |  | dynamic effect construct | [scenery/rain_and_snow.h](scenery/rain_and_snow.h) |
| `0C17E3A0` |  |  | dynamic effect storage | [scenery/rain_and_snow.h](scenery/rain_and_snow.h) |
| `0C17E940` |  |  | model impact alpha | [scenery/README.md](scenery/README.md) |
| `0C17EBE0` |  |  | dynamic quad vertices | [scenery/rain_and_snow.h](scenery/rain_and_snow.h) |
| `0C17F7E0` |  |  | dynamic effect update | [scenery/rain_and_snow.h](scenery/rain_and_snow.h) |
| `0C180B00` | `sun_is_visible` |  | projection effect enabled | [effects/sun.h](effects/sun.h) |
| `0C180C60` |  |  | projection effect update | [effects/sun.h](effects/sun.h) |
| `0C181160` |  |  | ky light effect setup | [effects/light_trails.h](effects/light_trails.h) |
| `0C1814E0` |  |  | ribbon area gate | [effects/README.md](effects/README.md) |
| `0C181780` |  |  | collision probe | [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md) |
| `0C181EA0` |  |  | collision probe caller | [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md) |
| `0C1821C0` |  |  | collision probe dispatch | [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md) |
| `0C182760` | `bunta_talk_after_win` | `hBuntaWon::Init` | bunta win screen start | [bunta/bunta.h](bunta/bunta.h) |
| `0C182840` | `update_challenge_end` | `hBuntaWon::Exec` | bunta outcome screen update | [bunta/bunta.h](bunta/bunta.h) |
| `0C182A60` | `bunta_talk_after_loss` | `hBuntaLost::Init` | bunta loss screen start | [bunta/bunta.h](bunta/bunta.h) |
| `0C182C00` | `bunta_talk_before` | `BuntaScene::Init` | bunta scene enter | [bunta/bunta.h](bunta/bunta.h) |
| `0C183CE0` |  | `HBuntaSelCrs::Init` | bunta course child start | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C184240` | `update_challenge_menu` | `HBuntaSelCrs::Exec` | bunta course child update | [bunta/bunta.h](bunta/bunta.h) |
| `0C1846E0` |  | `HBuntaSelCrs::Draw` | bunta course child draw | [panels3d/README.md](panels3d/README.md) |
| `0C184780` |  | `HBuntaSelCrs::Exit` | bunta course child close | [panels3d/README.md](panels3d/README.md) |
| `0C1848C0` |  | `HBunta::HBunta` | bunta construct | [UNUSED.md](UNUSED.md) |
| `0C185C60` | `next_bunta_scene` | `HBunta::Exec` | bunta update | [story/rivals.h](story/rivals.h) |
| `0C185F00` | `can_afford_another` |  | bunta threshold exceeded | [story/rivals.h](story/rivals.h) |
| `0C186400` |  | `HSelectBuntaCrs::Init` | bunta course screen enter | [panels3d/README.md](panels3d/README.md) |
| `0C186620` |  | `HSelectBuntaCrs::Exec` | bunta course screen update | [panels3d/README.md](panels3d/README.md) |
| `0C186680` |  | `HSelectBuntaCrs::Exit` | bunta course screen exit | [panels3d/README.md](panels3d/README.md) |
| `0C1869C0` |  | `HLoadBuntaCrs::Init` | bunta loading enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C186C00` |  | `HLoadBuntaCrs::Exec` | bunta loading tick | [loading/scenes.h](loading/scenes.h) |
| `0C186E60` |  | `HLoadBuntaCrs::Exit` | bunta loading leave | [panels3d/README.md](panels3d/README.md) |
| `0C1871C0` |  | `HRaceBunta::Create` | bunta race create | [sequence/race_part.h](sequence/race_part.h) |
| `0C1874C0` |  | `HRaceBunta::Init` | bunta race enter | [sequence/race_part.h](sequence/race_part.h) |
| `0C1875E0` |  | `HRaceBunta::Exit` | bunta race release | [sequence/race_part.h](sequence/race_part.h) |
| `0C1876A0` |  |  | bunta race begin from load | [sequence/race_part.h](sequence/race_part.h) |
| `0C1876E0` |  |  | bunta race receive result | [sequence/race_part.h](sequence/race_part.h) |
| `0C187960` |  | `HSSNCloseBunta::Init` | bunta session close enter | [hardware/README.md](hardware/README.md) |
| `0C1879C0` |  | `HSSNCloseBunta::Exec` | bunta session close update | [hardware/README.md](hardware/README.md) |
| `0C187A20` |  | `HSSNCloseBunta::Exit` | bunta session close leave | [hardware/README.md](hardware/README.md) |
| `0C187FA0` | `bunta_points` |  | bunta race result write | [story/rivals.h](story/rivals.h) |
| `0C1884C0` |  | `HContinueBunta::Init` | continue initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C188F60` |  | `HContinueBunta::Exec` | continue update | [credits/credits.h](credits/credits.h) |
| `0C189740` |  | `HEjectCardBunta::Exec` | eject card bunta update | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C189A40` |  | `HGameOverBunta::Init` | bunta game over initialize | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C189F80` |  | `HResultExBunta::Init` | bunta extra result enter | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C18A480` |  | `HResultExBunta::Exec` | bunta extra result update | [time_attack/opening.h](time_attack/opening.h) |
| `0C18A760` |  | `HResultBunta::Init` | forward | [hardware/README.md](hardware/README.md) |
| `0C18A780` |  | `HResultBunta::Exec` | forward | [hardware/README.md](hardware/README.md) |
| `0C18A7A0` |  | `HResultBunta::Exit` | forward | [hardware/README.md](hardware/README.md) |
| `0C18A940` | `career_progress` |  | card progress total | [rules/finish.h](rules/finish.h) |
| `0C18ACE0` | `open_lesson` | `HLecture::Init` | lecture setup | [time_attack/opening.h](time_attack/opening.h) |
| `0C18BB80` | `lesson_kind` |  | lecture select policy | [story/screens_lesson.h](story/screens_lesson.h) |
| `0C18BBE0` | `lay_out_value` |  | lecture main value | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18BD80` |  |  | lecture first percentage | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18BDC0` |  |  | lecture second percentage | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18BE00` | `lay_out_share` |  | lecture decimal display | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18BFE0` |  |  | lecture point count | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18C020` |  |  | lecture last count | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18C060` | `lay_out_count` |  | lecture integer display | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18C1E0` | `marked_as_faster` |  | lecture marker columns | [display/advice_map.h](display/advice_map.h) |
| `0C18C560` |  |  | lecture standalone time | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18C720` | `lay_out_time` |  | lecture time glyphs | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18C940` | `lay_out_times` |  | lecture prepare two rows | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18CA60` | `choose_lesson` |  | lecture result setup | [story/screens_lesson.h](story/screens_lesson.h) |
| `0C18D0E0` | `worst_section` |  | lecture largest time gap | [story/screens_lesson.h](story/screens_lesson.h) |
| `0C18D140` | `mark_mistakes` |  | lecture process points | [display/advice_map.h](display/advice_map.h) |
| `0C18D6A0` | `draw_driven_lines` |  | lecture record groups | [display/advice_map.h](display/advice_map.h) |
| `0C18D880` | `update_lesson_page` | `HLecture::Exec` | line controller update | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18DA60` |  |  | line display prepare | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18DBC0` | `draw_lesson_table` |  | line layout items | [panels/lesson.h](panels/lesson.h) |
| `0C18E0A0` | `draw_advice` |  | line labels draw | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18E160` | `draw_lesson_map` |  | line series present | [panels/lesson.h](panels/lesson.h) |
| `0C18E4E0` |  |  | line background style | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18E560` |  |  | line highlight | [panels/lesson.h](panels/lesson.h) |
| `0C18E7A0` |  |  | shape draw outline | [panels/lesson.h](panels/lesson.h) |
| `0C18E9E0` |  |  | line polygon map | [panels/lesson.h](panels/lesson.h) |
| `0C18EB00` |  |  | line background records | [panels/lesson.h](panels/lesson.h) |
| `0C18ECA0` |  |  | line primary records | [panels/lesson.h](panels/lesson.h) |
| `0C18EFA0` |  |  | line secondary records | [panels/lesson.h](panels/lesson.h) |
| `0C18F2A0` | `start_bend_again` |  | line channel reset | [panels/lesson.h](panels/lesson.h) |
| `0C18F3C0` | `draw_bend` |  | line series draw and mark | [panels/lesson.h](panels/lesson.h) |
| `0C18FA00` | `arrow_angle` |  | line background pose | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C18FB80` |  |  | line fade overlay | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C1900A0` |  |  | lecture project primary | [display/advice_map.h](display/advice_map.h) |
| `0C190240` |  |  | lecture project group | [display/advice_map.h](display/advice_map.h) |
| `0C190460` | `course_to_map` |  | line style vector | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C190500` | `map_to_pixel` |  | shape to canvas | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C190600` | `line_colour` |  | lecture record color | [display/advice_map.h](display/advice_map.h) |
| `0C190700` | `line_width` |  | line series width | [panels/lesson.h](panels/lesson.h) |
| `0C190740` | `growing_corner` |  | line transition vector | [panels/lesson.h](panels/lesson.h) |
| `0C190820` | `pixel_to_sheet` |  | lecture project screen | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C1908C0` |  |  | line screen vector | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C190940` | `map_pixel_to_sheet` |  | canvas to fixed depth | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C1909C0` | `lesson_digit` |  | lecture digit token | [panels/lesson_table.h](panels/lesson_table.h) |
| `0C1909E0` |  |  | line style alpha | [panels/lesson.h](panels/lesson.h) |
| `0C190D00` | `place_along_course` |  | race sample publish | [display/advice_map.h](display/advice_map.h) |
| `0C190DC0` | `note_sample` |  | race sample capture | [display/advice_map.h](display/advice_map.h) |
| `0C190F00` | `light_wall_hits` |  | count finish wall contacts | [rules/finish.cpp](rules/finish.cpp) |
| `0C191060` | `narrower` |  | ifont glyph reduction | [panels/text.h](panels/text.h) |
| `0C191260` |  |  | car surface scalar | [cars/README.md](cars/README.md) |
| `0C191320` |  |  | car second parameter | [cars/README.md](cars/README.md) |
| `0C191680` |  |  | relay append name glyphs | [attract/relay.h](attract/relay.h) |
| `0C1916E0` | `level_text` |  | relay append level glyphs | [attract/relay.h](attract/relay.h) |
| `0C1917A0` |  |  | constant | [attract/relay.h](attract/relay.h) |
| `0C191800` |  |  | read global early | [attract/relay.h](attract/relay.h) |
| `0C1918E0` |  |  | visit flag label | [panels/README.md](panels/README.md) |
| `0C191900` |  |  | visit indexed label | [panels/README.md](panels/README.md) |
| `0C191920` |  |  | rival result name | [panels/README.md](panels/README.md) |
| `0C191A40` |  |  | start palette select | [panels/README.md](panels/README.md) |
| `0C1920C0` |  |  | card backup course name | [leftovers/README.md](leftovers/README.md) |
| `0C192160` |  |  | card backup course model | [leftovers/README.md](leftovers/README.md) |
| `0C192280` |  |  | course camera path | [loading/cameras.h](loading/cameras.h) |
| `0C1924A0` |  |  | constant 2000 | [attract/relay.h](attract/relay.h) |
| `0C1924C0` |  |  | constant 20000 | [attract/relay.h](attract/relay.h) |
| `0C192560` |  |  | constant | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C1926A0` |  |  | constant | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1926C0` |  |  | constant 1279 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C192780` |  |  | constant 2479 | [cards/session.h](cards/session.h) |
| `0C192A20` |  |  | constant 1679 | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1934A0` | `select_mode_picture` |  | mode display select | [panels3d/choices.h](panels3d/choices.h) |
| `0C193500` |  |  | mode choice draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C193740` | `draw_mode_page` | `d3h_ModeSelectDisp::Draw` | mode select display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C194A00` | `move_on_course_row` |  | course selection motion select | [panels3d/courses.h](panels3d/courses.h) |
| `0C194AE0` |  | `d3h_CourseSelectCmnDisp::Draw` | course common apply selection | [hardware/README.md](hardware/README.md) |
| `0C194B20` | `draw_course_page_frame` |  | course common draw static | [panels3d/courses.h](panels3d/courses.h) |
| `0C194C60` | `draw_course_row` |  | course selection list draw | [panels3d/courses.h](panels3d/courses.h) |
| `0C1951E0` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C195780` | `draw_story_course_page` | `d3h_CourseSelectKSDisp::Draw` | course selection ks draw | [panels3d/courses.h](panels3d/courses.h) |
| `0C195CA0` |  | `d3h_CourseSelectTADisp::Draw` | forward | [hardware/README.md](hardware/README.md) |
| `0C196BE0` |  | `d3h_KS_RivalSelectDisp::Draw` | forward | [hardware/README.md](hardware/README.md) |
| `0C196C00` | `draw_opponent_page_frame` |  | ks rival draw static | [panels3d/courses.h](panels3d/courses.h) |
| `0C196CE0` | `draw_opponent_list` |  | ks rival list draw | [panels3d/courses.h](panels3d/courses.h) |
| `0C197E00` | `draw_direction_page` | `d3h_TA_RouteSelectDisp::Draw` | ta route display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C198880` | `draw_weather_page` | `d3h_TA_WeatherSelectDisp::Draw` | ta weather display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1992E0` | `draw_time_of_day_page` | `d3h_TA_TimeZoneSelectDisp::Draw` | ta time zone display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1997E0` |  |  | ta best time display set row | [panels3d/README.md](panels3d/README.md) |
| `0C199880` |  |  | ta best time display draw glyph | [panels3d/choices.h](panels3d/choices.h) |
| `0C199960` |  |  | ta best time display draw row | [panels3d/choices.h](panels3d/choices.h) |
| `0C199B20` | `draw_best_times_page` | `d3h_TA_BestTimeDisp::Draw` | ta best time display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C199F60` | `draw_course_name` | `d3h_CourseListDisp::Draw` | course list display draw | [panels3d/courses.h](panels3d/courses.h) |
| `0C19A220` | `draw_music_title` | `d3h_BGMListDisp::Draw` | bgm list display draw | [panels3d/courses.h](panels3d/courses.h) |
| `0C19A940` | `select_bunta_course` |  | bunta course display select | [panels3d/courses.h](panels3d/courses.h) |
| `0C19A980` | `draw_bunta_page` | `d3h_CourseSelectBuntaDisp::Draw` | bunta course display draw | [panels3d/courses.h](panels3d/courses.h) |
| `0C19AC60` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C19AF80` |  |  | start base empty hook | [scenery/README.md](scenery/README.md) |
| `0C19B060` |  |  | scene view update | [hardware/README.md](hardware/README.md) |
| `0C19B1E0` |  |  | scene view direction | [scenery/README.md](scenery/README.md) |
| `0C19B240` |  |  | start car attach | [cars/README.md](cars/README.md) |
| `0C19B8C0` |  |  | start resource deferred step | [loading/course.h](loading/course.h) |
| `0C19C020` |  |  | start four models load | [loading/course.h](loading/course.h) |
| `0C19C660` |  |  | start four resource deferred step | [loading/course.h](loading/course.h) |
| `0C19CE80` |  |  | scene view model query | [scenery/course_view.h](scenery/course_view.h) |
| `0C19CEC0` |  |  | scene view model draw | [scenery/README.md](scenery/README.md) |
| `0C19CF40` |  |  | course first model submit alternate | [scenery/README.md](scenery/README.md) |
| `0C19CFA0` |  |  | course model bounds | [scenery/README.md](scenery/README.md) |
| `0C19D000` |  |  | course model submit | [scenery/README.md](scenery/README.md) |
| `0C19D0C0` |  |  | course model submit alternate | [scenery/README.md](scenery/README.md) |
| `0C19D7A0` |  |  | course df21 update component positions | [scenery/README.md](scenery/README.md) |
| `0C19E3C0` |  |  | course df2 21 update component positions | [scenery/README.md](scenery/README.md) |
| `0C19F3C0` |  |  | scene view group0 cursor | [scenery/README.md](scenery/README.md) |
| `0C1A03C0` |  |  | course hd21 update component positions | [scenery/README.md](scenery/README.md) |
| `0C1A1140` |  |  | course hd2 21 update component positions | [scenery/README.md](scenery/README.md) |
| `0C1A20A0` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C1A3180` |  |  | course sy3 update component positions | [scenery/README.md](scenery/README.md) |
| `0C1A36C0` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C1A3D40` |  |  | course sy2 3 update component positions | [scenery/README.md](scenery/README.md) |
| `0C1A43A0` |  |  | forward | [hardware/README.md](hardware/README.md) |
| `0C1A43C0` |  |  | course sy2 3 attach car resources | [scenery/README.md](scenery/README.md) |
| `0C1A4A60` |  |  | course uh21 update component positions | [scenery/README.md](scenery/README.md) |
| `0C1A5580` |  |  | course uh2 select nearby lights | [cars/street_lights.h](cars/street_lights.h) |
| `0C1A59E0` |  |  | course uh2 21 update component positions | [scenery/README.md](scenery/README.md) |
| `0C1A6180` |  |  | start group7 shadow construct | [scenery/course_view.h](scenery/course_view.h) |
| `0C1A67C0` |  |  | course tu3 update positions | [scenery/README.md](scenery/README.md) |
| `0C1A7480` |  |  | course tu2 3 update positions light | [cars/street_lights.h](cars/street_lights.h) |
| `0C1A7C00` |  |  | start direction | [scenery/README.md](scenery/README.md) |
| `0C1A7C40` |  |  | course vh3 construct | [leftovers/README.md](leftovers/README.md) |
| `0C1A8100` |  |  | course vh3 select nearby lights | [cars/street_lights.h](cars/street_lights.h) |
| `0C1A85A0` |  |  | course vh3 draw main | [leftovers/README.md](leftovers/README.md) |
| `0C1A91A0` | `streak_opacity` |  | ribbon vertices | [effects/light_trails.h](effects/light_trails.h) |
| `0C1A9320` | `update_lamp` |  | ribbon history draw | [effects/light_trails.h](effects/light_trails.h) |
| `0C1A9A40` |  |  | ribbon car points | [effects/light_trails.h](effects/light_trails.h) |
| `0C1A9CE0` | `update_light_trails` |  | ribbon update | [effects/light_trails.h](effects/light_trails.h) |
| `0C1AA3C0` | `write_card` |  | card pack snapshot | [cards/card.h](cards/card.h) |
| `0C1AAA20` | `read_card` |  | card apply bhr record | [cards/card.h](cards/card.h) |
| `0C1AB140` | `write_times` |  | card encode courses | [cards/card.h](cards/card.h) |
| `0C1AB9C0` | `read_times` |  | card decode courses | [cards/card.h](cards/card.h) |
| `0C1AC280` |  |  | card bind record bits | [cards/time_digits.h](cards/time_digits.h) |
| `0C1AC680` |  |  | card dump state | [garage/garage.h](garage/garage.h) |
| `0C1ACC40` | `set_course_look` |  | start member initialize | [scenery/course_light.h](scenery/course_light.h) |
| `0C1AD580` |  |  | scene view member update | [scenery/README.md](scenery/README.md) |
| `0C1AD6E0` |  |  | course model references clear | [scenery/README.md](scenery/README.md) |
| `0C1ADFE0` |  |  | burst update | [scenery/rain_and_snow.h](scenery/rain_and_snow.h) |
| `0C1AE560` | `follow` |  | parameter filter step | [display/race_display.cpp](display/race_display.cpp) |
| `0C1AE6A0` | `follow` |  | second order filter step | [display/race_display.cpp](display/race_display.cpp) |
| `0C1AF560` | `select_tuning_course` |  | parts course display set current | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1AF5A0` | `set_tuning_makers` |  | parts course display set selections | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1AF640` | `set_tuning_rival` |  | parts course display set state | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1AF660` | `set_tuning_confirmed` |  | parts course display set fade | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1AF680` | `draw_tuning_page` | `d3t_PartsCrsDisp::Draw` | parts course display draw | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1B0760` | `draw_menu_background` | `d3t_PartsCrsDisp2::Draw` | parts course display2 draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B0800` | `place_tuning_marks` | `d3t_PartsCrsDisp::InitPosCursor` | parts course display init pos cursor | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1B1300` | `draw_name_page` | `d3t_NameEntryDisp::Draw` | name entry ui draw | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1B1820` | `letter_picture` |  | name entry glyph uv | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1B1CA0` |  | `d3t_NameEntryDisp2::Draw` | name entry digit display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B1FE0` |  | `mBuntaChallengeTest::Init` | bunta challenge setup | [devtools/README.md](devtools/README.md) |
| `0C1B2D20` |  | `mBuntaChallengeTest::Exec` | bunta challenge controller update | [devtools/conditions.h](devtools/conditions.h) |
| `0C1B2FC0` | `open_bunta_conditions` | `mBuntaSelectCondition::Init` | bunta condition enter | [devtools/conditions.h](devtools/conditions.h) |
| `0C1B3000` | `update_bunta_conditions` | `mBuntaSelectCondition::Exec` | bunta condition update | [devtools/conditions.h](devtools/conditions.h) |
| `0C1B39C0` | `turn_list` |  | bound selection update | [story/selection.h](story/selection.h) |
| `0C1B3AC0` |  |  | helper copy template | [panels3d/README.md](panels3d/README.md) |
| `0C1B3B20` |  |  | reset selection camera view | [panels3d/README.md](panels3d/README.md) |
| `0C1B3C20` |  |  | build selection camera view | [panels3d/README.md](panels3d/README.md) |
| `0C1B4660` | `draw_colour_chips` |  | draw body color chips | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B49E0` | `draw_car_page_front` | `krCarSelectDisp::Draw` | small car display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B5880` | `move_on_car_strip` |  | car preview move choice | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B59E0` |  |  | car preview fixed layers | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B5A60` |  |  | car preview selection pair | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B5B40` |  |  | car preview choice strip | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B5E20` |  |  | car preview mapped layers | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B5F80` |  |  | car preview row overlay | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B6020` | `draw_car_page` | `krCarSelectDisp2::Draw` | large car display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B68E0` | `draw_maker_list` | `krEmblemListDisp::Draw` | emblem list display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B7100` | `draw_maker_background` | `krMakerSelectDisp::Draw` | maker select display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B7CC0` | `draw_mission_page` | `krMissionSelectDisp::Draw` | mission select display draw | [panels3d/choices.h](panels3d/choices.h) |
| `0C1B8F60` |  |  | ui object update | [story/SCREENS.md](story/SCREENS.md) |
| `0C1B8FE0` |  | `krSelCmn::Draw` | selection display apply | [hardware/README.md](hardware/README.md) |
| `0C1B90E0` |  |  | display projection configure | [panels3d/stage.h](panels3d/stage.h) |
| `0C1B9940` | `gliding_mark` |  | animate and draw selection cursor | [panels3d/stage.h](panels3d/stage.h) |
| `0C1BA2A0` | `entry_mark` |  | parts cursor draw | [panels3d/stage.h](panels3d/stage.h) |
| `0C1BABC0` |  |  | selection digit draw | [panels3d/stage.h](panels3d/stage.h) |
| `0C1BAD40` |  | `krSelMgr::createInstance` | slot manager open | [story/SCREENS.md](story/SCREENS.md) |
| `0C1BB480` |  | `krSelMgr::internalLoadModel` | slot manager load | [loading/scenes.h](loading/scenes.h) |
| `0C1BB640` |  | `krSelMgr::internalUnloadModel` | slot resource unload | [loading/scenes.h](loading/scenes.h) |
| `0C1BB6E0` | `get` |  | slot resource get | [loading/scenes.h](loading/scenes.h) |
| `0C1BB720` | `acquire` | `krSelMgr::loadModel` | slot manager acquire | [loading/scenes.h](loading/scenes.h) |
| `0C1BB780` | `release` | `krSelMgr::unloadModel` | slot resource release | [loading/scenes.h](loading/scenes.h) |
| `0C1BB860` | `delay_all` | `krSelMgr::delayAll` | slot manager delay all | [loading/scenes.h](loading/scenes.h) |
| `0C1BBCC0` |  |  | ui visible nodes draw | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C1BC260` |  | `krSelPane::Exec` | selection pane draw | [panels3d/README.md](panels3d/README.md) |
| `0C1BC5E0` |  | `krSelSub::Exit` | selection sub exit | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1BC620` |  |  | v3 mode select construct | [devtools/README.md](devtools/README.md) |
| `0C1BC7E0` |  | `krModeSelectMain::Init` | kr mode menu open | [devtools/README.md](devtools/README.md) |
| `0C1BC880` |  | `krModeSelectMain::Exec` | kr mode menu update | [devtools/README.md](devtools/README.md) |
| `0C1BC8C0` |  | `krModeSelectMain::Exit` | kr mode menu exit | [devtools/README.md](devtools/README.md) |
| `0C1BC920` |  |  | engine test construct | [devtools/README.md](devtools/README.md) |
| `0C1BCAE0` |  | `yEngineTest::~yEngineTest` | engine test destroy | [devtools/README.md](devtools/README.md) |
| `0C1BCB60` |  | `yEngineTest::Init` | engine test reset selection | [devtools/README.md](devtools/README.md) |
| `0C1BCB80` | `update_engine_test` | `yEngineTest::Exec` | engine test update | [devtools/test_screens.h](devtools/test_screens.h) |
| `0C1BCFE0` |  | `yEngineTest::Exit` | engine test leave | [devtools/README.md](devtools/README.md) |
| `0C1BD060` |  |  | ranking noop | [devtools/README.md](devtools/README.md) |
| `0C1BD8C0` | `draw_ranking_heading` |  | ranking heading | [panels/rankings.h](panels/rankings.h) |
| `0C1BD9A0` | `draw_page_marks` |  | ranking overlay selection | [panels/rankings.h](panels/rankings.h) |
| `0C1BDA20` |  |  | ranking overlay rows | [panels/rankings.h](panels/rankings.h) |
| `0C1BDC00` | `draw_best_by_car` |  | ranking overlay pages | [panels/rankings.h](panels/rankings.h) |
| `0C1BDD40` | `row_glow` |  | ranking geometry | [panels/rankings.h](panels/rankings.h) |
| `0C1BDE80` | `draw_ranking_row` |  | ranking record detail | [panels/rankings.h](panels/rankings.h) |
| `0C1BE520` |  |  | ranking tint update | [panels3d/choices.h](panels3d/choices.h) |
| `0C1CB160` | `find_letter` |  | font find glyph | [panels/text.h](panels/text.h) |
| `0C1CB200` | `draw_line` |  | font draw text | [panels/text.h](panels/text.h) |
| `0C1CB420` | `text_width` |  | font measure text | [panels/text.h](panels/text.h) |
| `0C1CB940` |  |  | text owner construct | [panels/text.h](panels/text.h) |
| `0C1CD4A0` |  |  | text owner scan picture | [panels/text.h](panels/text.h) |
| `0C1CDC80` |  | `enRating::Exec` | rating screen update | [attract/demo.h](attract/demo.h) |
| `0C1CE3E0` |  | `enRating2::Exec` | rating2 update | [attract/demo.h](attract/demo.h) |
| `0C1CF0A0` |  |  | view services | [scenery/lamps.h](scenery/lamps.h) |
| `0C1CF360` |  |  | model construct | [cars/assembly.h](cars/assembly.h) |
| `0C1CF660` |  |  | replace race audio bank | [loading/race.h](loading/race.h) |
| `0C1CF960` |  |  | sound stream start | [hardware/sound.h](hardware/sound.h) |
| `0C1CF9A0` |  |  | sound stream activate | [hardware/sound.h](hardware/sound.h) |
| `0C1CFA00` |  |  | sound stop channel slot | [hardware/sound.h](hardware/sound.h) |
| `0C1CFA40` |  |  | sound release channel slot | [hardware/sound.h](hardware/sound.h) |
| `0C1CFA80` |  |  | sound stream volume | [hardware/sound.h](hardware/sound.h) |
| `0C1CFB60` | `update_fade` |  | sound stream fade update | [hardware/sound.h](hardware/sound.h) |
| `0C1CFBE0` | `start_fade` |  | sound stream fade create | [hardware/sound.h](hardware/sound.h) |
| `0C1CFDE0` |  |  | sound stream reset | [hardware/sound.h](hardware/sound.h) |
| `0C1D0880` |  |  | view apply | [models/matrices.h](models/matrices.h) |
| `0C1D09E0` |  |  | view refresh | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C1D0B60` |  |  | view sphere depth | [effects/skid_marks.h](effects/skid_marks.h) |
| `0C1D14A0` |  |  | curve weights | [models/README.md](models/README.md) |
| `0C1D1CE0` |  |  | filesystem read sectors | [LIBRARY.md](LIBRARY.md) |
| `0C1D37E0` |  |  | dynamic color pack | [LIBRARY.md](LIBRARY.md) |
| `0C1D3860` |  |  | view convert record | [attract/scenes.h](attract/scenes.h) |
| `0C1D3A60` |  |  | view submit record composed scalar | [scenery/lamps.h](scenery/lamps.h) |
| `0C1D4BE0` |  |  | model cursor initialize | [models/model_file.h](models/model_file.h) |
| `0C1D4C40` |  |  | model cursor next | [models/model_file.h](models/model_file.h) |
| `0C1D4FC0` | `compiled_bytes` |  | model size | [models/model_file.h](models/model_file.h) |
| `0C1D5160` |  |  | model materialize | [models/model_file.h](models/model_file.h) |
| `0C1D5720` |  |  | model part bytes | [models/model_file.h](models/model_file.h) |
| `0C1D5960` |  |  | model build part | [models/model_file.h](models/model_file.h) |
| `0C1D7120` |  |  | model submit sections | [panels/sprites.h](panels/sprites.h) |
| `0C1D7900` |  |  | model sections without instance | [models/README.md](models/README.md) |
| `0C1D8060` |  |  | model section packet | [models/README.md](models/README.md) |
| `0C1D8440` | `corner_bytes` |  | model vertex bytes | [models/model_file.h](models/model_file.h) |
| `0C1D8480` |  |  | model texture prepare | [models/textures.h](models/textures.h) |
| `0C1D8A60` | `prepare_textures` |  | model prepare | [models/textures.h](models/textures.h) |
| `0C1D8C20` |  |  | model texture release part | [models/textures.h](models/textures.h) |
| `0C1D8F60` | `release_textures` |  | model texture release | [models/textures.h](models/textures.h) |
| `0C1D9080` |  |  | model texture rebind | [models/textures.h](models/textures.h) |
| `0C1D9940` |  |  | clip fixed vertices | [cars/shadow.h](cars/shadow.h) |
| `0C1D9D20` |  |  | clip referenced vertices | [cars/shadow.h](cars/shadow.h) |
| `0C1DA140` |  |  | clip cursor model | [cars/shadow.h](cars/shadow.h) |
| `0C1DA5C0` |  |  | radial clip fixed | [cars/shadow.h](cars/shadow.h) |
| `0C1DA9A0` |  |  | radial clip references | [cars/shadow.h](cars/shadow.h) |
| `0C1DADE0` |  |  | radial clip cursor | [cars/shadow.h](cars/shadow.h) |
| `0C1DB220` |  |  | clip place vertex | [cars/README.md](cars/README.md) |
| `0C1DB280` | `shadow_offset` |  | draw clipped model | [cars/shadow.h](cars/shadow.h) |
| `0C1DB8C0` |  |  | io cycle | [hardware/sound.h](hardware/sound.h) |
| `0C1DC380` |  |  | raw model texture prepare | [models/textures.h](models/textures.h) |
| `0C1DCC20` |  |  | render high bits | [LIBRARY.md](LIBRARY.md) |
| `0C1DCC80` |  |  | render sign mode | [LIBRARY.md](LIBRARY.md) |
| `0C1DCE60` |  |  | raw material finish noop | [LIBRARY.md](LIBRARY.md) |
| `0C1DCEA0` |  |  | scene weight table initialize | [LIBRARY.md](LIBRARY.md) |
| `0C1DD400` |  |  | model view bounds | [LIBRARY.md](LIBRARY.md) |
| `0C1DDC4A` |  |  | vertex v1 continue | [LIBRARY.md](LIBRARY.md) |
| `0C1DE6DA` |  |  | vertex variant2 continuation | [LIBRARY.md](LIBRARY.md) |
| `0C1E0380` |  |  | scene select lights | [LIBRARY.md](LIBRARY.md) |
| `0C1E17C0` |  |  | submit saved vertex groups | [LIBRARY.md](LIBRARY.md) |
| `0C1E63C0` |  |  | scene draw packed strip | [LIBRARY.md](LIBRARY.md) |
| `0C1E7A00` |  |  | sprite rebind texture | [LIBRARY.md](LIBRARY.md) |
| `0C1E7B80` |  |  | call | [LIBRARY.md](LIBRARY.md) |
| `0C1E7E80` |  |  | sprite record submit | [panels/sprites.h](panels/sprites.h) |
| `0C1E8500` |  |  | sprite quad coordinates | [panels/sprites.h](panels/sprites.h) |
| `0C1E8810` |  |  | network invalidate | [hardware/files.h](hardware/files.h) |
| `0C1E8860` |  |  | connection write word | [hardware/README.md](hardware/README.md) |
| `0C1E8880` |  |  | network send halfwords | [hardware/network.h](hardware/network.h) |
| `0C1E8940` |  |  | network receive halfwords | [hardware/network.h](hardware/network.h) |
| `0C1E89A0` |  |  | connection read words | [hardware/network.h](hardware/network.h) |
| `0C1E8A20` |  |  | connection aux status | [hardware/network.h](hardware/network.h) |
| `0C1E8A40` |  |  | connection status | [hardware/network.h](hardware/network.h) |
| `0C1E8A60` |  |  | connection hold | [hardware/network.h](hardware/network.h) |
| `0C1E8AE0` |  |  | connection stride | [hardware/network.h](hardware/network.h) |
| `0C1E8B40` |  |  | connection identity | [hardware/network.h](hardware/network.h) |
| `0C1E8BC0` |  |  | connection role | [hardware/network.h](hardware/network.h) |
| `0C1E8CA0` | `begin_link` |  | connection begin | [hardware/network.h](hardware/network.h) |
| `0C1E8D20` | `update_link` |  | connection step | [hardware/network.h](hardware/network.h) |
| `0C1E8F80` |  |  | network mapped packet | [hardware/network.h](hardware/network.h) |
| `0C1E8FC0` |  |  | connection packet | [hardware/network.h](hardware/network.h) |
| `0C1E9020` |  |  | network status header | [hardware/network.h](hardware/network.h) |
| `0C1E9280` | `exchange_messages` |  | network exchange | [hardware/network.h](hardware/network.h) |
| `0C1E9360` | `place_of` |  | network relative slot | [hardware/network.h](hardware/network.h) |
| `0C1E9440` |  |  | network device probe | [hardware/network.h](hardware/network.h) |
| `0C1E9600` |  |  | network send dma | [hardware/README.md](hardware/README.md) |
| `0C1E96C0` |  |  | sound stream read header | [LIBRARY.md](LIBRARY.md) |
| `0C1ECA60` |  |  | sound begin transfer | [hardware/sound.h](hardware/sound.h) |
| `0C1ECF40` |  |  | sound service transfer | [hardware/sound.h](hardware/sound.h) |
| `0C1ED200` |  |  | sound unload bank | [hardware/sound.h](hardware/sound.h) |
| `0C1ED6A0` |  |  | sound channel command | [loading/race.h](loading/race.h) |
| `0C1ED840` |  |  | sound aux channel command | [loading/race.h](loading/race.h) |
| `0C1EF680` |  |  | callback state reset | [LIBRARY.md](LIBRARY.md) |
| `0C1EF8A0` |  |  | interrupt vector callback | [LIBRARY.md](LIBRARY.md) |
| `0C1EFC40` |  |  | forward | [LIBRARY.md](LIBRARY.md) |
| `0C1F0000` |  |  | periodic timer start | [hardware/cabinet.h](hardware/cabinet.h) |
| `0C1F0F80` |  |  | interrupt tables clear | [LIBRARY.md](LIBRARY.md) |
| `0C1F1B20` |  |  | platform allocator initialize | [LIBRARY.md](LIBRARY.md) |
| `0C1F21E0` |  |  | sound queue release channel | [LIBRARY.md](LIBRARY.md) |
| `0C1F3B00` |  |  | startup control configure | [LIBRARY.md](LIBRARY.md) |
| `0C1F43C0` |  |  | draw segment mode zero | [LIBRARY.md](LIBRARY.md) |
| `0C1F5920` |  |  | sprite submit attribute | [versus/break_in.h](versus/break_in.h) |
| `0C1F6260` | `to_world` |  | view transform point | [driving/game_math.h](driving/game_math.h) |
| `0C1F6280` | `turn_to_world` |  | model transform direction | [driving/game_math.h](driving/game_math.h) |
| `0C1F64A0` |  |  | matrix multiply words | [driving/game_math.h](driving/game_math.h) |
| `0C1F65C0` |  |  | matrix stack pop | [models/matrices.h](models/matrices.h) |
| `0C1F6610` |  |  | matrix stack push | [models/matrices.h](models/matrices.h) |
| `0C1F66A0` | `inverse` |  | matrix inverse rigid | [driving/game_math.h](driving/game_math.h) |
| `0C1F6798` |  |  | scene radians shared | [LIBRARY.md](LIBRARY.md) |
| `0C1F67E0` | `pitch_turns` |  | matrix rotate x | [camera/turns.h](camera/turns.h) |
| `0C1F68A0` | `yaw_turns` |  | matrix rotate y | [camera/turns.h](camera/turns.h) |
| `0C1F6950` | `roll_turns` |  | matrix rotate z | [camera/turns.h](camera/turns.h) |
| `0C1F69D0` |  |  | matrix scale | [panels3d/stage.h](panels3d/stage.h) |
| `0C1F6AC0` |  |  | matrix translate | [panels3d/stage.h](panels3d/stage.h) |
| `0C1F6B80` |  |  | vector dot3 | [driving/game_math.h](driving/game_math.h) |
| `0C1F6BC0` | `cross` |  | vector cross | [camera/camera.cpp](camera/camera.cpp) |
| `0C1F6C40` | `with_length` |  | car clip plane | [camera/camera.cpp](camera/camera.cpp) |
| `0C1F6CF0` |  |  | vector normalize | [driving/game_math.h](driving/game_math.h) |
| `0C1F6F80` |  |  | model texture context | [loading/course.h](loading/course.h) |
| `0C1F6FA0` | `replace_picture` |  | texture replace | [models/textures.h](models/textures.h) |
| `0C1F7100` |  |  | application entry query | [startup/program.h](startup/program.h) |
| `0C1F7420` | `make_codes` |  | texture control pack | [models/textures.h](models/textures.h) |
| `0C1F7E40` |  |  | render distance forward | [cars/viewer.h](cars/viewer.h) |
| `0C1F82E0` |  |  | file error color | [hardware/files.h](hardware/files.h) |
| `0C1F8320` |  |  | input snapshot copy | [startup/program.h](startup/program.h) |
| `0C1F8420` |  |  | model texture mode | [models/model_set.h](models/model_set.h) |
| `0C1F8CE0` |  |  | application state refresh | [startup/program.h](startup/program.h) |
| `0C1F8DC0` |  |  | read packed framebuffer | [LIBRARY.md](LIBRARY.md) |
| `0C1F8F80` |  |  | call | [startup/program.h](startup/program.h) |
| `0C1F9000` |  |  | call | [startup/program.h](startup/program.h) |
| `0C1F9500` | `arccosine_turns` |  | pair inverse cosine | [effects/reflection.cpp](effects/reflection.cpp) |
| `0C1F9640` |  |  | pair inverse sine | [driving/game_math.h](driving/game_math.h) |
| `0C1F9700` |  |  | ratio angle | [driving/game_math.h](driving/game_math.h) |
| `0C1F97C0` |  |  | direction angle | [driving/game_math.h](driving/game_math.h) |
| `0C1F98C0` |  |  | angle cosine | [camera/turns.h](camera/turns.h) |
| `0C1F9960` |  |  | name entry phase response | [driving/game_math.h](driving/game_math.h) |
| `0C1F9BC0` |  |  | reciprocal length | [scenery/leaves.cpp](scenery/leaves.cpp) |
| `0C1F9EA0` |  |  | random unit | [camera/camera.h](camera/camera.h) |
| `0C1F9FE0` |  |  | angle sine | [camera/turns.h](camera/turns.h) |
| `0C1FA0E0` |  |  | sine half angle | [driving/game_math.h](driving/game_math.h) |
| `0C1FA280` | `tangent_of_turns` |  | angle response | [models/matrices.h](models/matrices.h) |
| `0C1FB440` |  |  | model packet mode | [panels3d/showroom.h](panels3d/showroom.h) |
| `0C1FBC60` |  |  | application matrix rewind | [startup/program.h](startup/program.h) |
| `0C1FC2A0` |  |  | matrix look at | [models/matrices.h](models/matrices.h) |
| `0C1FD540` |  |  | projection build scalar | [models/matrices.h](models/matrices.h) |
| `0C1FE480` |  |  | project coordinates | [effects/sun.h](effects/sun.h) |
| `0C1FEB00` |  |  | input service is busy | [startup/program.h](startup/program.h) |
| `0C1FEB40` | `checksum` |  | input checksum | [cards/cabinet.h](cards/cabinet.h) |
| `0C1FF880` |  |  | input buffer prepare | [credits/credits.h](credits/credits.h) |
| `0C200A00` |  |  | media read port | [hardware/README.md](hardware/README.md) |
| `0C200A60` |  |  | media start transfer | [hardware/files.h](hardware/files.h) |
| `0C201120` | `restore` |  | card large read | [cards/cabinet.h](cards/cabinet.h) |
| `0C2014C0` |  |  | card small read | [cards/cabinet.h](cards/cabinet.h) |
| `0C2017C0` |  |  | platform publish | [credits/credits.h](credits/credits.h) |
| `0C201920` |  |  | io interface reset | [startup/program.h](startup/program.h) |
| `0C202140` |  |  | platform record address | [versus/link.h](versus/link.h) |
| `0C202360` |  |  | input buffer fill | [credits/credits.h](credits/credits.h) |
| `0C2029A0` |  |  | call | [startup/program.h](startup/program.h) |
| `0C202AE0` | `next_event` |  | application event pop | [credits/credits.h](credits/credits.h) |
| `0C202B20` | `ask_for` |  | continue credit refresh | [credits/credits.h](credits/credits.h) |
| `0C202B60` | `pay` |  | continue credit confirm | [credits/credits.h](credits/credits.h) |
| `0C203000` |  |  | card small read forward | [startup/program.h](startup/program.h) |
| `0C203060` |  |  | card configuration commit | [startup/program.h](startup/program.h) |
| `0C203100` |  |  | card small capacity forward | [startup/program.h](startup/program.h) |
| `0C2034E0` |  |  | constant | [LIBRARY.md](LIBRARY.md) |
| `0C2050A0` |  |  | input periodic | [startup/program.h](startup/program.h) |
| `0C205DA0` |  |  | view build angle record scalar | [attract/scenes.h](attract/scenes.h) |
| `0C211C80` |  |  | display output gate | [rules/race_flow.cpp](rules/race_flow.cpp) |
| `0C212960` |  |  | model transfer pending | [models/model_set.h](models/model_set.h) |
| `0C212AC0` |  |  | texture create | [models/textures.h](models/textures.h) |
| `0C212DC0` |  |  | texture record upload | [models/textures.h](models/textures.h) |
| `0C2131E0` |  |  | resource release | [models/textures.h](models/textures.h) |
| `0C2136A0` | `describe_texture` |  | texture layout initialize | [models/textures.h](models/textures.h) |
| `0C213C20` |  |  | texture measure | [models/textures.h](models/textures.h) |
| `0C21E3C0` |  |  | inflate end | [hardware/files.h](hardware/files.h) |
| `0C21E420` |  |  | inflate initialize | [hardware/files.h](hardware/files.h) |
| `0C21E580` |  |  | inflate | [hardware/files.h](hardware/files.h) |
| `0C220BE0` |  |  | sqrt error wrapper | [LIBRARY.md](LIBRARY.md) |
| `0C221E20` |  |  | runtime initializers | [LIBRARY.md](LIBRARY.md) |
| `0C222080` |  |  | runtime unwind | [LIBRARY.md](LIBRARY.md) |
| `0C2223B8` |  |  | format signed quotient | [LIBRARY.md](LIBRARY.md) |
| `0C2223E0` |  |  | unsigned quotient state | [LIBRARY.md](LIBRARY.md) |
| `0C222A00` |  |  | multiply real64 | [LIBRARY.md](LIBRARY.md) |
| `0C222D00` |  |  | divide real64 | [LIBRARY.md](LIBRARY.md) |
| `0C224000` |  |  | extend real32 | [LIBRARY.md](LIBRARY.md) |
| `0C226760` |  |  | cycle register slot | [LIBRARY.md](LIBRARY.md) |
| `0C22688C` |  |  | memcpy | [hardware/files.h](hardware/files.h) |
| `0C2281E0` |  |  | format forward | [LIBRARY.md](LIBRARY.md) |
