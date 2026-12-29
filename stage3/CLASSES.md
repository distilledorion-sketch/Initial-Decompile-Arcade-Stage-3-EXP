# The original's own classes

The compiler left the names of the program's C++ classes in it, for its own use. These are therefore **Sega's names, not ours**: 549 classes that have a table of methods. With them you can check what a routine belongs to before trusting a name
somebody has given it. The list is made by a small program (not included) from the program itself: each table of methods begins with a pointer to a small routine that knows the name of the class and of the classes it is built on.

- **Built on:** the classes it inherits from, most basic first. `LN2Base` (can stand in a list) is left out.
- **Table:** the address of the main table of methods. Entries of 8 bytes: correction, routine.
- **Own methods:** the ones that no class it is built on has, without those that do nothing. The first is usually the destructor.
- **Explained in:** files of this folder that name one of these methods. Empty means that no file mentions them by address, not that nothing is known.

The prefixes look like the marks of different programmers or groups (?): `A` for the frame of the program and the courses, `i` for cameras, flat pictures and menus, `kr`, `d3h_`, `d3t_`, `d3y_` for the three-dimensional menus, `KY_` for effects,
`H` for the Bunta Challenge, `D2S_` for menus of two cabinets, `amb` for the network, `Cha` for the text-only game.

## The parts of a play, and the outermost program

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `A2DView` | `LView` | `0C3835BC` | `0C22B5C0` `0C05B580` `0C05B660` | [display/README.md](display/README.md), [display/race_picture.h](display/race_picture.h) |
| `AAdvertise` | `ASysSeq` | `0C380DB4` | `0C02E6A0` `0C02E6E0` `0C02E720` `0C02E760` `0C02E7A0` `0C02E7E0` `0C02C7E0` and 4 more | [sequence/STARTS.md](sequence/STARTS.md), [attract/README.md](attract/README.md) |
| `AAdvRanking` | `AAdvSubSeq` | `0C380ECC` | `0C02EA20` `0C02EA60` `0C02F1C0` `0C02F7A0` | [time_attack/ranking_screens.h](time_attack/ranking_screens.h) |
| `AAdvSubSeq` | `ASysSeq` | `0C380CFC` | `0C02E500` `0C02E520` `0C02E540` `0C02E440` `0C02E880` | [leftovers/README.md](leftovers/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `AAdvWait` | `AAdvSubSeq` | `0C380F9C` | `0C030220` `0C02FC40` `0C02FC80` `0C030040` `0C030140` | [sequence/STARTS.md](sequence/STARTS.md), [sequence/session.h](sequence/session.h) |
| `AApplication` | `ambNetworkIF`, `LApplication` | `0C381054` | `0C0305E0` `0C030620` `0C030660` `0C0306A0` `0C0306E0` `0C030720` `0C030520` and 1 more | [sequence/README.md](sequence/README.md), [hardware/README.md](hardware/README.md) |
| `AAwaiting` | `AGameSubSeq` | `0C381104` | `0C031200` `0C0308E0` `0C030920` `0C030E80` `0C031100` | [sequence/README.md](sequence/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `ABackView` | `LView` | `0C383634` | `0C22B520` `0C05B4C0` `0C05B520` | [display/README.md](display/README.md), [display/race_picture.h](display/race_picture.h) |
| `ACar` | `ALightIF`, `Updatable`, `GACar` | `0C38120C` | `0C0354E0` `0C035540` `0C034840` `0C034C20` `0C034EE0` `0C0346A0` `0C035500` and 1 more | [cars/README.md](cars/README.md), [cars/car_drawn.h](cars/car_drawn.h) |
| `ACardClean` | `AAdvSubSeq` | `0C3812DC` | `0C035720` `0C035760` `0C0357A0` `0C035940` | [hardware/README.md](hardware/README.md), [attract/card_cleaning.h](attract/card_cleaning.h) |
| `ACarViewer` | `LSeqNode` | `0C381354` | `0C036D40` `0C036DE0` `0C037220` `0C037720` | [cars/ASSEMBLY.md](cars/ASSEMBLY.md), [cars/README.md](cars/README.md) |
| `ACaution` | `AAdvSubSeq` | `0C3813C4` | `0C0398A0` `0C0398E0` `0C039BC0` `0C039D40` | [attract/demo.h](attract/demo.h) |
| `ACheckLdBG_IF` |  | `0C382FA4` | `0C2223A0` |  |
| `AContinueEC` | `AGameSubSeq`, `ATimeAttackSub` | `0C38B99C` | `0C16AF20` `0C16AF60` `0C16AFA0` `0C16B620` | [devtools/conditions.h](devtools/conditions.h), [credits/README.md](credits/README.md) |
| `ACountDown` | `LEvent`, `AEvent` | `0C38371C` | `0C05AE00` `0C05AE20` | [rules/finish.h](rules/finish.h) |
| `ACounter` |  | `0C38143C` | `0C039F00` |  |
| `ACrows` | `ACheckLdBG_IF` | `0C3821EC` | `0C042620` `0C0422E0` |  |
| `ACrsFactory` |  | `0C382204` | `0C0426C0` |  |
| `ADemo` | `AAdvSubSeq` | `0C382314` | `0C044860` `0C044B40` `0C045440` `0C045800` `0C0459C0` `0C0460E0` | [loading/README.md](loading/README.md) |
| `ADifferent` | `LEvent`, `AEvent` | `0C3836DC` | `0C05B320` `0C05B340` | [rules/events.h](rules/events.h) |
| `ADrivePath` | `ACheckLdBG_IF` | `0C3823A4` | `0C047520` `0C046EE0` | [loading/course.h](loading/course.h) |
| `AEjectCard` |  | `0C3823BC` | `0C047DA0` |  |
| `AEnvFake` |  | `0C3823D4` | `0C0486A0` |  |
| `AEnvMgr` | `ACheckLdBG_IF` | `0C3823EC` | `0C049980` `0C049640` | [loading/README.md](loading/README.md) |
| `AEvent` | `LEvent` | `0C38373C` | `0C22B300` | [leftovers/README.md](leftovers/README.md) |
| `AFader` |  | `0C38240C` | `0C04BD60` |  |
| `AFileISO9660` | `LN2Cell` | `0C382454` | `0C04C1A0` |  |
| `AFileLoader` | `LN2Cell` | `0C38246C` | `0C04D8A0` |  |
| `AFileSystem` |  | `0C38243C` | `0C04C4A0` | [hardware/README.md](hardware/README.md) |
| `AFirstSync` | `AAdvSubSeq` | `0C3824C4` | `0C04EA80` `0C04EAC0` `0C04EC00` `0C04F000` | [versus/cable.h](versus/cable.h) |
| `AGame` | `ASysSeq` | `0C38257C` | `0C04FB00` `0C04FB40` `0C04FB80` `0C04FBC0` `0C04FC00` `0C04FC40` `0C04F740` and 3 more | [sequence/STARTS.md](sequence/STARTS.md), [startup/README.md](startup/README.md) |
| `AGameMain` | `ASysSeq` | `0C3826CC` | `0C0514A0` `0C0514E0` `0C051520` `0C051560` `0C0515A0` `0C0515E0` `0C050B00` and 3 more | [sequence/STARTS.md](sequence/STARTS.md), [sequence/race_part.h](sequence/race_part.h) |
| `AGameSubSeq` | `ASysSeq` | `0C382624` | `0C051420` `0C051440` `0C051460` `0C051480` `0C0513C0` | [sequence/README.md](sequence/README.md) |
| `AHosting` | `AGameSubSeq` | `0C382774` | `0C051860` `0C0517C0` `0C051800` `0C051820` `0C051840` | [versus/README.md](versus/README.md) |
| `AInit` | `ASysSeq` | `0C38281C` | `0C051BC0` `0C051C20` `0C051C60` `0C051CC0` |  |
| `AiRivalScene` | `ASysSeq`, `AVisitSub` | `0C3828C4` | `0C052240` `0C051CE0` `0C051EE0` `0C051F80` | [devtools/README.md](devtools/README.md), [devtools/test_screens.h](devtools/test_screens.h) |
| `AiSelMain01` | `AiSelSeqCover` | `0C383E74` | `0C22C020` `0C22C0C0` |  |
| `AiSelMain0102` | `AiSelSeqCover` | `0C383DC4` | `0C22C1E0` `0C22C280` |  |
| `AiSelSeqCover` | `AGameSubSeq` | `0C382A14` | `0C22A4E0` `0C0522A0` `0C052300` `0C052360` `0C2223A0` | [leftovers/small_methods.h](leftovers/small_methods.h) |
| `AiSelVsMain` | `AiSelSeqCover` | `0C382DFC` | `0C22AB20` `0C22ABC0` |  |
| `AiSprPol` | `LN2Cell`, `ATexCorrector`, `iSprPol` | `0C382AEC` | `0C052E40` `0C052FA0` `0C052F00` | [panels/README.md](panels/README.md) |
| `AiSprSpr` | `LN2Cell`, `ATexCorrector`, `iSprSpr` | `0C382B84` | `0C052880` `0C0529C0` | [devtools/README.md](devtools/README.md), [panels/README.md](panels/README.md) |
| `ALight` | `LN2Cell` | `0C382CC4` | `0C053CE0` `0C2223A0` |  |
| `ALightIF` |  | `0C381264` | `0C2223A0` |  |
| `ALightManager` |  | `0C382CFC` | `0C053420` |  |
| `ALightManagerArray` |  | `0C382CE4` | `0C053840` |  |
| `ALinkSeq` | `AGameSubSeq` | `0C382D54` | `0C055BA0` `0C055BE0` `0C055C20` `0C055C60` `0C055CA0` `0C055CE0` `0C0558E0` and 3 more | [sequence/STARTS.md](sequence/STARTS.md), [sequence/race_part.h](sequence/race_part.h) |
| `ALoadIF` |  | `0C3849D4` | `0C2223A0` |  |
| `ALoadTACrs` | `AGameSubSeq`, `ATimeAttackSub` | `0C3848AC` | `0C07C060` `0C07C0A0` `0C07C2E0` `0C07C540` | [loading/README.md](loading/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `AMenuWindow` |  | `0C382E6C` | `0C0560C0` |  |
| `AMiddleSeq` | `ambNetworkIF`, `LSeqNode`, `ANetworkNode`, `LSeqList` | `0C382EF4` | `0C057100` `0C057140` `0C057160` `0C057180` `0C0571A0` `0C0571C0` `0C0569C0` and 3 more | [sequence/README.md](sequence/README.md), [startup/README.md](startup/README.md) |
| `AModel` | `ACheckLdBG_IF`, `LN2Cell`, `ATexCorrector`, `AObjTag` | `0C382F74` | `0C058D20` `0C058360` `0C058F40` `0C0584A0` `0C058740` `0C058860` | [models/model_set.h](models/model_set.h), [cars/ready.h](cars/ready.h) |
| `ANameEntry` | `AGameSubSeq`, `ATimeAttackSub` | `0C382FFC` | `0C059200` `0C059240` `0C059BA0` `0C059C00` | [sequence/STARTS.md](sequence/STARTS.md) |
| `ANetSync` |  | `0C38310C` | `0C05A1E0` |  |
| `ANetworkNode` | `ambNetworkIF`, `LSeqNode` | `0C380E5C` | `0C2223A0` `0C228E40` |  |
| `AObjTag` |  | `0C383124` | `0C05A860` |  |
| `AParallelLight` | `LN2Cell`, `ALight` | `0C382C8C` | `0C054320` `0C054380` | [scenery/README.md](scenery/README.md), [scenery/lamps.h](scenery/lamps.h) |
| `APathArea` | `CAArea` | `0C383154` | `0C05ABA0` |  |
| `APointLight` | `LN2Cell`, `ALight` | `0C382C54` | `0C054920` `0C054980` | [scenery/README.md](scenery/README.md), [scenery/lamps.h](scenery/lamps.h) |
| `ARace` | `ASysSeq` | `0C3831C4` | `0C05F900` `0C05FAE0` `0C05FDC0` `0C0600E0` | [loading/README.md](loading/README.md), [rules/race_flow.h](rules/race_flow.h) |
| `ARaceCountdown` | `ASysSeq` | `0C383464` | `0C06B320` `0C05BBE0` `0C05BE00` `0C05BEC0` | [effects/README.md](effects/README.md), [loading/README.md](loading/README.md) |
| `ARaceEffect` | `ASysSeq` | `0C38326C` | `0C06BAE0` `0C05D120` `0C05D180` `0C05D200` | [display/README.md](display/README.md), [rules/race_flow.h](rules/race_flow.h) |
| `ARaceFinish` | `ASysSeq` | `0C383314` | `0C06B7E0` `0C05C280` `0C05C4A0` `0C05CC60` | [rules/race_flow.h](rules/race_flow.h), [loading/race.h](loading/race.h) |
| `ARaceMain` | `ASysSeq` | `0C3833BC` | `0C06B580` `0C05BEE0` `0C05C040` `0C05C260` | [loading/race.h](loading/race.h), [rules/lights.h](rules/lights.h) |
| `ARaceResultCatchIF` |  | `0C3849BC` | `0C2223A0` |  |
| `ARaceStandby` | `ASysSeq` | `0C38350C` | `0C06B0A0` `0C05B680` `0C05B760` `0C05BBC0` | [rules/race_flow.h](rules/race_flow.h), [versus/link.h](versus/link.h) |
| `ARamModel` | `ACheckLdBG_IF` | `0C38378C` | `0C06C9C0` `0C06C0C0` `0C06C120` `0C06C280` `0C06C8A0` | [models/README.md](models/README.md), [models/model_file.h](models/model_file.h) |
| `ARanking` |  | `0C3837BC` | `0C06D2E0` | [panels/rankings.h](panels/rankings.h) |
| `ARelay` | `AAdvSubSeq`, `iADemo` | `0C3838A4` | `0C22B940` `0C06E1A0` `0C06EC00` `0C06EDA0` `0C06EFC0` `0C06F520` `0C06EF20` | [attract/relay.h](attract/relay.h), [attract/SHOW.md](attract/SHOW.md) |
| `AReplay` | `AAdvSubSeq` | `0C38225C` | `0C046900` `0C046980` `0C046B40` `0C046BC0` `0C046CC0` `0C046CE0` | [attract/README.md](attract/README.md) |
| `AResultBase` |  | `0C38390C` | `0C06F9C0` `0C2223A0` |  |
| `ARivalRace` | `ARaceResultCatchIF`, `ALoadIF`, `ASysSeq`, `AVisitSub` | `0C385E4C` | `0C090AC0` `0C090A80` `0C090760` `0C090960` `0C0909A0` `0C090A00` | [sequence/race_part.h](sequence/race_part.h) |
| `ARoadPath` |  | `0C383944` | `0C071CA0` |  |
| `ARossoLogo` | `AAdvSubSeq` | `0C38399C` | `0C073620` `0C073660` `0C073960` `0C073B00` `0C073BC0` `0C073D60` | [attract/demo.h](attract/demo.h) |
| `ASegaLogo` | `AAdvSubSeq` | `0C383A54` | `0C073F20` `0C0743A0` `0C0746E0` `0C0748E0` | [attract/demo.h](attract/demo.h) |
| `ASelect` | `ASysSeq` | `0C383B0C` | `0C0758A0` `0C075920` `0C075940` `0C0759A0` | [sequence/STARTS.md](sequence/STARTS.md) |
| `ASelectTACrs` | `AGameSubSeq`, `ATimeAttackSub` | `0C384954` | `0C07B7A0` `0C07B7E0` `0C07BD60` `0C07BDC0` | [sequence/STARTS.md](sequence/STARTS.md) |
| `AShell` |  | `0C382424` | `0C04CEC0` |  |
| `ASingleSeq` | `AGameSubSeq` | `0C383D1C` | `0C076C20` `0C076C60` `0C076CA0` `0C076CE0` `0C076D20` `0C076D60` `0C076940` and 3 more | [sequence/STARTS.md](sequence/STARTS.md), [sequence/race_part.h](sequence/race_part.h) |
| `ASpotLight` | `LN2Cell`, `ALight`, `APointLight` | `0C382C1C` | `0C054F20` `0C054F80` | [scenery/README.md](scenery/README.md), [scenery/lamps.h](scenery/lamps.h) |
| `ASprite` | `LN2Cell`, `ATexCorrector` | `0C383EFC` | `0C077180` `0C077420` |  |
| `ASsnClose` | `ASysSeq` | `0C383F5C` | `0C077800` `0C077860` `0C077880` `0C0778C0` | [sequence/session.h](sequence/session.h) |
| `ASysSeq` | `ambNetworkIF`, `LSeqNode`, `ANetworkNode` | `0C383C74` | `0C075DE0` `0C075E00` `0C075E20` `0C075E40` `0C075E60` `0C075E80` `0C075C40` and 7 more | [sequence/README.md](sequence/README.md), [leftovers/README.md](leftovers/README.md) |
| `ATenjijo` |  | `0C383FC4` | `0C0785A0` |  |
| `ATestMenu` | `CAObserver`, `LSeqNode` | `0C383FF4` | `0C079100` `0C078EA0` `0C078F00` `0C078F40` `0C079060` | [devtools/window_menu.h](devtools/window_menu.h), [devtools/README.md](devtools/README.md) |
| `ATexCorrector` | `LN2Cell` | `0C382BE4` | `0C22A5C0` `0C2223A0` |  |
| `ATimeExtension` | `LEvent`, `AEvent` | `0C3836FC` | `0C05B0C0` `0C05B0E0` | [rules/events.h](rules/events.h) |
| `ATitle1` | `AAdvSubSeq` | `0C384A2C` | `0C082FC0` `0C083000` `0C083340` `0C083680` | [attract/first_screens.h](attract/first_screens.h) |
| `ATitleMain` | `AAdvSubSeq` | `0C384AE4` | `0C0838A0` `0C0838E0` `0C083DC0` `0C083EA0` | [attract/demo.h](attract/demo.h) |
| `ATreePath` |  | `0C384B5C` | `0C084280` `0C0850E0` `0C0842E0` `0C084320` | [scenery/README.md](scenery/README.md), [scenery/trees.h](scenery/trees.h) |
| `AUserSeq` | `LSeqList`, `ambNetworkIF`, `LSeqNode`, `ANetworkNode` | `0C384C14` | `0C087800` `0C087BE0` `0C087C00` `0C087C20` `0C087C40` `0C087C60` `0C087C80` and 3 more | [leftovers/README.md](leftovers/README.md), [devtools/README.md](devtools/README.md) |
| `AView` | `LView` | `0C3836AC` | `0C22B480` `0C05B3E0` `0C05B4A0` | [display/README.md](display/README.md), [display/race_picture.h](display/race_picture.h) |
| `AWarningSeq` | `AAdvSubSeq` | `0C3860EC` | `0C095D00` `0C095D40` `0C095D80` `0C095E60` | [attract/first_screens.h](attract/first_screens.h) |
| `HSelectBuntaCrs` | `AGameSubSeq`, `HBuntaSub` | `0C38D0DC` | `0C1863C0` `0C186400` `0C186620` `0C186680` | [panels3d/README.md](panels3d/README.md) |
| `HSSNCloseBunta` | `AGameSubSeq`, `HBuntaSub` | `0C38CEB4` | `0C187920` `0C187960` `0C1879C0` `0C187A20` | [hardware/README.md](hardware/README.md) |

## Courses

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `ACourse` | `ACheckLdBG_IF`, `AObjPutIF`, `ALightIF` | `0C381644` | `0C03D4A0` `0C03D320` `0C03D340` `0C03A260` `0C03A2C0` `0C03A2E0` `0C03A320` and 8 more | [scenery/README.md](scenery/README.md), [hardware/README.md](hardware/README.md) |
| `ACourse3` | `ACourse` | `0C38DBC4` | `0C19AF20` `0C19AFA0` `0C19B060` `0C19B0C0` `0C19B1E0` `0C19B240` | [cars/README.md](cars/README.md), [hardware/README.md](hardware/README.md) |
| `ACourse_DF` | `ACourseL` | `0C381C2C` | `0C03EF60` |  |
| `ACourse_DF2` | `ACourseL` | `0C381D04` | `0C03F2E0` |  |
| `ACourse_DF2_21` | `ACourseL21` | `0C38DD74` | `0C19E2C0` `0C19E3C0` `0C19E480` `0C19E780` `0C19E8E0` `0C19EA20` `0C19E9A0` and 1 more | [scenery/README.md](scenery/README.md) |
| `ACourse_DF_21` | `ACourseL21` | `0C38DC9C` | `0C19D6A0` `0C19D7A0` `0C19D860` `0C19DB20` `0C19DC80` `0C19DD40` `0C19DD80` | [scenery/README.md](scenery/README.md) |
| `ACourse_DFA` | `ACourseL` | `0C381DDC` | `0C03FB60` `0C03FC40` `0C03FCE0` `0C03FDE0` `0C03FEA0` `0C03F620` `0C03FA80` and 4 more | [scenery/README.md](scenery/README.md), [attract/SHOW.md](attract/SHOW.md) |
| `ACourse_EZ` | `ACourseM` | `0C38171C` | `0C03DBA0` `0C03DA80` |  |
| `ACourse_EZ2` | `ACourseM` | `0C3817F4` | `0C03DE20` |  |
| `ACourse_EZ2_21` | `ACourseM21` | `0C38DF24` | `0C19F700` `0C19F7A0` `0C19FAC0` `0C19FC60` `0C19FDC0` `0C19FD40` `0C19FD80` |  |
| `ACourse_EZ_21` | `ACourseM21` | `0C38DE4C` | `0C19F400` `0C19EDE0` `0C19F3C0` `0C19EEC0` `0C19F180` `0C19F2E0` `0C19F440` and 1 more | [scenery/README.md](scenery/README.md) |
| `ACourse_HD` | `ACourseL` | `0C381A7C` | `0C03E860` |  |
| `ACourse_HD2` | `ACourseL` | `0C381B54` | `0C03EBE0` |  |
| `ACourse_HD21` | `ACourseL21` | `0C38DFFC` | `0C1A02C0` `0C1A03C0` `0C1A0480` `0C1A08A0` `0C1A09A0` `0C1A0A00` `0C1A0A40` | [scenery/README.md](scenery/README.md) |
| `ACourse_HD2_21` | `ACourseL21` | `0C38E0D4` | `0C1A1040` `0C1A1140` `0C1A1200` `0C1A1660` `0C1A17C0` `0C1A18A0` `0C1A1820` and 1 more | [scenery/README.md](scenery/README.md) |
| `ACourse_NM` | `ACourseM` | `0C3818CC` | `0C03E180` |  |
| `ACourse_NM2` | `ACourseM` | `0C3819A4` | `0C03E480` |  |
| `ACourse_NM2_3` | `ACourseM21` | `0C38E284` | `0C1A23C0` `0C1A2480` `0C1A2820` `0C1A2A00` `0C1A2B60` `0C1A2AE0` `0C1A2B20` |  |
| `ACourse_NM_3` | `ACourseM21` | `0C38E1AC` | `0C1A20C0` `0C1A1B20` `0C1A20A0` `0C1A1BC0` `0C1A1E40` `0C1A1FC0` `0C1A20E0` and 1 more | [hardware/README.md](hardware/README.md) |
| `ACourse_SY2_3` | `ACourseL21` | `0C38E434` | `0C1A3C40` `0C1A3D40` `0C1A3E00` `0C1A4100` `0C1A4260` `0C1A43A0` `0C1A43C0` and 2 more | [scenery/README.md](scenery/README.md), [hardware/README.md](hardware/README.md) |
| `ACourse_SY_3` | `ACourseL21` | `0C38E35C` | `0C1A3080` `0C1A3180` `0C1A3240` `0C1A3480` `0C1A35A0` `0C1A36C0` `0C1A3640` and 1 more | [hardware/README.md](hardware/README.md), [scenery/README.md](scenery/README.md) |
| `ACourse_TU2_3` | `ACourseL21` | `0C38E794` | `0C1A7360` `0C1A7480` `0C1A75E0` `0C1A7960` `0C1A7B20` `0C1A7BC0` `0C1A7C00` | [scenery/README.md](scenery/README.md), [cars/street_lights.h](cars/street_lights.h) |
| `ACourse_TU_3` | `ACourseL21` | `0C38E6BC` | `0C1A66A0` `0C1A67C0` `0C1A6880` `0C1A6BA0` `0C1A6D20` `0C1A6DC0` `0C1A6E00` | [scenery/README.md](scenery/README.md) |
| `ACourse_UH` | `ACourseL` | `0C381EB4` | `0C040280` |  |
| `ACourse_UH2` | `ACourseL` | `0C381F8C` | `0C040600` |  |
| `ACourse_UH2_21` | `ACourseL21` | `0C38E5E4` | `0C1A58C0` `0C1A59E0` `0C1A5AA0` `0C1A5EC0` `0C1A6020` `0C1A5580` `0C1A6160` and 2 more | [scenery/README.md](scenery/README.md), [cars/street_lights.h](cars/street_lights.h) |
| `ACourse_UH_21` | `ACourseL21` | `0C38E50C` | `0C1A4960` `0C1A4A60` `0C1A4B20` `0C1A4E40` `0C1A4F60` `0C1A5020` `0C1A5060` | [scenery/README.md](scenery/README.md) |
| `ACourse_UHA` | `ACourseL` | `0C382064` | `0C040980` |  |
| `ACourse_VH` | `ACourseL` | `0C38213C` | `0C041640` `0C041700` `0C041980` `0C041AE0` `0C040D60` `0C041320` `0C041560` and 3 more | [scenery/README.md](scenery/README.md), [leftovers/small_methods.h](leftovers/small_methods.h) |
| `ACourse_VH_3` | `ACourseL21` | `0C38E86C` | `0C1A8400` `0C1A8500` `0C1A85A0` `0C1A8840` `0C1A8980` `0C1A8100` `0C1A8A80` and 3 more | [leftovers/README.md](leftovers/README.md), [scenery/README.md](scenery/README.md) |
| `ACourseL` | `ACourse` | `0C381494` | `0C03BE80` `0C03D740` `0C03D7E0` `0C03D6E0` `0C03B720` | [scenery/README.md](scenery/README.md), [loading/course.h](loading/course.h) |
| `ACourseL21` | `ACourse`, `ACourse3` | `0C38DA14` | `0C19C660` `0C19D000` `0C19D0C0` `0C19CFA0` `0C19BEE0` | [scenery/README.md](scenery/README.md), [loading/README.md](loading/README.md) |
| `ACourseM` | `ACourse` | `0C38156C` | `0C03B120` `0C03D600` `0C03D680` `0C03D5C0` `0C03ADA0` | [loading/README.md](loading/README.md), [loading/course.h](loading/course.h) |
| `ACourseM21` | `ACourse`, `ACourse3` | `0C38DAEC` | `0C19B8C0` `0C19CEC0` `0C19CF40` `0C19CE80` `0C19B540` | [scenery/README.md](scenery/README.md), [loading/course.h](loading/course.h) |
| `CAArea` |  | `0C38316C` | `0C22B1C0` |  |
| `CACourse` |  | `0C3861D4` | `0C22DEA0` `0C2223A0` |  |
| `CAdvCamMgr` | `CCamMgr` | `0C386DDC` | `0C0AD3A0` `0C0ADAC0` `0C0ADCE0` `0C0AD400` `0C0AD480` `0C0AD7C0` `0C0AD620` and 2 more | [devtools/camera_shots.h](devtools/camera_shots.h), [devtools/README.md](devtools/README.md) |
| `CAIniDCourse` | `ACheckLdBG_IF`, `CACourse` | `0C386194` | `0C09A300` `0C0960E0` `0C096200` `0C099360` `0C09AF60` `0C099460` `0C099540` | [rules/course_path.h](rules/course_path.h), [scenery/README.md](scenery/README.md) |
| `CAIniDPath` | `ACheckLdBG_IF`, `CAPath` | `0C386244` | `0C09B580` `0C09B4C0` |  |
| `CAMatrix` |  | `0C380B8C` | `0C2289A0` `0C228A60` `0C228AA0` |  |
| `CAMenu` | `CAMenuNode` | `0C380BB4` | `0C0256A0` `0C025420` | [leftovers/README.md](leftovers/README.md) |
| `CAMenuLeaf` | `CAMenuNode` | `0C380BD4` | `0C228D00` `0C228C80` | [leftovers/README.md](leftovers/README.md) |
| `CAMenuNode` |  | `0C380BF4` | `0C2223A0` `0C025040` |  |
| `CAPath` |  | `0C38625C` | `0C22DFA0` |  |
| `CAPathPos` |  | `0C38124C` | `0C2294E0` |  |
| `CAQuaternion` |  | `0C380B74` | `0C228B00` |  |
| `CARecord` |  | `0C38375C` | `0C22B2A0` |  |
| `CATestMenuLeaf` | `CAMenuNode`, `CAMenuLeaf` | `0C384C44` | `0C22CDC0` |  |
| `CAVector` |  | `0C380F44` | `0C229080` |  |
| `d21_crscmnext` |  | `0C38E934` | `0C1ACC00` |  |
| `d21_snowMgr` | `LN2Cell`, `KY_Base` | `0C38E94C` | `0C1ADA00` `0C1ADB00` `0C1ADFE0` `0C1ADA40` | [scenery/README.md](scenery/README.md), [scenery/rain_and_snow.h](scenery/rain_and_snow.h) |

## Story ("Visit")

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `AVisit` | `AGameSubSeq` | `0C38540C` | `0C08E180` `0C08E1C0` `0C08E400` `0C08E900` | [sequence/session.h](sequence/session.h), [sequence/STARTS.md](sequence/STARTS.md) |
| `AVisitActionSelect` | `ASysSeq`, `AVisitSub` | `0C385754` | `0C094580` `0C0945E0` `0C094600` `0C094720` | [story/first_draft.h](story/first_draft.h) |
| `AVisitBuyCard` | `ASysSeq`, `AVisitSub` | `0C385604` | `0C094F00` `0C094F60` `0C094F80` `0C095000` | [story/first_draft.h](story/first_draft.h) |
| `AVisitConquestPass` | `ASysSeq`, `AVisitSub` | `0C385A9C` | `0C0929A0` `0C092A00` `0C092A20` `0C092AA0` | [story/first_draft.h](story/first_draft.h) |
| `AVisitContinue` | `ASysSeq`, `AVisitSub` | `0C3859F4` | `0C092E00` `0C092E60` `0C092E80` `0C092FA0` | [credits/README.md](credits/README.md), [story/first_draft.h](story/first_draft.h) |
| `AVisitCourseLoading` | `ASysSeq`, `AVisitSub` | `0C385EF4` | `0C08FD80` `0C08FE00` `0C090040` `0C090300` | [loading/README.md](loading/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `AVisitEjectCard` | `ASysSeq`, `AVisitSub` | `0C38555C` | `0C095B60` `0C095020` `0C095180` `0C0951C0` | [sequence/STARTS.md](sequence/STARTS.md) |
| `AVisitEnding` | `ASysSeq`, `AVisitSub` | `0C3856AC` | `0C094A80` `0C094AE0` `0C094B00` `0C094B80` | [story/first_draft.h](story/first_draft.h) |
| `AVisitGameOver` | `ASysSeq`, `AVisitSub` | `0C3854B4` | `0C095580` `0C0955E0` `0C095780` `0C095820` | [sequence/STARTS.md](sequence/STARTS.md), [credits/credits.h](credits/credits.h) |
| `AVisitResult` | `AResultBase`, `ASysSeq`, `AVisitSub` | `0C385CCC` | `0C0913E0` `0C0958E0` `0C095900` `0C091460` `0C0915C0` `0C095880` `0C0958A0` and 1 more | [story/rivals.h](story/rivals.h) |
| `AVisitRivalAppear` | `ASysSeq`, `AVisitSub` | `0C385F9C` | `0C08F540` `0C08F5A0` `0C08F780` `0C08F8C0` | [story/first_draft.h](story/first_draft.h) |
| `AVisitRivalChallenge1` | `ASysSeq`, `AVisitSub` | `0C38594C` | `0C093300` `0C093360` `0C093380` `0C093400` | [story/first_draft.h](story/first_draft.h) |
| `AVisitRivalChallenge2` | `ASysSeq`, `AVisitSub` | `0C3858A4` | `0C093780` `0C0937E0` `0C0939C0` `0C093AC0` | [story/first_draft.h](story/first_draft.h) |
| `AVisitRivalChallenge3` | `ASysSeq`, `AVisitSub` | `0C3857FC` | `0C093E80` `0C093EE0` `0C0940C0` `0C0941E0` | [story/first_draft.h](story/first_draft.h) |
| `AVisitRivalLost` | `ASysSeq`, `AVisitSub` | `0C385B44` | `0C0922A0` `0C092300` `0C092520` `0C092600` | [story/SCREENS.md](story/SCREENS.md) |
| `AVisitRivalWon` | `ASysSeq`, `AVisitSub` | `0C385BEC` | `0C091BA0` `0C091C00` `0C091E20` `0C091EE0` | [story/SCREENS.md](story/SCREENS.md) |
| `AVisitSelect` | `ASysSeq`, `AVisitSub` | `0C386044` | `0C08EF00` `0C08EF60` `0C08F100` `0C08F160` | [sequence/STARTS.md](sequence/STARTS.md) |
| `AVisitSSNClose` | `ASysSeq`, `AVisitSub` | `0C385D74` | `0C090E60` `0C090EC0` `0C090EE0` `0C090F40` | [hardware/README.md](hardware/README.md) |
| `AVisitSub` | `ASysSeq` | `0C38296C` | `0C22A480` |  |

## Time attack

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `ACheckTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C384684` | `0C07E260` `0C07E2A0` `0C07E300` `0C07E500` | [sequence/STARTS.md](sequence/STARTS.md), [time_attack/time_attack.h](time_attack/time_attack.h) |
| `AContinueTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C384304` | `0C07FD60` `0C07FDA0` `0C081060` `0C081620` | [sequence/STARTS.md](sequence/STARTS.md), [credits/credits.h](credits/credits.h) |
| `AEjectCardTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C38425C` | `0C082E20` `0C0818A0` `0C081A60` `0C081AA0` | [leftovers/README.md](leftovers/README.md) |
| `AGameOverTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C3841B4` | `0C081D20` `0C081D60` `0C081F40` `0C081FE0` | [sequence/STARTS.md](sequence/STARTS.md), [credits/credits.h](credits/credits.h) |
| `APasswordTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C3843AC` | `0C07F820` `0C07F860` `0C07FA40` `0C07FAC0` | [sequence/STARTS.md](sequence/STARTS.md), [time_attack/opening.h](time_attack/opening.h) |
| `ARaceTA` | `ARaceResultCatchIF`, `ALoadIF`, `AGameSubSeq`, `ATimeAttackSub` | `0C384804` | `0C07CC60` `0C07CC20` `0C07C840` `0C07CA40` `0C07CB00` `0C07CB60` | [sequence/race_part.h](sequence/race_part.h), [time_attack/time_attack.h](time_attack/time_attack.h) |
| `ARankinTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C384454` | `0C07EDC0` `0C07EE00` `0C07F340` `0C07F520` | [sequence/STARTS.md](sequence/STARTS.md), [time_attack/opening.h](time_attack/opening.h) |
| `ARegistTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C3845DC` | `0C07E740` `0C07E780` `0C07E7E0` `0C07EB80` | [sequence/STARTS.md](sequence/STARTS.md), [time_attack/time_attack.h](time_attack/time_attack.h) |
| `AResultExTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C38410C` | `0C082280` `0C0822C0` `0C0829E0` `0C082BA0` | [time_attack/opening.h](time_attack/opening.h) |
| `AResultTA` | `AGameSubSeq`, `ATimeAttackSub`, `AResultBase` | `0C384564` | `0C07D540` `0C07D5C0` `0C07D960` `0C07DB20` `0C082CE0` `0C082D00` `0C07DBA0` and 1 more | [time_attack/time_attack.h](time_attack/time_attack.h), [sequence/STARTS.md](sequence/STARTS.md) |
| `ASSNCloseTA` | `AGameSubSeq`, `ATimeAttackSub` | `0C38472C` | `0C07D0A0` `0C07D0E0` `0C07D140` `0C07D1A0` | [leftovers/README.md](leftovers/README.md), [hardware/README.md](hardware/README.md) |
| `ATimeAttack` | `AGameSubSeq` | `0C384064` | `0C07B540` `0C07B580` `0C07A940` `0C07A9C0` `0C07AB60` `0C07B020` | [sequence/STARTS.md](sequence/STARTS.md), [sequence/race_part.h](sequence/race_part.h) |
| `ATimeAttackSub` | `AGameSubSeq` | `0C3830A4` | `0C22AF80` `0C22AFC0` `0C22B020` | [leftovers/README.md](leftovers/README.md) |
| `HBuntaSelCrs` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38CA04` | `0C183C20` `0C1846E0` `0C183CE0` `0C184240` `0C184780` | [panels3d/README.md](panels3d/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `HLoadBuntaCrs` | `AGameSubSeq`, `HBuntaSub` | `0C38D034` | `0C186980` `0C1869C0` `0C186C00` `0C186E60` | [loading/README.md](loading/README.md), [panels3d/README.md](panels3d/README.md) |
| `iSelCrs` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C388F9C` | `0C114A20` `0C115160` `0C114B20` `0C114EE0` `0C1152C0` | [panels3d/README.md](panels3d/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelOptCrs` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C389CFC` | `0C129BC0` `0C12BC60` `0C12BA00` `0C129CC0` `0C12AD80` `0C12BC80` | [panels/README.md](panels/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelTACrs` | `iSelVsCrs` | `0C38A2FC` | `0C135280` `0C135300` `0C135620` `0C135880` `0C1356C0` `0C135560` `0C1355C0` and 2 more | [hardware/README.md](hardware/README.md), [panels3d/README.md](panels3d/README.md) |
| `iSelVsCrs` | `AGameSubSeq`, `iSelCmn` | `0C38A60C` | `0C137500` `0C1375E0` `0C138540` `0C138C80` `0C138AE0` `0C137C40` `0C137DA0` and 2 more | [hardware/README.md](hardware/README.md), [panels3d/README.md](panels3d/README.md) |

## Two cabinets

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `ambGuestState` |  | `0C38B57C` | `0C164840` `0C2223A0` `0C162EE0` `0C164860` `0C164880` | [hardware/README.md](hardware/README.md) |
| `ambHostState` |  | `0C38B7CC` | `0C1643C0` `0C1643E0` `0C162380` `0C164400` `0C2223A0` `0C1623C0` `0C164420` and 1 more | [versus/session.h](versus/session.h) |
| `ambNetworkIFDefault` | `ambNetworkIF` | `0C38B3C4` | `0C236DA0` `0C236DC0` `0C236DE0` `0C236E00` `0C236E20` `0C236E40` |  |
| `ambNetworkState` |  | `0C38B454` | `0C2223A0` `0C161D00` | [hardware/README.md](hardware/README.md) |
| `ambnsDisabled` | `ambNetworkState` | `0C38B42C` | `0C161DC0` `0C1620E0` `0C161E00` | [hardware/README.md](hardware/README.md) |
| `ambnsEnabled` | `ambNetworkState` | `0C38B404` | `0C161E60` `0C162120` | [hardware/README.md](hardware/README.md) |
| `ambSessionAdvertise` | `ambSession` | `0C38B844` | `0C236F60` `0C236E60` |  |
| `ambSessionGame` | `ambSession` | `0C38B824` | `0C236FE0` `0C236E60` |  |
| `ambSessionNull` | `ambSession` | `0C38B864` | `0C236EE0` `0C236E60` |  |
| `ambssGuestJoin` | `ambGuestState` | `0C38B4BC` | `0C164A00` `0C1635A0` `0C237580` |  |
| `ambssGuestNull` | `ambGuestState` | `0C38B53C` | `0C1648C0` `0C163200` `0C237440` |  |
| `ambssGuestSession` | `ambGuestState` | `0C38B47C` | `0C164AA0` `0C163740` `0C237620` |  |
| `ambssGuestWait` | `ambGuestState` | `0C38B4FC` | `0C163400` `0C164960` `0C163480` `0C2374E0` | [versus/session.h](versus/session.h) |
| `ambssHostBroadcast` | `ambHostState` | `0C38B6C4` | `0C162B80` `0C1629E0` `0C1645C0` `0C162BE0` `0C237180` | [versus/session.h](versus/session.h) |
| `ambssHostCandidate` | `ambHostState` | `0C38B71C` | `0C164520` `0C162820` `0C162800` `0C2370E0` |  |
| `ambssHostClose` | `ambHostState` | `0C38B5BC` | `0C1647A0` `0C162E60` `0C237360` |  |
| `ambssHostNull` | `ambHostState` | `0C38B774` | `0C162620` `0C162720` `0C164480` `0C162740` `0C237040` | [versus/session.h](versus/session.h) |
| `ambssHostReady` | `ambHostState` | `0C38B66C` | `0C164660` `0C162CC0` `0C162CA0` `0C237220` |  |
| `ambssHostSession` | `ambHostState` | `0C38B614` | `0C164700` `0C162DA0` `0C2372C0` |  |
| `AVersus` | `AGameSubSeq` | `0C384D4C` | `0C0895C0` `0C089600` `0C088F20` `0C088F60` `0C089140` `0C089520` | [sequence/STARTS.md](sequence/STARTS.md), [sequence/race_part.h](sequence/race_part.h) |
| `AVersusConfirm` | `AGameSubSeq`, `AVersusSub` | `0C38516C` | `0C08A860` `0C08A8A0` `0C08AD00` `0C08ADE0` | [sequence/STARTS.md](sequence/STARTS.md), [versus/opening.h](versus/opening.h) |
| `AVersusCourseLoading` | `AGameSubSeq`, `AVersusSub` | `0C3850C4` | `0C08B080` `0C08B0E0` `0C08B500` `0C08B940` | [sequence/STARTS.md](sequence/STARTS.md), [versus/link.h](versus/link.h) |
| `AVersusEjectCard` | `AGameSubSeq`, `AVersusSub` | `0C384E9C` | `0C08CDC0` `0C08C520` `0C08C680` `0C08C700` | [sequence/STARTS.md](sequence/STARTS.md) |
| `AVersusEnemyInfo` | `AGameSubSeq`, `AVersusSub` | `0C385214` | `0C08A340` `0C08A380` `0C08A580` `0C08A620` | [sequence/STARTS.md](sequence/STARTS.md), [versus/opening.h](versus/opening.h) |
| `AVersusGameOver` | `AGameSubSeq`, `AVersusSub` | `0C384DF4` | `0C08C940` `0C08C980` `0C08CB20` `0C08CC20` | [sequence/STARTS.md](sequence/STARTS.md), [credits/credits.h](credits/credits.h) |
| `AVersusRace` | `ARaceResultCatchIF`, `ALoadIF`, `AGameSubSeq`, `AVersusSub` | `0C38501C` | `0C08BFA0` `0C08BF60` `0C08BC40` `0C08BE20` `0C08BE80` `0C08BEE0` | [sequence/race_part.h](sequence/race_part.h) |
| `AVersusSelect` | `AGameSubSeq`, `AVersusSub` | `0C385364` | `0C089960` `0C0899A0` `0C089B60` `0C089BC0` | [sequence/STARTS.md](sequence/STARTS.md), [leftovers/small_methods.h](leftovers/small_methods.h) |
| `AVersusSSNClose` | `AGameSubSeq`, `AVersusSub` | `0C384F44` | `0C08C500` `0C08C240` `0C08C280` `0C08C420` `0C08C4A0` | [hardware/README.md](hardware/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `AVersusSub` | `AGameSubSeq` | `0C384CA4` | `0C22CFA0` |  |
| `AVersusWaiting` | `AGameSubSeq`, `AVersusSub` | `0C3852BC` | `0C089E00` `0C089E40` `0C08A040` `0C08A100` | [sequence/STARTS.md](sequence/STARTS.md), [versus/opening.h](versus/opening.h) |
| `D2S_EnemyInfo` | `iSelCheck` | `0C38B90C` | `0C168500` `0C169AE0` `0C1685A0` `0C169620` `0C169800` | [versus/pages.h](versus/pages.h) |
| `D2S_EquipCar` | `ATimeAttack` | `0C38BA44` | `0C16A700` `0C16A740` `0C16ABE0` `0C16AD20` | [devtools/README.md](devtools/README.md), [devtools/conditions.h](devtools/conditions.h) |
| `D2S_Interrupt` | `AGameSubSeq` | `0C38BAEC` | `0C16C460` `0C16C4A0` `0C16C860` `0C16C8C0` | [hardware/README.md](hardware/README.md), [versus/README.md](versus/README.md) |
| `D2S_SelChallenge` | `D2S_EnemyInfo` | `0C38BC0C` | `0C16F1C0` `0C16FAA0` `0C16F2E0` `0C16F640` `0C16F9E0` | [sequence/STARTS.md](sequence/STARTS.md), [versus/lobby.h](versus/lobby.h) |
| `D2S_SelColor` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38BCE4` | `0C170300` `0C1712E0` `0C170FC0` `0C1703C0` `0C170C40` `0C171300` | [sequence/STARTS.md](sequence/STARTS.md), [story/opening.h](story/opening.h) |
| `D2S_SelMain00` | `iSelMain` | `0C38C084` | `0C175520` `0C172FC0` | [devtools/README.md](devtools/README.md) |
| `D2S_SelPreWait` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38C224` | `0C175AA0` `0C175D80` `0C175B60` `0C175BA0` `0C175DA0` | [versus/lobby.h](versus/lobby.h) |
| `D2S_SelReceive` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38BDB4` | `0C171CE0` `0C172D60` `0C172A80` `0C171E20` `0C172880` `0C172D80` | [sequence/STARTS.md](sequence/STARTS.md), [versus/lobby.h](versus/lobby.h) |
| `D2S_SelSub02` | `iSelSub` | `0C38BE44` | `0C175080` `0C175100` `0C175460` `0C1754A0` | [devtools/README.md](devtools/README.md) |
| `D2S_SelSubChallenge` | `iSelSub` | `0C38BF64` | `0C173CA0` `0C173D20` `0C1744E0` `0C174520` | [devtools/README.md](devtools/README.md) |
| `D2S_SelSubReceive` | `iSelSub` | `0C38BED4` | `0C174920` `0C1749A0` `0C174CE0` `0C174D20` | [devtools/README.md](devtools/README.md) |
| `D2S_SelSubWait` | `iSelSub` | `0C38BFF4` | `0C173560` `0C1735E0` `0C173940` `0C173980` | [devtools/README.md](devtools/README.md) |
| `D2S_SelWait` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38C154` | `0C1762E0` `0C176A80` `0C176940` `0C1763A0` `0C1767A0` `0C176AA0` | [panels3d/README.md](panels3d/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `D2S_VersusContinue` | `AGameSubSeq`, `AVersusSub` | `0C38C504` | `0C178260` `0C178360` `0C179500` `0C179CE0` | [sequence/STARTS.md](sequence/STARTS.md), [credits/credits.h](credits/credits.h) |
| `D2S_VersusEnemyInfo` | `D2S_EnemyInfo`, `AGameSubSeq`, `AVersusSub` | `0C38C3B4` | `0C17AAE0` `0C17AD40` `0C17ABA0` `0C17AC00` `0C17AD00` | [sequence/STARTS.md](sequence/STARTS.md) |
| `D2S_VersusLoserWait` | `AGameSubSeq`, `AVersusSub` | `0C38C45C` | `0C17A160` `0C17A1A0` `0C17A500` `0C17A6A0` | [sequence/STARTS.md](sequence/STARTS.md), [versus/versus.h](versus/versus.h) |
| `D2S_VersusResult` | `AResultBase`, `AGameSubSeq`, `AVersusSub` | `0C38C5E4` | `0C177840` `0C17AD80` `0C17ADA0` `0C177900` `0C177A60` `0C1778A0` `0C1778C0` and 1 more | [sequence/STARTS.md](sequence/STARTS.md), [story/rivals.h](story/rivals.h) |
| `NetworkIF` | `ambNetworkIF` | `0C38B384` | `0C236B40` `0C236B60` `0C236B80` `0C236BC0` `0C236BE0` `0C236C00` |  |

## Bunta Challenge and the lesson

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `HBunta` | `AGameSubSeq` | `0C38CA8C` | `0C185AC0` `0C185B00` `0C185C60` `0C185F60` | [story/rivals.h](story/rivals.h) |
| `HBuntaSub` | `AGameSubSeq` | `0C38D184` | `0C2385E0` `0C238620` `0C238680` |  |
| `HContinueBunta` | `AGameSubSeq`, `HBuntaSub` | `0C38CD2C` | `0C188480` `0C1884C0` `0C188F60` `0C189380` | [sequence/STARTS.md](sequence/STARTS.md), [credits/credits.h](credits/credits.h) |
| `HEjectCardBunta` | `AGameSubSeq`, `HBuntaSub` | `0C38CC84` | `0C18A900` `0C189580` `0C189740` `0C189780` | [sequence/STARTS.md](sequence/STARTS.md) |
| `HGameOverBunta` | `AGameSubSeq`, `HBuntaSub` | `0C38CBDC` | `0C189A00` `0C189A40` `0C189C20` `0C189CC0` | [sequence/STARTS.md](sequence/STARTS.md), [credits/credits.h](credits/credits.h) |
| `HLecture` | `AGameSubSeq`, `ATimeAttackSub` | `0C38D22C` | `0C18ACA0` `0C18ACE0` `0C18D880` `0C18FBE0` `0C190C40` | [panels/README.md](panels/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `HRaceBunta` | `ARaceResultCatchIF`, `ALoadIF`, `AGameSubSeq`, `HBuntaSub` | `0C38CF8C` | `0C1876E0` `0C1876A0` `0C187160` `0C1874C0` `0C187580` `0C1875E0` | [sequence/race_part.h](sequence/race_part.h), [leftovers/small_methods.h](leftovers/small_methods.h) |
| `HResultBunta` | `AGameSubSeq`, `HBuntaSub`, `AResultBase` | `0C38CE3C` | `0C187DC0` `0C18A760` `0C18A780` `0C18A7A0` `0C18A7C0` `0C18A7E0` `0C187E40` and 1 more | [hardware/README.md](hardware/README.md), [leftovers/README.md](leftovers/README.md) |
| `HResultExBunta` | `AGameSubSeq`, `HBuntaSub` | `0C38CB34` | `0C189F40` `0C189F80` `0C18A480` `0C18A640` | [sequence/STARTS.md](sequence/STARTS.md), [time_attack/opening.h](time_attack/opening.h) |

## The text-only linked game

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `ChaAdvDemo` | `ChaAdvState` | `0C38B1B4` | `0C160C80` `0C160CC0` |  |
| `ChaAdvertise` | `ChaState` | `0C38B2E4` | `0C160480` `0C1604C0` `0C160540` `0C160580` `0C1605A0` |  |
| `ChaAdvState` |  | `0C38B25C` | `0C160900` `0C160960` `0C160980` `0C2223A0` |  |
| `ChaAdvTitle` | `ChaAdvState` | `0C38B1EC` | `0C160A20` `0C160A40` `0C160AA0` |  |
| `ChaAdvWait` | `ChaAdvState` | `0C38B224` | `0C160B60` `0C160BC0` `0C160BE0` |  |
| `ChaGame` | `ChaState` | `0C38B294` | `0C160660` `0C160720` `0C160780` `0C1607C0` `0C160800` `0C160820` |  |
| `ChaGameAwaiting` | `ChaGameState` | `0C38B0F4` | `0C160EE0` `0C160F60` `0C160FA0` |  |
| `ChaGameContinue` | `ChaGameState` | `0C38AFF4` | `0C1615C0` `0C161600` |  |
| `ChaGameGameOver` | `ChaGameState` | `0C38AFB4` | `0C161700` `0C161740` |  |
| `ChaGamePreamble` | `ChaGameState` | `0C38B134` | `0C160E60` `0C160E00` `0C160E20` |  |
| `ChaGameRace` | `ChaGameState` | `0C38B074` | `0C161340` `0C161260` `0C1612C0` |  |
| `ChaGameResult` | `ChaGameState` | `0C38B034` | `0C1614C0` `0C161520` `0C1613E0` `0C161440` |  |
| `ChaGameSelect` | `ChaGameState` | `0C38B0B4` | `0C1611C0` `0C1610C0` `0C161120` |  |
| `ChaGameState` |  | `0C38B174` | `0C160D80` `0C160DA0` `0C1618A0` `0C1618C0` `0C2223A0` |  |
| `ChaState` |  | `0C38B334` | `0C2223A0` `0C160420` `0C1617E0` `0C161800` `0C161820` `0C161840` `0C161860` |  |

## Menus with three-dimensional pictures

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `d3h_BGMListDisp` | `krSelCmn` | `0C38D8FC` | `0C19A1A0` `0C19A220` | [panels3d/README.md](panels3d/README.md), [panels3d/courses.h](panels3d/courses.h) |
| `d3h_CourseListDisp` | `krSelCmn` | `0C38D884` | `0C199EC0` `0C199F60` | [panels3d/README.md](panels3d/README.md), [panels3d/courses.h](panels3d/courses.h) |
| `d3h_CourseSelectBuntaDisp` | `d3h_CourseSelectCmnDisp` | `0C38D974` | `0C19A840` `0C19A980` `0C19A940` `0C19AC60` `0C19AC80` | [panels3d/courses.h](panels3d/courses.h), [hardware/README.md](hardware/README.md) |
| `d3h_CourseSelectCmnDisp` | `krSelCmn` | `0C38D33C` | `0C194880` `0C194AE0` `0C195140` `0C1951E0` `0C195200` | [hardware/README.md](hardware/README.md) |
| `d3h_CourseSelectCmnDispCourseList` | `LN2Cell`, `krSelMisc` | `0C38D3B4` | `0C194920` `0C194C60` | [panels3d/README.md](panels3d/README.md), [panels3d/courses.h](panels3d/courses.h) |
| `d3h_CourseSelectCmnDispStatic` | `LN2Cell`, `krSelMisc` | `0C38D3F4` | `0C1950A0` `0C194B20` | [panels3d/courses.h](panels3d/courses.h) |
| `d3h_CourseSelectKSDisp` | `d3h_CourseSelectCmnDisp` | `0C38D48C` | `0C195680` `0C195780` | [panels3d/README.md](panels3d/README.md), [panels3d/courses.h](panels3d/courses.h) |
| `d3h_CourseSelectTADisp` | `d3h_CourseSelectCmnDisp` | `0C38D51C` | `0C195C40` `0C195CA0` | [hardware/README.md](hardware/README.md) |
| `d3h_KS_RivalSelectDisp` | `krSelCmn` | `0C38D5AC` | `0C1969E0` `0C196BE0` | [hardware/README.md](hardware/README.md) |
| `d3h_KS_RivalSelectDispRivalList` | `LN2Cell`, `krSelMisc` | `0C38D60C` | `0C196A80` `0C196CE0` | [panels3d/README.md](panels3d/README.md), [panels3d/courses.h](panels3d/courses.h) |
| `d3h_KS_RivalSelectDispStatic` | `LN2Cell`, `krSelMisc` | `0C38D64C` | `0C197560` `0C196C00` | [panels3d/courses.h](panels3d/courses.h) |
| `d3h_ModeSelectDisp` | `krSelCmn` | `0C38D2C4` | `0C193320` `0C193740` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `d3h_TA_BestTimeDisp` | `krSelCmn` | `0C38D80C` | `0C199740` `0C199B20` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `d3h_TA_RouteSelectDisp` | `krSelCmn` | `0C38D6A4` | `0C197CE0` `0C197E00` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `d3h_TA_TimeZoneSelectDisp` | `krSelCmn` | `0C38D794` | `0C1991C0` `0C1992E0` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `d3h_TA_WeatherSelectDisp` | `krSelCmn` | `0C38D71C` | `0C198760` `0C198880` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `d3t_NameEntryDisp` | `krSelCmn` | `0C38EB14` | `0C1B11A0` `0C1B1300` | [panels3d/README.md](panels3d/README.md), [panels3d/tuning.h](panels3d/tuning.h) |
| `d3t_NameEntryDisp2` | `krSelCmn` | `0C38EA9C` | `0C1B1C00` `0C1B1CA0` | [panels3d/choices.h](panels3d/choices.h) |
| `d3t_PartsCrsDisp` | `krSelCmn` | `0C38EA24` | `0C1AF420` `0C1AF680` | [panels3d/README.md](panels3d/README.md), [panels3d/tuning.h](panels3d/tuning.h) |
| `d3t_PartsCrsDisp2` | `krSelCmn` | `0C38E9AC` | `0C1B06C0` `0C1B0760` | [panels3d/choices.h](panels3d/choices.h) |
| `d3y_inspectSign` |  | `0C38F30C` | `0C1BE4A0` |  |
| `d3yRanking` |  | `0C38F2F4` | `0C1BD7A0` |  |
| `krBodyColorChips` | `LN2Cell`, `krSelMisc` | `0C38EE1C` | `0C1B45A0` `0C1B4660` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `krBoundSelect` |  | `0C38ECAC` | `0C1B3960` |  |
| `krCamera` |  | `0C38ECEC` | `0C1B3F20` `0C1B3AE0` `0C1B3DA0` |  |
| `krCameraLookAt` | `krCamera` | `0C38ECC4` | `0C239DA0` `0C1B3B20` `0C1B3C20` | [panels3d/README.md](panels3d/README.md) |
| `krCarSelectDisp` | `krSelCmn` | `0C38EDBC` | `0C1B4960` `0C1B49E0` | [panels3d/choices.h](panels3d/choices.h) |
| `krCarSelectDisp2` | `krSelCmn` | `0C38ED44` | `0C1B56E0` `0C1B6020` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `krEmblemListDisp` | `krSelCmn` | `0C38EE74` | `0C1B6780` `0C1B68E0` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `krMakerSelectDisp` | `krSelCmn` | `0C38EEEC` | `0C1B7060` `0C1B7100` | [panels3d/choices.h](panels3d/choices.h) |
| `krMissionSelectDisp` | `krSelCmn` | `0C38EF64` | `0C1B7B60` `0C1B7CC0` | [panels3d/README.md](panels3d/README.md), [panels3d/choices.h](panels3d/choices.h) |
| `krModeSelectMain` | `iSelMain` | `0C38F264` | `0C1BC780` `0C1BC7E0` `0C1BC880` `0C1BC8C0` | [devtools/README.md](devtools/README.md) |
| `krPane` |  | `0C38F174` | `0C1BBB80` |  |
| `krPolygonEditHelper` |  | `0C38EFAC` | `0C1B84E0` |  |
| `krSelCmn` | `LN2Cell`, `iSelCmn` | `0C38F00C` | `0C1B8E40` `0C1B8FE0` `0C1B90C0` | [hardware/README.md](hardware/README.md) |
| `krSelCursor` | `LN2Cell`, `krSelMisc` | `0C38F0AC` | `0C1B98A0` `0C1B9940` | [panels3d/README.md](panels3d/README.md), [panels3d/stage.h](panels3d/stage.h) |
| `krSelCursor2` | `LN2Cell`, `krSelMisc` | `0C38F06C` | `0C1BA0E0` `0C1BA2A0` | [panels3d/README.md](panels3d/README.md), [panels3d/stage.h](panels3d/stage.h) |
| `krSelDigit` | `LN2Cell`, `krSelMisc` | `0C38F0EC` | `0C1BAB20` `0C1BABC0` | [panels3d/README.md](panels3d/README.md), [panels3d/stage.h](panels3d/stage.h) |
| `krSelMgr` |  | `0C38F114` | `0C1BB3A0` |  |
| `krSelMisc` | `LN2Cell` | `0C38D434` | `0C238C20` `0C238C80` `0C2223A0` |  |
| `krSelPane` | `LSeqNode`, `iSeqNode` | `0C38F144` | `0C1BC1A0` `0C1BC220` `0C1BC260` `0C1BC2A0` | [panels3d/README.md](panels3d/README.md) |
| `krSelSub` | `iSelSub` | `0C38F1D4` | `0C1BC500` `0C1BC580` `0C1BC5C0` `0C1BC5E0` | [sequence/STARTS.md](sequence/STARTS.md) |
| `krVertexEditHelper` |  | `0C38EFC4` | `0C1B8120` |  |

## Effects

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `CarSmokeDisp` | `CEvent`, `SmokeDisp` | `0C38A65C` | `0C140B20` `0C140BC0` | [effects/README.md](effects/README.md), [effects/smoke_drawn.h](effects/smoke_drawn.h) |
| `CarSmokeEvt` | `CEvent`, `SmokeEvt` | `0C38A6F4` | `0C140600` |  |
| `Drawable` |  | `0C380CA4` | `0C2223A0` |  |
| `iMangaSmoke` |  | `0C38768C` | `0C0D5D60` |  |
| `iPtcl` | `CEvent` | `0C38A764` | `0C13D720` `0C13D800` | [effects/README.md](effects/README.md), [effects/smoke.h](effects/smoke.h) |
| `iTreadEnvlp` | `LN2Cell` | `0C38ACA4` | `0C1501C0` |  |
| `iTreadMgr` |  | `0C38AC44` | `0C151460` |  |
| `iTreadNode` | `LN2Cell` | `0C38AC74` | `0C150AA0` |  |
| `KY_AuraEffect` | `LN2Cell`, `KY_Base` | `0C38C64C` | `0C17B060` `0C17B0A0` `0C17B900` `0C17BBA0` | [display/README.md](display/README.md), [display/aura.h](display/aura.h) |
| `KY_Base` | `LN2Cell` | `0C38C67C` | `0C237FA0` `0C2223A0` |  |
| `KY_Effect` | `LN2Cell`, `KY_Base` | `0C38C6DC` | `0C17E360` `0C17E3A0` `0C17F7E0` `0C17FEC0` | [scenery/README.md](scenery/README.md), [scenery/rain_and_snow.h](scenery/rain_and_snow.h) |
| `KY_EffectManager` |  | `0C38C70C` | `0C17D5C0` |  |
| `KY_FireEffect` | `LN2Cell`, `KY_Base` | `0C38C6AC` | `0C17BEA0` `0C17BEE0` `0C17C5E0` `0C17C760` | [effects/README.md](effects/README.md), [effects/backfire.h](effects/backfire.h) |
| `KY_FlareEffect` | `LN2Cell`, `KY_Base` | `0C38C724` | `0C180820` `0C180860` `0C180C60` `0C180EE0` | [effects/README.md](effects/README.md), [effects/sun.h](effects/sun.h) |
| `KY_LightEffect` | `LN2Cell`, `KY_Base` | `0C38C754` | `0C181120` `0C181160` `0C1821C0` `0C182580` | [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md), [effects/README.md](effects/README.md) |
| `KY_LightEffect21` | `LN2Cell`, `KY_Base` | `0C38E904` | `0C1A8CC0` `0C1A8D00` `0C1A9CE0` `0C1AA0A0` | [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md), [effects/light_trails.h](effects/light_trails.h) |
| `SmokeDisp` | `CEvent` | `0C38A69C` | `0C13F940` `0C13FBA0` `0C141160` |  |
| `SmokeEvt` | `CEvent` | `0C38A72C` | `0C13DDA0` `0C13E240` | [effects/README.md](effects/README.md), [effects/smoke.h](effects/smoke.h) |
| `SmokeMgr` | `iModel` | `0C38A6C4` | `0C13ECC0` |  |
| `Updatable` |  | `0C381284` | `0C2223A0` |  |

## Cameras

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `CCamera` | `LN2Cell` | `0C386D5C` | `0C0A3640` `0C09D2C0` `0C0A3740` `0C0A3760` `0C0A3780` `0C0A37A0` `0C0A37C0` and 4 more | [camera/shots.h](camera/shots.h), [leftovers/README.md](leftovers/README.md) |
| `CCamMgr` |  | `0C386EFC` | `0C0A7C60` `0C0ABF00` `0C0ABFA0` `0C0A9380` `0C0A91E0` `0C0A9260` `0C0A92E0` and 3 more | [devtools/camera_shots.h](devtools/camera_shots.h), [camera/README.md](camera/README.md) |
| `CCarCamChain` | `LN2Cell` | `0C386DC4` | `0C22F0E0` |  |
| `iCamAplAdv` | `iCamAplNode` | `0C38707C` | `0C0B90C0` |  |
| `iCamAplMgr` | `LSeqNode` | `0C386F8C` | `0C0B4200` `0C0B4260` `0C0B4280` `0C0B44E0` | [devtools/README.md](devtools/README.md), [devtools/camera_tool.h](devtools/camera_tool.h) |
| `iCamAplMode` |  | `0C38703C` | `0C0B4660` `0C0B46C0` `0C0B47A0` `0C2223A0` `0C0B6780` | [devtools/README.md](devtools/README.md) |
| `iCamAplModeCarVTR` | `iCamAplMode` | `0C386FBC` | `0C0B5B20` `0C0B5C60` `0C0B6700` `0C0B6740` `0C0B66C0` | [devtools/README.md](devtools/README.md), [devtools/camera_tool.h](devtools/camera_tool.h) |
| `iCamAplModeCtrCam` | `iCamAplMode` | `0C386FFC` | `0C0B4B40` `0C0B4BC0` `0C0B4D00` `0C0B4D60` `0C0B4CC0` | [devtools/README.md](devtools/README.md), [devtools/camera_tool.h](devtools/camera_tool.h) |
| `iCamAplModeParam` | `iCamAplMode` | `0C3871E4` | `0C0BBB00` `0C0BC140` `0C0BCAC0` `0C0BCB20` `0C0BCAA0` `0C0BCB80` | [devtools/README.md](devtools/README.md), [devtools/camera_tool.h](devtools/camera_tool.h) |
| `iCamAplNode` |  | `0C3870BC` | `0C0B7BA0` `0C0B8300` | [devtools/README.md](devtools/README.md), [devtools/camera_tool.h](devtools/camera_tool.h) |
| `iCamAplRel` | `iCamAplNode` | `0C38709C` | `0C0B8A20` | [devtools/README.md](devtools/README.md) |
| `iCamAplView` | `LView` | `0C387124` | `0C230DC0` `0C0B67A0` `0C0B6860` | [devtools/README.md](devtools/README.md) |
| `iCAMPAdv` | `iCamAplMode`, `iCamAplModeParam` | `0C387154` | `0C0BEF60` `0C0BF120` `0C0BF9A0` | [devtools/README.md](devtools/README.md), [leftovers/README.md](leftovers/README.md) |
| `iCAMPRelay` | `iCamAplMode`, `iCamAplModeParam` | `0C38719C` | `0C0BDB80` `0C0BDBC0` | [devtools/README.md](devtools/README.md), [devtools/camera_tool.h](devtools/camera_tool.h) |
| `iCGBuf` |  | `0C387B44` | `0C0DF3C0` |  |
| `iCGBufAdv` | `iCGBuf` | `0C387AFC` | `0C0DF900` |  |
| `iCGBufEnd` | `iCGBuf` | `0C387B14` | `0C0DF760` |  |
| `iCGBufRep` | `iCGBuf` | `0C387B2C` | `0C0DF5C0` |  |
| `iGarageCam` | `LN2Cell`, `CCamera` | `0C38647C` | `0C0A6CA0` `0C0A2A00` `0C0A2880` `0C0A6D20` `0C0A6D60` `0C0A2640` `0C0A6EA0` | [camera/shots.h](camera/shots.h), [camera/camera.h](camera/camera.h) |
| `iLCCar2Car` | `LN2Cell`, `CCamera` | `0C38682C` | `0C0A50C0` `0C0A0C40` `0C0A5140` `0C0A5180` `0C0A0780` `0C0A0800` `0C0A52C0` | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iLCCarAround` | `LN2Cell`, `CCamera`, `iRaceCamera` | `0C3868AC` | `0C0A4D80` `0C0A06A0` `0C0A05E0` `0C0A0640` `0C0A4E00` `0C0A4E40` `0C0A0460` and 1 more | [camera/camera.h](camera/camera.h), [camera/shots.h](camera/shots.h) |
| `iLCCntChange` | `LN2Cell`, `CCamera`, `iLCFixed` | `0C3867AC` | `0C0A53E0` `0C0A1040` `0C0A5540` `0C0A5460` `0C0A5620` `0C0A5660` `0C0A0EE0` and 1 more | [camera/camera.h](camera/camera.h), [camera/shots.h](camera/shots.h) |
| `iLCControl` | `LN2Cell`, `CCamera`, `iLCFixed` | `0C386BDC` | `0C22E880` `0C09E160` `0C0A3E80` | [camera/by_hand.h](camera/by_hand.h), [camera/shots.h](camera/shots.h) |
| `iLCControl2` | `LN2Cell`, `CCamera`, `iLCFixed` | `0C386B5C` | `0C22E900` `0C09E3C0` `0C0A3FC0` `0C0A4040` | [camera/by_hand.h](camera/by_hand.h), [camera/shots.h](camera/shots.h) |
| `iLCFixed` | `LN2Cell`, `CCamera` | `0C386C5C` | `0C0A3C60` `0C09DF00` `0C09E020` `0C09E0C0` `0C0A3CE0` `0C0A3D20` `0C09DC80` and 1 more | [camera/camera.h](camera/camera.h), [camera/shots.h](camera/shots.h) |
| `iLCFixedShake` | `LN2Cell`, `CCamera`, `iLCFixed` | `0C38660C` | `0C0A65C0` `0C0A1C20` `0C0A1AE0` `0C0A6680` `0C0A1A80` `0C0A67C0` | [camera/shots.h](camera/shots.h), [camera/camera.h](camera/camera.h) |
| `iLCHomingCar` | `iLCSizeFix` | `0C38671C` | `0C0A5BA0` `0C0A12E0` `0C0A5C40` `0C0A5C80` `0C0A11E0` `0C0A5DC0` | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iLCLating` | `LN2Cell`, `CCamera` | `0C386ACC` | `0C09E800` `0C09EC00` `0C09EFA0` `0C09F040` `0C0A4180` `0C0A41C0` `0C09E880` and 4 more | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iLCLoadCar` | `LN2Cell`, `CCamera`, `iLCLating` | `0C3862EC` | `0C0A7300` `0C0A34E0` `0C0A7360` `0C0A73A0` `0C0A3320` `0C0A74E0` `0C0A33E0` | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iLCOneFrame` | `iLCSizeFix` | `0C38668C` | `0C0A61C0` `0C0A6260` `0C0A62A0` `0C0A1480` `0C0A63E0` `0C0A1580` | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iLCRailCam` | `LN2Cell`, `CCamera`, `iLCLating` | `0C38657C` | `0C0A6880` `0C0A2120` `0C0A68E0` `0C0A2080` `0C0A69A0` `0C0A69E0` `0C0A1F40` and 1 more | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iLCRailCam2` | `LN2Cell`, `CCamera` | `0C3864FC` | `0C0A6BE0` `0C0A23E0` `0C0A6C80` `0C0A6C60` | [camera/camera.h](camera/camera.h) |
| `iLCSizeFix` | `LN2Cell`, `CCamera`, `iLCLating` | `0C38692C` | `0C0A4AC0` `0C0A03C0` `0C0A02E0` `0C0A4B40` `0C0A4B80` `0C0A0160` `0C0A4CC0` | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iLCZoom` | `LN2Cell`, `CCamera` | `0C386A44` | `0C0A4460` `0C09FBA0` `0C09FD00` `0C09FD40` `0C0A44E0` `0C0A4520` `0C09F860` and 3 more | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iLCZoomSize` | `LN2Cell`, `CCamera`, `iLCZoom` | `0C3869BC` | `0C0A4800` `0C0A4880` `0C0A48C0` `0C09FF20` `0C0A4A00` `0C0A0040` | [camera/shots.h](camera/shots.h), [camera/trackside.h](camera/trackside.h) |
| `iRecCut` |  | `0C387BBC` | `0C0DFAC0` `0C0DFAA0` |  |
| `iRecCutAdv` | `iRecCut` | `0C387B5C` | `0C0E0220` `0C0E01E0` | [camera/replay.h](camera/replay.h) |
| `iRecCutEnd` | `iRecCut` | `0C387B7C` | `0C0E0020` `0C0DFFE0` | [camera/replay.h](camera/replay.h) |
| `iRecCutRep` | `iRecCut` | `0C387B9C` | `0C0DFE20` `0C0DFDE0` | [camera/replay.h](camera/replay.h) |
| `iRecMgr` |  | `0C387C6C` | `0C0E0680` `0C0E06E0` `0C0E0720` `0C0E0780` | [camera/replay.h](camera/replay.h), [devtools/camera_tool.h](devtools/camera_tool.h) |
| `iRecMgrAdv` | `iRecMgr` | `0C387BDC` | `0C0E1700` `0C0E17C0` | [camera/replay.h](camera/replay.h) |
| `iRecMgrEnd` | `iRecMgr` | `0C387C0C` | `0C0E1100` `0C0E11C0` `0C0E1200` `0C0E1320` | [camera/replay.h](camera/replay.h), [hardware/README.md](hardware/README.md) |
| `iRecMgrRep` | `iRecMgr` | `0C387C3C` | `0C0E0B80` `0C0E0C40` `0C0E0C60` `0C0E0D20` | [hardware/README.md](hardware/README.md), [camera/replay.h](camera/replay.h) |
| `iRecordScene` | `LSeqNode`, `iADemo` | `0C3880C4` | `0C232D00` `0C0E54A0` `0C0E56A0` `0C0E56E0` `0C0E5440` | [attract/SHOW.md](attract/SHOW.md), [attract/README.md](attract/README.md) |
| `iRotateCam` | `LN2Cell`, `CCamera` | `0C3863FC` | `0C0A6EC0` `0C0A2DA0` `0C0A2D80` `0C0A6F40` `0C0A6F80` `0C0A2C00` `0C0A70C0` | [camera/shots.h](camera/shots.h), [camera/camera.h](camera/camera.h) |
| `iUpDownCam` | `LN2Cell`, `CCamera` | `0C38637C` | `0C0A70E0` `0C0A3140` `0C0A3100` `0C0A7160` `0C0A71A0` `0C0A2F80` `0C0A72E0` | [camera/shots.h](camera/shots.h), [camera/camera.h](camera/camera.h) |

## Flat pictures, numbers, text

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `enRating` | `AAdvSubSeq` | `0C38F434` | `0C1CD8A0` `0C1CD8E0` `0C1CDC80` `0C1CDE40` | [attract/demo.h](attract/demo.h) |
| `enRating2` | `AAdvSubSeq` | `0C38F37C` | `0C1CE060` `0C1CE0A0` `0C1CE3E0` `0C1CE5A0` | [attract/demo.h](attract/demo.h) |
| `enSprite` |  | `0C38F324` | `0C1CB4E0` |  |
| `iAreaNode` | `LN2Cell` | `0C386EE4` | `0C0AD040` |  |
| `iCoinDisp` |  | `0C388D84` | `0C113E20` |  |
| `iCrsNameObj` |  | `0C3878FC` | `0C0DA3E0` |  |
| `iFont` |  | `0C387314` | `0C0C6440` `0C0C68A0` `0C0C68C0` `0C0C6CC0` `0C0C64C0` | [panels/README.md](panels/README.md), [panels/text.h](panels/text.h) |
| `iFontFactory` |  | `0C38734C` | `0C0C5D40` |  |
| `iFontTalk` | `iFont` | `0C3872DC` | `0C0C6F40` `0C0C7080` `0C0C70A0` `0C0C7160` | [panels/README.md](panels/README.md) |
| `iGame2D` |  | `0C3873A4` | `0C0C8880` `0C0C96A0` | [display/RACE_DISPLAY.md](display/RACE_DISPLAY.md), [display/race_display.h](display/race_display.h) |
| `iGame2DData` |  | `0C3873C4` | `0C0C73A0` |  |
| `iGame2DTA` | `iGame2D` | `0C387364` | `0C0CDD20` `0C0CEB20` | [display/RACE_DISPLAY.md](display/RACE_DISPLAY.md), [display/race_display.h](display/race_display.h) |
| `iGame2DVisit` | `iGame2D` | `0C387384` | `0C0CAD20` `0C0CAE20` | [display/RACE_DISPLAY.md](display/RACE_DISPLAY.md), [display/race_display.h](display/race_display.h) |
| `iGridUVObj` |  | `0C3874C4` | `0C0D27E0` `0C0D2900` | [models/screen_picture.h](models/screen_picture.h) |
| `iHiLight` | `LN2List` | `0C38758C` | `0C0D35A0` |  |
| `iHiLightFactory` |  | `0C3875A4` | `0C0D2D60` |  |
| `iNameObj` |  | `0C387914` | `0C0D9C00` |  |
| `iPolBar` | `iPolNum` | `0C38798C` | `0C232200` |  |
| `iPolNum` |  | `0C387A0C` | `0C0DBA80` `0C0DBCC0` |  |
| `iPolNumMove` | `iPolNum` | `0C38794C` | `0C232380` `0C0DC1E0` | [display/RACE_DISPLAY.md](display/RACE_DISPLAY.md) |
| `iPolNumSel` | `iPolNum` | `0C388EC4` | `0C110500` `0C110560` | [panels/README.md](panels/README.md) |
| `iPolPlusMinus` | `iPolNum` | `0C3879AC` | `0C0DCE00` |  |
| `iPolRealNum` | `iPolNum` | `0C3879EC` | `0C0DBEE0` |  |
| `iPolRealNumMove` | `iPolNum`, `iPolNumMove`, `iPolRealNum` | `0C38792C` | `0C231C20` |  |
| `iPolTime` | `iPolNum` | `0C3879CC` | `0C0DCA60` |  |
| `iPolTimeBar` | `iPolNum`, `iPolTime` | `0C38796C` | `0C2322A0` |  |
| `iResult2D` |  | `0C388274` | `0C0ECC00` `0C0EC480` `0C0ECD20` | [panels/results.h](panels/results.h) |
| `iResult2DAll` | `iResult2D` | `0C3881D4` | `0C0EF1C0` `0C0EF220` | [panels/results.h](panels/results.h) |
| `iResult2DPnt` | `iResult2D` | `0C38824C` | `0C0EDD80` `0C0ECF60` `0C0EDFE0` | [panels/results.h](panels/results.h) |
| `iResult2DTA` | `iResult2D`, `iResult2DPnt` | `0C3881FC` | `0C0EEF60` `0C0EEFC0` | [panels/results.h](panels/results.h) |
| `iResult2DVisit` | `iResult2D`, `iResult2DPnt` | `0C388224` | `0C0EEBA0` `0C0EEC80` | [panels/results.h](panels/results.h) |
| `iRivalAfter` | `ASysSeq`, `AVisitSub` | `0C38842C` | `0C0EF5C0` `0C0EF620` `0C0F0560` `0C0F07C0` | [sequence/STARTS.md](sequence/STARTS.md), [leftovers/small_methods.h](leftovers/small_methods.h) |
| `iRivalLost` | `ASysSeq`, `AVisitSub`, `iRivalAfter` | `0C3882DC` | `0C2332E0` `0C0F1A40` `0C0F2240` | [story/screens.h](story/screens.h) |
| `iRivalMove` | `LN2Cell` | `0C3884F4` | `0C0F5280` |  |
| `iRivalName` |  | `0C388494` | `0C0F4320` |  |
| `iRivalScene` | `iSelCmn`, `LSeqNode` | `0C388564` | `0C0F86E0` `0C0FB0C0` `0C0F8B00` `0C0FAD60` `0C0FAAC0` | [panels/README.md](panels/README.md), [panels/talk.h](panels/talk.h) |
| `iRivalScroll` |  | `0C3884C4` | `0C0F58E0` |  |
| `iRivalWon` | `ASysSeq`, `AVisitSub`, `iRivalAfter` | `0C388384` | `0C2332A0` `0C0F0B40` `0C0F12A0` | [story/screens.h](story/screens.h) |
| `iSprite` |  | `0C38AA3C` | `0C235A40` `0C235A80` `0C235AA0` `0C235AC0` `0C235AE0` `0C235B00` `0C235B40` |  |
| `iSprNum` |  | `0C387AA4` | `0C0DAC40` `0C0DACA0` `0C0DAD20` | [panels/sprites.h](panels/sprites.h), [panels/README.md](panels/README.md) |
| `iSprPlusMinus` | `iSprNum`, `iSprRealNum` | `0C387A2C` | `0C0DB660` `0C0DB6C0` | [panels/README.md](panels/README.md), [panels/sprites.h](panels/sprites.h) |
| `iSprPol` | `ARamModel`, `iSprite` | `0C38A8EC` | `0C1456C0` `0C145740` `0C145920` `0C145DC0` `0C145EC0` `0C146760` `0C1466E0` and 1 more | [panels/sprites.h](panels/sprites.h), [panels/pictures.h](panels/pictures.h) |
| `iSprPolDelayed` | `ARamModel`, `iSprite`, `iSprPol` | `0C38A844` | `0C146140` |  |
| `iSprRealNum` | `iSprNum` | `0C387A7C` | `0C0DB060` `0C0DB160` `0C0DB120` | [panels/sprites.h](panels/sprites.h) |
| `iSprSpr` | `iSprite` | `0C38A9DC` | `0C143EC0` `0C144320` `0C1444A0` `0C144480` `0C144540` `0C1464C0` `0C146580` and 1 more | [panels/README.md](panels/README.md), [panels/sprites.h](panels/sprites.h) |
| `iSprStr` | `iSprite` | `0C38A964` | `0C144C80` `0C145060` `0C145140` `0C1451C0` `0C1466C0` `0C1465C0` |  |
| `iSprTime` | `iSprNum` | `0C387A54` | `0C0DB360` `0C0DB480` `0C0DB440` | [panels/sprites.h](panels/sprites.h) |
| `iStart2D` |  | `0C38AB5C` | `0C14B5A0` `0C14B700` `0C14B860` | [panels/README.md](panels/README.md), [hardware/README.md](hardware/README.md) |
| `iStart2D1P` | `iStart2D` | `0C38AB34` | `0C14C120` `0C14C1E0` `0C14C380` | [panels/title.h](panels/title.h) |
| `iStart2DTA` | `iStart2D` | `0C38AAE4` | `0C14D880` `0C14D8E0` `0C14D900` | [hardware/README.md](hardware/README.md), [panels/README.md](panels/README.md) |
| `iStart2DVS` | `iStart2D`, `iStart2D1P` | `0C38AB0C` | `0C14D3C0` `0C14D4C0` `0C14D560` | [panels/title.h](panels/title.h) |
| `iTalkObj` |  | `0C3884AC` | `0C0F6740` |  |

## Selection menus

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `iBound` |  | `0C3862BC` | `0C09BB80` |  |
| `iBoundSelect` |  | `0C3862A4` | `0C09C020` |  |
| `iBoundSelect2` |  | `0C38628C` | `0C09C4C0` |  |
| `iBoundSelect3` |  | `0C386274` | `0C09C740` |  |
| `iMaintenance` | `iResultEquip`, `iPartsEquip` | `0C389014` | `0C234060` `0C116C60` `0C116EA0` `0C1170C0` | [panels/README.md](panels/README.md), [panels/parts.h](panels/parts.h) |
| `iPartsEquip` | `iResultEquip` | `0C389044` | `0C115E00` `0C115B80` `0C115F60` `0C116360` | [panels/README.md](panels/README.md), [panels/parts.h](panels/parts.h) |
| `iResultEquip` |  | `0C389074` | `0C115940` `0C2223A0` |  |
| `iSelAllFace` |  | `0C388E74` | `0C111C60` |  |
| `iSelCar` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C389DCC` | `0C12DB60` `0C12ED00` `0C12EB20` `0C12DC60` `0C12E520` `0C12EE00` | [panels3d/README.md](panels3d/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelCardBuy` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C3887DC` | `0C100360` `0C102F40` `0C100420` `0C102B80` `0C1030A0` | [sequence/STARTS.md](sequence/STARTS.md), [panels/card.h](panels/card.h) |
| `iSelCardCheck` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelCheck` | `0C388C5C` | `0C1099C0` `0C10CE60` `0C109A40` `0C10C6C0` `0C10CA40` | [panels/README.md](panels/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelCardIn` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C3889AC` | `0C0FC080` `0C0FEEC0` `0C0FC140` `0C0FE660` `0C0FF040` | [panels/README.md](panels/README.md), [cards/session.h](cards/session.h) |
| `iSelCardInfo` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C3888DC` | `0C0FF640` `0C0FF720` `0C0FF6E0` `0C0FF700` `0C0FF740` |  |
| `iSelCardRenew` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38870C` | `0C103720` `0C105560` `0C1037E0` `0C104E40` `0C1057E0` | [sequence/STARTS.md](sequence/STARTS.md), [panels/card.h](panels/card.h) |
| `iSelCardSucceed` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38863C` | `0C105E60` `0C108060` `0C105F20` `0C107A60` `0C108340` | [panels/card.h](panels/card.h), [panels/README.md](panels/README.md) |
| `iSelCarName` |  | `0C388EE4` | `0C1100E0` |  |
| `iSelCell` | `LN2Cell` | `0C388A0C` | `0C233560` |  |
| `iSelCellTimer` | `LN2Cell`, `iSelCell` | `0C38883C` | `0C0FFD40` |  |
| `iSelCheck` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C388D34` | `0C108A20` `0C109680` `0C108AE0` `0C109520` `0C1096E0` `0C109300` | [panels3d/small_pages.h](panels3d/small_pages.h), [panels3d/README.md](panels3d/README.md) |
| `iSelCmn` |  | `0C388DBC` | `0C112C60` `0C112D40` `0C112D60` `0C2223A0` `0C1141C0` `0C1141E0` | [hardware/README.md](hardware/README.md), [scenery/README.md](scenery/README.md) |
| `iSelCrsFace` | `iGridUVObj` | `0C388E8C` | `0C1111C0` `0C111240` |  |
| `iSelDispCar` |  | `0C388EFC` | `0C10F3A0` |  |
| `iSelEnd` | `LSeqNode`, `iSeqNode`, `LSeqList` | `0C3890EC` | `0C1239C0` `0C123A60` `0C123AA0` `0C123AC0` |  |
| `iSelGameMode` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C389AFC` | `0C1258C0` `0C1261C0` `0C1259C0` `0C125F40` `0C1262C0` | [panels/README.md](panels/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelMain` | `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38995C` | `0C118E80` `0C118F20` `0C118F60` `0C119040` | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `iSelMain01` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelMain` | `0C3898CC` | `0C119260` `0C1192E0` | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `iSelMain0102` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelMain` | `0C38983C` | `0C11A0C0` `0C11A140` | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `iSelMain02` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelMain` | `0C3897AC` | `0C11A420` `0C11A4A0` | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `iSelMainAfter` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelMain` | `0C38971C` | `0C123B00` `0C11A780` | [sequence/README.md](sequence/README.md) |
| `iSelMaker` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C389E9C` | `0C12C700` `0C12CFA0` `0C12C800` `0C12CCC0` `0C12D100` | [sequence/STARTS.md](sequence/STARTS.md), [panels/README.md](panels/README.md) |
| `iSelMission` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C389A2C` | `0C124340` `0C124E40` `0C124C80` `0C124440` `0C1249A0` `0C124E60` | [panels3d/README.md](panels3d/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelName` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C389BCC` | `0C126B20` `0C1287A0` `0C128500` `0C126C20` `0C1281E0` `0C1287C0` | [panels3d/README.md](panels3d/README.md), [scenery/README.md](scenery/README.md) |
| `iSelObj` | `LN2List` | `0C389C2C` | `0C128B20` |  |
| `iSelPassword` | `iSelCmn`, `ASysSeq` | `0C389F7C` | `0C12F4A0` `0C130980` `0C12F560` `0C1307E0` `0C130D40` | [panels/README.md](panels/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelRemain` |  | `0C388EAC` | `0C110F40` |  |
| `iSelRenewCardCheck` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelCheck` | `0C388AAC` | `0C10EB40` `0C10EE60` `0C10EBC0` `0C10ECC0` `0C10EC60` | [panels3d/README.md](panels3d/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelRival` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38A06C` | `0C1319C0` `0C132380` `0C131AE0` `0C1320C0` `0C1324C0` | [story/selection.h](story/selection.h), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelSave` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38A13C` | `0C132B60` `0C133100` `0C132C20` `0C132F40` `0C133180` | [panels3d/README.md](panels3d/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelSaveCheck` | `iSelCmn`, `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelCheck` | `0C388B84` | `0C10E680` `0C10E800` `0C10E700` `0C10E760` `0C10E7C0` | [panels3d/README.md](panels3d/README.md), [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelSeq` | `LSeqNode`, `LSeqList` | `0C38A1CC` | `0C1335C0` `0C133640` `0C1336C0` `0C133720` | [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelShiftLever` |  | `0C388D9C` | `0C113620` `0C1136E0` | [scenery/README.md](scenery/README.md) |
| `iSelSub` | `LSeqNode`, `iSeqNode`, `LSeqList` | `0C38968C` | `0C11B1A0` `0C11B560` `0C11B900` `0C11BA00` | [hardware/README.md](hardware/README.md), [cards/counter.h](cards/counter.h) |
| `iSelSub01` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C3895FC` | `0C11BEA0` `0C11BF20` `0C11CBC0` `0C11CC00` | [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelSub02` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C38956C` | `0C11CF60` `0C11CFE0` `0C11D340` `0C11D360` | [hardware/README.md](hardware/README.md) |
| `iSelSub03` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C3894DC` | `0C11D6A0` `0C11D720` `0C11DDA0` `0C11DDC0` | [hardware/README.md](hardware/README.md) |
| `iSelSub0302` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C38944C` | `0C11E1E0` `0C11E260` `0C11EEE0` `0C11EF00` | [hardware/README.md](hardware/README.md) |
| `iSelSub0303` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C3893BC` | `0C11F380` `0C11F400` `0C11FB60` `0C11FB80` | [hardware/README.md](hardware/README.md) |
| `iSelSub04` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C38932C` | `0C120000` `0C120080` `0C120C00` `0C120C40` | [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelSub0402` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C38929C` | `0C120FC0` `0C121040` `0C121500` `0C121520` | [sequence/STARTS.md](sequence/STARTS.md) |
| `iSelSub05` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C38920C` | `0C121880` `0C121900` `0C121F80` `0C121FA0` | [hardware/README.md](hardware/README.md) |
| `iSelSub10` | `LSeqNode`, `iSeqNode`, `LSeqList`, `iSelSub` | `0C38917C` | `0C1222E0` `0C122360` `0C123200` `0C123400` | [sequence/STARTS.md](sequence/STARTS.md), [cards/counter.h](cards/counter.h) |
| `iSelView` | `LView` | `0C388E44` | `0C233DC0` `0C1121C0` `0C112220` | [panels3d/README.md](panels3d/README.md) |
| `iSelVsConfirm` | `iSelCmn`, `LSeqNode` | `0C38A4F4` | `0C139100` `0C1394A0` `0C1391A0` `0C139380` `0C1399A0` | [versus/opening.h](versus/opening.h), [versus/pages.h](versus/pages.h) |
| `iSelVsMain` | `iSelMain` | `0C38A40C` | `0C235360` `0C135A00` | [sequence/selection_flow.h](sequence/selection_flow.h) |
| `iSelVsSub04` | `iSelSub04` | `0C38A37C` | `0C235420` `0C136600` |  |
| `iSelVsWait` | `LSeqNode` | `0C38A46C` | `0C139D80` `0C139E80` `0C13A880` `0C13AD60` | [sequence/STARTS.md](sequence/STARTS.md), [versus/opening.h](versus/opening.h) |
| `iWheelEquip` | `iResultEquip` | `0C388FE4` | `0C117E20` `0C117B60` `0C117F40` `0C118100` | [panels/README.md](panels/README.md), [panels/parts.h](panels/parts.h) |

## Developer menus and values

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `CSpriteViewer` | `CAObserver`, `LSeqNode` | `0C38AAB4` | `0C147CC0` `0C146A40` `0C146E20` `0C1473C0` `0C147BE0` | [devtools/README.md](devtools/README.md), [devtools/test_screens.h](devtools/test_screens.h) |
| `iMdlEdit` |  | `0C3876D4` | `0C0D7D00` `0C0D7DE0` `0C0D7E80` `0C0D7EC0` | [models/edit.h](models/edit.h), [models/README.md](models/README.md) |
| `iMdlEditVtx` | `iMdlEdit` | `0C3876A4` | `0C0D8180` `0C0D8140` `0C0D84A0` | [models/edit.h](models/edit.h) |
| `iMenuNode` | `LN2Cell` | `0C38ABD4` | `0C14E040` `0C14E0E0` `0C14EDA0` | [devtools/value_page.h](devtools/value_page.h) |
| `iMenuNodeOnOff` | `LN2Cell`, `iMenuNode`, `iMenuNodeS` | `0C38AB84` | `0C14E6E0` |  |
| `iMenuNodeS` | `LN2Cell`, `iMenuNode` | `0C38ABAC` | `0C14E380` `0C14E4E0` | [leftovers/README.md](leftovers/README.md) |
| `iMValue` |  | `0C387884` | `0C231920` `0C231960` `0C231980` `0C2319A0` `0C2319C0` `0C2319E0` `0C231A00` and 4 more |  |
| `iMValueF` | `iMValue` | `0C38780C` | `0C0D9180` `0C0D9200` `0C0D9260` `0C0D9280` `0C0D92A0` `0C0D92E0` `0C0D9320` | [devtools/value_page.h](devtools/value_page.h), [devtools/README.md](devtools/README.md) |
| `iMValueI` | `iMValue` | `0C38771C` | `0C0D9840` `0C0D98C0` `0C0D9920` `0C0D9940` `0C0D9960` `0C0D99A0` `0C0D99E0` | [devtools/value_page.h](devtools/value_page.h), [devtools/README.md](devtools/README.md) |
| `iMValueU` | `iMValue` | `0C387794` | `0C0D94E0` `0C0D9560` `0C0D95C0` `0C0D95E0` `0C0D9600` `0C0D9640` `0C0D9680` | [devtools/value_page.h](devtools/value_page.h), [devtools/README.md](devtools/README.md) |
| `iUserTest3` | `LSeqNode` | `0C38ACBC` | `0C151B80` `0C1517C0` `0C151960` `0C151A00` | [devtools/README.md](devtools/README.md) |
| `iUserTest8` | `LSeqNode` | `0C38ACEC` | `0C152200` `0C151BC0` `0C151D60` `0C152000` | [devtools/README.md](devtools/README.md), [hardware/card_tests.h](hardware/card_tests.h) |
| `iUserTest9` | `LSeqNode` | `0C38AD1C` | `0C1527A0` `0C152220` `0C1522A0` `0C152600` | [devtools/README.md](devtools/README.md), [devtools/test_screens.h](devtools/test_screens.h) |
| `iUserTestA` | `iSelCmn`, `LSeqNode` | `0C38AD8C` | `0C152E00` `0C152BE0` `0C1527C0` `0C152BC0` `0C152C60` | [devtools/README.md](devtools/README.md) |
| `iUserTestC` | `LSeqNode` | `0C38ADBC` | `0C153160` `0C152E60` `0C152FE0` `0C153040` | [devtools/README.md](devtools/README.md) |
| `iUserTestD` | `LSeqNode` | `0C38ADEC` | `0C153560` `0C153180` `0C1531E0` `0C1534A0` | [devtools/README.md](devtools/README.md), [devtools/test_screens.h](devtools/test_screens.h) |
| `iUserTestE` | `LSeqNode` | `0C38AE1C` | `0C1536A0` `0C1536C0` `0C1539C0` `0C153A40` | [devtools/README.md](devtools/README.md), [hardware/README.md](hardware/README.md) |
| `iUserTestF` | `AVisit` | `0C38AF34` | `0C153C00` `0C153C40` `0C154CA0` `0C154F00` | [devtools/README.md](devtools/README.md), [loading/README.md](loading/README.md) |

## Everything else

| Class | Built on | Table | Own methods | Explained in |
| --- | --- | --- | --- | --- |
| `BuntaScene` | `ASysSeq`, `AVisitSub` | `0C38C914` | `0C183180` `0C182C00` `0C182E20` `0C182EC0` | [sequence/STARTS.md](sequence/STARTS.md), [bunta/bunta.h](bunta/bunta.h) |
| `CEffLeaves` |  | `0C3808BC` | `0C0208E0` `0C020C00` | [scenery/leaves.h](scenery/leaves.h) |
| `CEvent` | `LN2Cell` | `0C3872A4` | `0C0C4EE0` `0C0C4F40` |  |
| `CLiveCamMgr` | `CCamMgr` | `0C386E6C` | `0C0AC2C0` `0C0ACB20` `0C0ACBA0` `0C0AC340` `0C0AC440` `0C0AC780` `0C0AC5E0` and 2 more | [devtools/camera_shots.h](devtools/camera_shots.h), [devtools/README.md](devtools/README.md) |
| `CSample5` | `LEvent` | `0C388594` | `0C0FB8A0` `0C0FB8E0` |  |
| `CSampleCamera` |  | `0C38116C` | `0C0331C0` |  |
| `GACar` | `Drawable`, `AModel` | `0C380C64` | `0C026D80` `0C029BC0` `0C026640` `0C02A9E0` | [cars/README.md](cars/README.md), [cars/car_drawn.h](cars/car_drawn.h) |
| `GridInfo` |  | `0C3874FC` | `0C0D2260` |  |
| `GridObj` |  | `0C3874E4` | `0C0D1840` |  |
| `hBuntaLost` | `iRivalAfter` | `0C38C7C4` | `0C2382C0` `0C182A60` `0C182B20` | [sequence/STARTS.md](sequence/STARTS.md), [bunta/bunta.h](bunta/bunta.h) |
| `hBuntaWon` | `iRivalAfter` | `0C38C86C` | `0C238220` `0C182760` `0C182840` | [bunta/bunta.h](bunta/bunta.h), [sequence/STARTS.md](sequence/STARTS.md) |
| `iADemo` | `LSeqNode` | `0C38816C` | `0C0E1D80` `0C0E2560` `0C0E3260` `0C0E4740` `0C0E31A0` `0C2223A0` `0C0E49A0` and 4 more | [attract/SHOW.md](attract/SHOW.md), [attract/scenes.h](attract/scenes.h) |
| `iAdvScene` | `AAdvSubSeq`, `LSeqNode`, `iADemo`, `iRecordScene` | `0C387D6C` | `0C232DE0` `0C0E6280` `0C0E6FC0` `0C0E7E40` `0C0E5B60` `0C0E7D40` `0C0E6FA0` and 8 more | [attract/SHOW.md](attract/SHOW.md), [effects/LIGHT_TRAILS.md](effects/LIGHT_TRAILS.md) |
| `iClossFade` | `iMdlEdit` | `0C386F5C` | `0C0B3600` |  |
| `iConquer` |  | `0C38722C` | `0C0C1D20` | [devtools/README.md](devtools/README.md) |
| `iCrsNavi` |  | `0C387244` | `0C0C2D60` |  |
| `iDiskBrake` | `iMdlEdit` | `0C38725C` | `0C0C3A60` `0C0C3B40` |  |
| `iEndingScene` | `ASysSeq`, `AVisitSub`, `LSeqNode`, `iADemo`, `iRecordScene` | `0C387EBC` | `0C232A00` `0C0EA9C0` `0C0EB2C0` `0C0EBDA0` `0C0EB220` `0C0EA9A0` `0C0EC000` and 4 more | [attract/SHOW.md](attract/SHOW.md), [loading/README.md](loading/README.md) |
| `iFader` |  | `0C3872C4` | `0C0C5180` |  |
| `iGameOver` |  | `0C3873DC` | `0C0CFEE0` |  |
| `iGasStand` | `AAdvSubSeq` | `0C3874AC` | `0C0D0340` `0C0D0440` `0C0D0D20` `0C0D0BE0` | [attract/petrol_station.h](attract/petrol_station.h), [attract/SHOW.md](attract/SHOW.md) |
| `iHLLeaf` | `LN2Cell` | `0C38752C` | `0C0D3FC0` |  |
| `iLeafMgr` |  | `0C3875BC` | `0C0D48A0` |  |
| `iLightObj` | `iMdlEditVtx` | `0C38760C` | `0C0D5020` `0C0D50A0` | [cars/headlights.h](cars/headlights.h) |
| `iLightObjWall` | `iMdlEditVtx`, `iLightObj` | `0C3875D4` | `0C0D55A0` `0C0D5620` | [cars/headlights.h](cars/headlights.h) |
| `iList` | `LN2List` | `0C387644` | `0C0D5A40` |  |
| `iModel` | `AObjTag` | `0C387704` | `0C0D8A20` |  |
| `iPath` |  | `0C387ACC` | `0C0DED80` |  |
| `iRaceCamera` | `LN2Cell`, `CCamera` | `0C386CDC` | `0C0A3980` `0C09DA80` `0C09D7C0` `0C09DB20` `0C09DBC0` `0C0A3A00` `0C0A3A40` and 3 more | [camera/camera.h](camera/camera.h), [camera/shots.h](camera/shots.h) |
| `iRampoly` |  | `0C387AE4` | `0C0DF120` |  |
| `iReplayScene` | `AAdvSubSeq`, `LSeqNode`, `iADemo`, `iRecordScene` | `0C38801C` | `0C0E8820` `0C0E8C00` `0C0E8F60` `0C0E9200` `0C0E8900` `0C0E9140` `0C0EBF60` and 4 more | [attract/SHOW.md](attract/SHOW.md), [loading/README.md](loading/README.md) |
| `iRMList` |  | `0C3884DC` | `0C0F4AA0` |  |
| `iSeqNode` | `LSeqNode` | `0C383C04` | `0C22BBA0` |  |
| `iTag` | `LN2Cell` | `0C38A79C` | `0C2356A0` |  |
| `iTagList` | `LN2List` | `0C38A7B4` | `0C2359E0` |  |
| `iTestRun` | `ARaceResultCatchIF`, `LSeqNode`, `iSeqNode` | `0C38AC14` | `0C14FD40` `0C14F1A0` `0C14F220` `0C14F9C0` `0C14FBC0` | [devtools/README.md](devtools/README.md), [devtools/test_screens.h](devtools/test_screens.h) |
| `iTimeNode` | `LN2Cell` | `0C386E54` | `0C0AE5E0` |  |
| `iVtr` |  | `0C38AF9C` | `0C1574C0` |  |
| `KLHeap` | `LHeap` | `0C38097C` | `0C228700` |  |
| `LApplication` | `LGame` | `0C38084C` | `0C0206C0` `0C0206E0` | [startup/README.md](startup/README.md), [startup/program.h](startup/program.h) |
| `LEvent` | `LN2Cell` | `0C3808DC` | `0C021280` |  |
| `LGame` | `LSeqList` | `0C3808FC` | `0C021420` `0C021440` `0C021580` `0C021860` `0C0218E0` | [hardware/diagnostics.h](hardware/diagnostics.h), [hardware/README.md](hardware/README.md) |
| `LHeap` |  | `0C380834` | `0C0201C0` |  |
| `LN2Base` |  | `0C380964` | `0C0219C0` |  |
| `LN2Cell` |  | `0C380994` | `0C021D40` |  |
| `LN2Heap` |  | `0C3809AC` | `0C021E40` |  |
| `LN2List` |  | `0C3809C4` | `0C022300` `0C022360` `0C022380` `0C0223A0` `0C0223C0` `0C022400` `0C022440` |  |
| `LRTexView` | `LView` | `0C380A54` | `0C023120` `0C0231A0` | [display/README.md](display/README.md) |
| `LSeqList` | `LSeqNode`, `iSeqNode` | `0C380A84` | `0C023360` `0C023380` `0C0233E0` `0C0223A0` `0C023440` `0C022400` `0C022440` and 4 more | [sequence/STARTS.md](sequence/STARTS.md) |
| `LSeqNode` | `LN2Cell` | `0C380ACC` | `0C0236E0` `0C023700` `0C023720` `0C023740` |  |
| `LView` | `LN2List`, `LN2Cell` | `0C380B44` | `0C0240A0` `0C024240` `0C024280` `0C024100` `0C024200` `0C024220` | [display/README.md](display/README.md), [hardware/README.md](hardware/README.md) |
| `mBuntaChallengeTest` | `AVisit` | `0C38EC44` | `0C1B1FA0` `0C1B1FE0` `0C1B2D20` `0C1B2F40` | [devtools/README.md](devtools/README.md), [loading/README.md](loading/README.md) |
| `mBuntaSelectCondition` | `ASysSeq`, `AVisitSub` | `0C38EB9C` | `0C1B2F60` `0C1B2FC0` `0C1B3000` `0C1B35A0` | [devtools/conditions.h](devtools/conditions.h), [devtools/README.md](devtools/README.md) |
| `SampleUserSeq` | `LSeqNode` | `0C38BB54` | `0C16EBC0` `0C16EBE0` `0C16EC00` `0C16EC60` | [devtools/README.md](devtools/README.md) |
| `SelectCondition` | `ASysSeq`, `AVisitSub` | `0C38AE8C` | `0C154F20` `0C154F80` `0C154FC0` `0C155FA0` | [devtools/conditions.h](devtools/conditions.h), [devtools/README.md](devtools/README.md) |
| `TestUserSeq` | `LSeqNode` | `0C38C26C` | `0C176D00` `0C176D20` `0C176DE0` `0C176F60` | [devtools/test_screens.h](devtools/test_screens.h) |
| `yEngineTest` | `ARaceResultCatchIF`, `LSeqNode`, `iSeqNode` | `0C38F2C4` | `0C1BD060` `0C1BCAE0` `0C1BCB60` `0C1BCB80` `0C1BCFE0` | [devtools/README.md](devtools/README.md), [devtools/test_screens.h](devtools/test_screens.h) |
