# Names Sega gave

The program was built without the names of its routines, but the programmers left messages for themselves in it. In the finished game the routine that would print them does nothing; the texts are still there. Some name the
method they stand in: `iSelSub(SeqID=%d)::Init`. Those are **the original names**. Together with the class names ([CLASSES.md](CLASSES.md)) they give more: in C++ a method that replaces an inherited one must have the same name.
All 198 parts of the game that take turns are built on `LSeqNode`, whose methods are its destructor, `Init`, `Exec` and `Exit`, in that order, as the messages of `iSelSub`, `D2S_SelWait`, `krModeSelectMain`, `AResultTA`,
`AContinueTA` and `ARace` show. So the second method in the table of every such class is its `Init`, and so on.

What we call *open*, *step* and *close* in this folder is `Init`, `Exec` and `Exit` at Sega. Names of everything else here are ours.

## Methods named by a message

| Address | Sega's name | Explained in |
| --- | --- | --- |
| `0C029BC0` | `GACar::CheckLoadBG` | [cars/ready.h](cars/ready.h) |
| `0C03A900` | `ACourse::Release` |  |
| `0C042700` | `ACrsFactory::Create` | [scenery/course_view.h](scenery/course_view.h) |
| `0C0584A0` | `AModel::Load` | [models/model_set.h](models/model_set.h) |
| `0C059F80` | `ANaomi::Reset` |  |
| `0C05B680` | `ARaceStandby::init` |  |
| `0C05BBE0` | `ARaceCountdown::init` | [loading/race.h](loading/race.h) |
| `0C05CE60` | `ARaceFinish::SetResult` | [rules/finish.h](rules/finish.h) |
| `0C05FAE0` | `ARace::Init` | [loading/README.md](loading/README.md) |
| `0C07D5C0` | `AResultTA::Init` | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C07E7E0` | `ARegistTA::update` | [time_attack/time_attack.h](time_attack/time_attack.h) |
| `0C081060` | `AContinueTA::Exec` | [credits/credits.h](credits/credits.h) |
| `0C0D8A80` | `iModel::load` | [models/model_file.h](models/model_file.h) |
| `0C0F5720` | `iRivalScroll::iRivalScroll` |  |
| `0C119100` | `iSelMain01::iSelMain01` |  |
| `0C119260` | `iSelMain01::~iSelMain01` |  |
| `0C119F60` | `iSelMain0102::iSelMain0102` |  |
| `0C11A0C0` | `iSelMain0102::~iSelMain0102` |  |
| `0C11A2C0` | `iSelMain02::iSelMain02` |  |
| `0C11A420` | `iSelMain02::~iSelMain02` |  |
| `0C1416A0` | `iSndMgr::ChangeSndSeq` | [hardware/sound.h](hardware/sound.h) |
| `0C145220` | `iSprPol::init` |  |
| `0C145420` | `iSprPol::iSprPol` |  |
| `0C1462E0` | `iSprPolDelayed::Release` |  |
| `0C146360` | `iSprPolDelayed::init` |  |
| `0C1601E0` | `ChaApp::Initialize` | [UNUSED.md](UNUSED.md) |
| `0C1602C0` | `ChaApp::Exec` |  |
| `0C160900` | `ChaAdvState::QuerySession` |  |
| `0C160D80` | `ChaGameState::OnSession` |  |
| `0C1617E0` | `ChaState::HostIsDetermined` |  |
| `0C161820` | `ChaState::OnSession` |  |
| `0C161840` | `ChaState::FinishSession` |  |
| `0C1618A0` | `ChaGameState::HostIsDetermined` |  |
| `0C1618C0` | `ChaGameState::FinishSession` |  |
| `0C162620` | `ambssHostNull::OpenSession` | [versus/session.h](versus/session.h) |
| `0C162720` | `ambssHostNull::CloseSession` |  |
| `0C162EE0` | `ambGuestState::Update` | [hardware/README.md](hardware/README.md) |
| `0C163CE0` | `ambSessionManager::SetGuestSession` |  |
| `0C163D40` | `ambSessionManager::AddSessionMember` |  |
| `0C164120` | `ambSessionIF::CloseHostSession` |  |
| `0C165CE0` | `D2S_CardVer2::initRatioTable` | [cards/old_formats.h](cards/old_formats.h) |
| `0C1763A0` | `D2S_SelWait::Init` | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1767A0` | `D2S_SelWait::Exec` |  |
| `0C176940` | `D2S_SelWait::Draw` | [panels3d/small_pages.h](panels3d/small_pages.h) |
| `0C1832A0` | `HBuntaSelCrs::HBuntaSelCrs` |  |
| `0C183CE0` | `HBuntaSelCrs::Init` | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1848C0` | `HBunta::HBunta` |  |
| `0C186400` | `HSelectBuntaCrs::Init` | [panels3d/README.md](panels3d/README.md) |
| `0C1871C0` | `HRaceBunta::Create` | [sequence/race_part.h](sequence/race_part.h) |
| `0C1AA280` | `D3H_CardVer3::initRatioTable` |  |
| `0C1AE7E0` | `d3t_PartsCrsDisp::d3t_PartsCrsDisp` |  |
| `0C1AF420` | `d3t_PartsCrsDisp::~d3t_PartsCrsDisp` |  |
| `0C1B03E0` | `d3t_PartsCrsDisp2::d3t_PartsCrsDisp2` |  |
| `0C1B06C0` | `d3t_PartsCrsDisp2::~d3t_PartsCrsDisp2` |  |
| `0C1B0800` | `d3t_PartsCrsDisp::InitPosCursor` | [panels3d/tuning.h](panels3d/tuning.h) |
| `0C1B0AE0` | `d3t_NameEntryDisp::d3t_NameEntryDisp` |  |
| `0C1B11A0` | `d3t_NameEntryDisp::~d3t_NameEntryDisp` |  |
| `0C1B1920` | `d3t_NameEntryDisp2::d3t_NameEntryDisp2` |  |
| `0C1B1C00` | `d3t_NameEntryDisp2::~d3t_NameEntryDisp2` |  |
| `0C1BAD40` | `krSelMgr::createInstance` | [story/SCREENS.md](story/SCREENS.md) |
| `0C1BAEC0` | `krSelMgr::releaseInstance` |  |
| `0C1BB480` | `krSelMgr::internalLoadModel` | [loading/scenes.h](loading/scenes.h) |
| `0C1BB640` | `krSelMgr::internalUnloadModel` | [loading/scenes.h](loading/scenes.h) |
| `0C1BB720` | `krSelMgr::loadModel` | [loading/scenes.h](loading/scenes.h) |
| `0C1BB780` | `krSelMgr::unloadModel` | [loading/scenes.h](loading/scenes.h) |
| `0C1BB860` | `krSelMgr::delayAll` | [loading/scenes.h](loading/scenes.h) |
| `0C1BBD40` | `krPane::Exit` |  |
| `0C1BC580` | `krSelSub::Init` |  |
| `0C1BC5E0` | `krSelSub::Exit` | [sequence/STARTS.md](sequence/STARTS.md) |
| `0C1BC7E0` | `krModeSelectMain::Init` | [devtools/README.md](devtools/README.md) |
| `0C1BC8C0` | `krModeSelectMain::Exit` | [devtools/README.md](devtools/README.md) |

## Init, Exec, Exit, Draw

`Draw` is known from the message `D2S_SelWait::Draw()`; it is the fourth method of the menus built on `iSelCmn`. An empty place means the class inherits that method or it does nothing.

| Class | Init | Exec | Exit | Draw |
| --- | --- | --- | --- | --- |
| `AAdvertise` | `0C02C840` | `0C02CA00` | `0C02D7A0` |  |
| `AAdvRanking` | `0C02EA60` | `0C02F1C0` | `0C02F7A0` |  |
| `AAdvWait` | `0C02FC80` | `0C030040` | `0C030140` |  |
| `AAwaiting` | `0C030920` | `0C030E80` | `0C031100` |  |
| `ACardClean` | `0C035760` | `0C0357A0` | `0C035940` |  |
| `ACarViewer` | `0C036DE0` | `0C037220` | `0C037720` |  |
| `ACaution` | `0C0398E0` | `0C039BC0` | `0C039D40` |  |
| `ACheckTA` | `0C07E2A0` | `0C07E300` | `0C07E500` |  |
| `AContinueEC` | `0C16AF60` | `0C16AFA0` | `0C16B620` |  |
| `AContinueTA` | `0C07FDA0` | `0C081060` | `0C081620` |  |
| `ADemo` | `0C044B40` | `0C045440` | `0C045800` |  |
| `AEjectCardTA` | `0C0818A0` | `0C081A60` | `0C081AA0` |  |
| `AFirstSync` | `0C04EAC0` | `0C04EC00` | `0C04F000` |  |
| `AGame` | `0C04F7A0` | `0C04F900` | `0C04FAE0` |  |
| `AGameMain` | `0C050B60` | `0C050D20` | `0C050FE0` |  |
| `AGameOverTA` | `0C081D60` | `0C081F40` | `0C081FE0` |  |
| `AHosting` | `0C051800` | `0C051820` | `0C051840` |  |
| `AInit` | `0C051C20` | `0C051C60` | `0C051CC0` |  |
| `AiRivalScene` | `0C051CE0` | `0C051EE0` | `0C051F80` |  |
| `AiSelVsMain` | `0C0522A0` | `0C052300` | `0C052360` |  |
| `ALinkSeq` | `0C055920` | `0C0559E0` | `0C055B40` |  |
| `ALoadTACrs` | `0C07C0A0` | `0C07C2E0` | `0C07C540` |  |
| `AMiddleSeq` | `0C056A20` | `0C056D80` | `0C0570C0` |  |
| `ANameEntry` | `0C059240` | `0C059BA0` | `0C059C00` |  |
| `APasswordTA` | `0C07F860` | `0C07FA40` | `0C07FAC0` |  |
| `ARace` | `0C05FAE0` | `0C05FDC0` | `0C0600E0` |  |
| `ARaceCountdown` |  | `0C05BE00` | `0C05BEC0` |  |
| `ARaceEffect` | `0C05D120` | `0C05D180` | `0C05D200` |  |
| `ARaceFinish` | `0C05C280` | `0C05C4A0` | `0C05CC60` |  |
| `ARaceMain` | `0C05BEE0` | `0C05C040` | `0C05C260` |  |
| `ARaceStandby` |  | `0C05B760` | `0C05BBC0` |  |
| `ARaceTA` | `0C07CA40` | `0C07CB00` | `0C07CB60` |  |
| `ARankinTA` | `0C07EE00` | `0C07F340` | `0C07F520` |  |
| `ARegistTA` | `0C07E780` |  | `0C07EB80` |  |
| `ARelay` | `0C06E1A0` | `0C06EC00` | `0C06EDA0` |  |
| `AReplay` | `0C046980` | `0C046B40` | `0C046BC0` |  |
| `AResultExTA` | `0C0822C0` | `0C0829E0` | `0C082BA0` |  |
| `AResultTA` | `0C07D5C0` | `0C07D960` | `0C07DB20` |  |
| `ARivalRace` | `0C090960` | `0C0909A0` | `0C090A00` |  |
| `ARossoLogo` | `0C073660` | `0C073960` | `0C073B00` |  |
| `ASegaLogo` | `0C0743A0` | `0C0746E0` | `0C0748E0` |  |
| `ASelect` | `0C075920` | `0C075940` | `0C0759A0` |  |
| `ASelectTACrs` | `0C07B7E0` | `0C07BD60` | `0C07BDC0` |  |
| `ASingleSeq` | `0C076980` | `0C076A40` | `0C076B40` |  |
| `ASsnClose` | `0C077860` | `0C077880` | `0C0778C0` |  |
| `ASSNCloseTA` | `0C07D0E0` | `0C07D140` | `0C07D1A0` |  |
| `ATestMenu` | `0C078F00` | `0C078F40` | `0C079060` |  |
| `ATimeAttack` | `0C07A9C0` | `0C07AB60` | `0C07B020` |  |
| `ATitle1` | `0C083000` | `0C083340` | `0C083680` |  |
| `ATitleMain` | `0C0838E0` | `0C083DC0` | `0C083EA0` |  |
| `AUserSeq` | `0C087860` | `0C087880` | `0C087980` |  |
| `AVersus` | `0C088F60` | `0C089140` | `0C089520` |  |
| `AVersusConfirm` | `0C08A8A0` | `0C08AD00` | `0C08ADE0` |  |
| `AVersusCourseLoading` | `0C08B0E0` | `0C08B500` | `0C08B940` |  |
| `AVersusEjectCard` | `0C08C520` | `0C08C680` | `0C08C700` |  |
| `AVersusEnemyInfo` | `0C08A380` | `0C08A580` | `0C08A620` |  |
| `AVersusGameOver` | `0C08C980` | `0C08CB20` | `0C08CC20` |  |
| `AVersusRace` | `0C08BE20` | `0C08BE80` | `0C08BEE0` |  |
| `AVersusSelect` | `0C0899A0` | `0C089B60` | `0C089BC0` |  |
| `AVersusSSNClose` | `0C08C280` | `0C08C420` | `0C08C4A0` |  |
| `AVersusWaiting` | `0C089E40` | `0C08A040` | `0C08A100` |  |
| `AVisit` | `0C08E1C0` | `0C08E400` | `0C08E900` |  |
| `AVisitActionSelect` | `0C0945E0` | `0C094600` | `0C094720` |  |
| `AVisitBuyCard` | `0C094F60` | `0C094F80` | `0C095000` |  |
| `AVisitConquestPass` | `0C092A00` | `0C092A20` | `0C092AA0` |  |
| `AVisitContinue` | `0C092E60` | `0C092E80` | `0C092FA0` |  |
| `AVisitCourseLoading` | `0C08FE00` | `0C090040` | `0C090300` |  |
| `AVisitEjectCard` | `0C095020` | `0C095180` | `0C0951C0` |  |
| `AVisitEnding` | `0C094AE0` | `0C094B00` | `0C094B80` |  |
| `AVisitGameOver` | `0C0955E0` | `0C095780` | `0C095820` |  |
| `AVisitResult` | `0C095880` | `0C0958A0` | `0C0958C0` |  |
| `AVisitRivalAppear` | `0C08F5A0` | `0C08F780` | `0C08F8C0` |  |
| `AVisitRivalChallenge1` | `0C093360` | `0C093380` | `0C093400` |  |
| `AVisitRivalChallenge2` | `0C0937E0` | `0C0939C0` | `0C093AC0` |  |
| `AVisitRivalChallenge3` | `0C093EE0` | `0C0940C0` | `0C0941E0` |  |
| `AVisitRivalLost` | `0C092300` | `0C092520` | `0C092600` |  |
| `AVisitRivalWon` | `0C091C00` | `0C091E20` | `0C091EE0` |  |
| `AVisitSelect` | `0C08EF60` | `0C08F100` | `0C08F160` |  |
| `AVisitSSNClose` | `0C090EC0` | `0C090EE0` | `0C090F40` |  |
| `AWarningSeq` | `0C095D40` | `0C095D80` | `0C095E60` |  |
| `BuntaScene` | `0C182C00` | `0C182E20` | `0C182EC0` |  |
| `ChaApp` |  | `0C1602C0` |  |  |
| `CSpriteViewer` | `0C146E20` | `0C1473C0` | `0C147BE0` |  |
| `D2S_EnemyInfo` | `0C1685A0` | `0C169620` | `0C169800` | `0C169AE0` |
| `D2S_EquipCar` | `0C16A740` | `0C16ABE0` | `0C16AD20` |  |
| `D2S_Interrupt` | `0C16C4A0` | `0C16C860` | `0C16C8C0` |  |
| `D2S_SelChallenge` | `0C16F2E0` | `0C16F640` | `0C16F9E0` | `0C16FAA0` |
| `D2S_SelColor` | `0C1703C0` | `0C170C40` | `0C171300` | `0C170FC0` |
| `D2S_SelMain00` | `0C172FC0` | `0C118F60` | `0C119040` |  |
| `D2S_SelPreWait` | `0C175B60` | `0C175BA0` | `0C175DA0` | `0C175D80` |
| `D2S_SelReceive` | `0C171E20` | `0C172880` | `0C172D80` | `0C172A80` |
| `D2S_SelSub02` | `0C175100` | `0C175460` | `0C1754A0` |  |
| `D2S_SelSubChallenge` | `0C173D20` | `0C1744E0` | `0C174520` |  |
| `D2S_SelSubReceive` | `0C1749A0` | `0C174CE0` | `0C174D20` |  |
| `D2S_SelSubWait` | `0C1735E0` | `0C173940` | `0C173980` |  |
| `D2S_SelWait` | `0C1763A0` | `0C1767A0` | `0C176AA0` | `0C176940` |
| `D2S_VersusContinue` | `0C178360` | `0C179500` | `0C179CE0` |  |
| `D2S_VersusEnemyInfo` | `0C17ABA0` | `0C17AC00` | `0C17AD00` | `0C17AD40` |
| `D2S_VersusLoserWait` | `0C17A1A0` | `0C17A500` | `0C17A6A0` |  |
| `D2S_VersusResult` | `0C1778A0` | `0C1778C0` | `0C1778E0` |  |
| `d3h_BGMListDisp` |  |  |  | `0C19A220` |
| `d3h_CourseListDisp` |  |  |  | `0C199F60` |
| `d3h_CourseSelectBuntaDisp` |  |  |  | `0C19A980` |
| `d3h_CourseSelectCmnDisp` |  |  |  | `0C194AE0` |
| `d3h_CourseSelectKSDisp` |  |  |  | `0C195780` |
| `d3h_CourseSelectTADisp` |  |  |  | `0C195CA0` |
| `d3h_KS_RivalSelectDisp` |  |  |  | `0C196BE0` |
| `d3h_ModeSelectDisp` |  |  |  | `0C193740` |
| `d3h_TA_BestTimeDisp` |  |  |  | `0C199B20` |
| `d3h_TA_RouteSelectDisp` |  |  |  | `0C197E00` |
| `d3h_TA_TimeZoneSelectDisp` |  |  |  | `0C1992E0` |
| `d3h_TA_WeatherSelectDisp` |  |  |  | `0C198880` |
| `d3t_NameEntryDisp` |  |  |  | `0C1B1300` |
| `d3t_NameEntryDisp2` |  |  |  | `0C1B1CA0` |
| `d3t_PartsCrsDisp` |  |  |  | `0C1AF680` |
| `d3t_PartsCrsDisp2` |  |  |  | `0C1B0760` |
| `enRating` | `0C1CD8E0` | `0C1CDC80` | `0C1CDE40` |  |
| `enRating2` | `0C1CE0A0` | `0C1CE3E0` | `0C1CE5A0` |  |
| `HBunta` | `0C185B00` | `0C185C60` | `0C185F60` |  |
| `hBuntaLost` | `0C182A60` | `0C182B20` | `0C0F07C0` |  |
| `HBuntaSelCrs` | `0C183CE0` | `0C184240` | `0C184780` | `0C1846E0` |
| `hBuntaWon` | `0C182760` | `0C182840` |  |  |
| `HContinueBunta` | `0C1884C0` | `0C188F60` | `0C189380` |  |
| `HEjectCardBunta` | `0C189580` | `0C189740` | `0C189780` |  |
| `HGameOverBunta` | `0C189A40` | `0C189C20` | `0C189CC0` |  |
| `HLecture` | `0C18ACE0` | `0C18D880` | `0C18FBE0` |  |
| `HLoadBuntaCrs` | `0C1869C0` | `0C186C00` | `0C186E60` |  |
| `HRaceBunta` | `0C1874C0` | `0C187580` | `0C1875E0` |  |
| `HResultBunta` | `0C18A760` | `0C18A780` | `0C18A7A0` |  |
| `HResultExBunta` | `0C189F80` | `0C18A480` | `0C18A640` |  |
| `HSelectBuntaCrs` | `0C186400` | `0C186620` | `0C186680` |  |
| `HSSNCloseBunta` | `0C187960` | `0C1879C0` | `0C187A20` |  |
| `iADemo` | `0C0E2560` | `0C0E3260` | `0C0E4740` |  |
| `iCamAplMgr` | `0C0B4260` | `0C0B4280` | `0C0B44E0` |  |
| `iEndingScene` | `0C0EA9C0` | `0C0EB2C0` | `0C0EBDA0` |  |
| `iGasStand` | `0C0D0440` | `0C0D0D20` | `0C0D0BE0` |  |
| `iReplayScene` | `0C0E8C00` | `0C0E8F60` | `0C0E9200` |  |
| `iRivalAfter` | `0C0EF620` | `0C0F0560` |  |  |
| `iRivalLost` | `0C0F1A40` | `0C0F2240` |  |  |
| `iRivalScene` | `0C0F8B00` | `0C0FAD60` | `0C0FAAC0` | `0C0FB0C0` |
| `iRivalWon` | `0C0F0B40` | `0C0F12A0` |  |  |
| `iSelCar` | `0C12DC60` | `0C12E520` | `0C12EE00` | `0C12EB20` |
| `iSelCardBuy` | `0C100420` | `0C102B80` | `0C1030A0` | `0C102F40` |
| `iSelCardCheck` | `0C109A40` | `0C10C6C0` | `0C10CA40` | `0C10CE60` |
| `iSelCardIn` | `0C0FC140` | `0C0FE660` | `0C0FF040` | `0C0FEEC0` |
| `iSelCardInfo` | `0C0FF6E0` | `0C0FF700` | `0C0FF740` | `0C0FF720` |
| `iSelCardRenew` | `0C1037E0` | `0C104E40` | `0C1057E0` | `0C105560` |
| `iSelCardSucceed` | `0C105F20` | `0C107A60` | `0C108340` | `0C108060` |
| `iSelCheck` | `0C108AE0` | `0C109520` | `0C1096E0` | `0C109680` |
| `iSelCrs` | `0C114B20` | `0C114EE0` | `0C1152C0` | `0C115160` |
| `iSelEnd` | `0C123A60` | `0C123AA0` | `0C123AC0` |  |
| `iSelGameMode` | `0C1259C0` | `0C125F40` | `0C1262C0` | `0C1261C0` |
| `iSelMain` | `0C118F20` |  |  |  |
| `iSelMain01` | `0C1192E0` |  |  |  |
| `iSelMain0102` | `0C11A140` |  |  |  |
| `iSelMain02` | `0C11A4A0` |  |  |  |
| `iSelMainAfter` | `0C11A780` |  |  |  |
| `iSelMaker` | `0C12C800` | `0C12CCC0` | `0C12D100` | `0C12CFA0` |
| `iSelMission` | `0C124440` | `0C1249A0` | `0C124E60` | `0C124C80` |
| `iSelName` | `0C126C20` | `0C1281E0` | `0C1287C0` | `0C128500` |
| `iSelOptCrs` | `0C129CC0` | `0C12AD80` | `0C12BC80` | `0C12BA00` |
| `iSelPassword` | `0C12F560` | `0C1307E0` | `0C130D40` | `0C130980` |
| `iSelRenewCardCheck` | `0C10EBC0` | `0C10ECC0` | `0C10EC60` | `0C10EE60` |
| `iSelRival` | `0C131AE0` | `0C1320C0` | `0C1324C0` | `0C132380` |
| `iSelSave` | `0C132C20` | `0C132F40` | `0C133180` | `0C133100` |
| `iSelSaveCheck` | `0C10E700` | `0C10E760` | `0C10E7C0` | `0C10E800` |
| `iSelSeq` | `0C133640` | `0C1336C0` | `0C133720` |  |
| `iSelSub` | `0C11B560` | `0C11B900` | `0C11BA00` |  |
| `iSelSub01` | `0C11BF20` | `0C11CBC0` | `0C11CC00` |  |
| `iSelSub02` | `0C11CFE0` | `0C11D340` | `0C11D360` |  |
| `iSelSub03` | `0C11D720` | `0C11DDA0` | `0C11DDC0` |  |
| `iSelSub0302` | `0C11E260` | `0C11EEE0` | `0C11EF00` |  |
| `iSelSub0303` | `0C11F400` | `0C11FB60` | `0C11FB80` |  |
| `iSelSub04` | `0C120080` | `0C120C00` | `0C120C40` |  |
| `iSelSub0402` | `0C121040` | `0C121500` | `0C121520` |  |
| `iSelSub05` | `0C121900` | `0C121F80` | `0C121FA0` |  |
| `iSelSub10` | `0C122360` | `0C123200` | `0C123400` |  |
| `iSelTACrs` | `0C135300` | `0C135620` | `0C135880` | `0C1356C0` |
| `iSelVsConfirm` | `0C1391A0` | `0C139380` | `0C1399A0` | `0C1394A0` |
| `iSelVsCrs` | `0C1375E0` | `0C138540` | `0C138C80` | `0C138AE0` |
| `iSelVsWait` | `0C139E80` | `0C13A880` | `0C13AD60` |  |
| `iTestRun` | `0C14F220` | `0C14F9C0` | `0C14FBC0` |  |
| `iUserTestA` | `0C1527C0` | `0C152BC0` | `0C152C60` | `0C152BE0` |
| `iUserTestF` | `0C153C40` | `0C154CA0` | `0C154F00` |  |
| `krCarSelectDisp` |  |  |  | `0C1B49E0` |
| `krCarSelectDisp2` |  |  |  | `0C1B6020` |
| `krEmblemListDisp` |  |  |  | `0C1B68E0` |
| `krMakerSelectDisp` |  |  |  | `0C1B7100` |
| `krMissionSelectDisp` |  |  |  | `0C1B7CC0` |
| `krModeSelectMain` | `0C1BC7E0` | `0C1BC880` | `0C1BC8C0` |  |
| `krPane` |  |  | `0C1BBD40` |  |
| `krSelCmn` |  |  |  | `0C1B8FE0` |
| `krSelPane` | `0C1BC220` | `0C1BC260` | `0C1BC2A0` |  |
| `krSelSub` | `0C1BC580` | `0C1BC5C0` | `0C1BC5E0` |  |
| `mBuntaChallengeTest` | `0C1B1FE0` | `0C1B2D20` | `0C1B2F40` |  |
| `mBuntaSelectCondition` | `0C1B2FC0` | `0C1B3000` | `0C1B35A0` |  |
| `SelectCondition` | `0C154F80` | `0C154FC0` | `0C155FA0` |  |
| `yEngineTest` | `0C1BCB60` | `0C1BCB80` | `0C1BCFE0` |  |

## Source files

These files are named in messages, with the routines that name them. The addresses rise with the names of the files, first `a_...`, then those beginning with `i` and other letters, so the linker got the files sorted by name, folder by folder; a routine
without a message probably lies in the file of its neighbours (?).

| File | Routines |
| --- | --- |
| `a_race.c` | `0C03CC20` |
| `a_game.cc` | `0C04F7A0` |
| `a_gamemain.cc` | `0C050B60`, `0C050D20`, `0C050FE0` |
| `a_isprite.cc` | `0C052880`, `0C052E40` |
| `a_linkseq.cc` | `0C055920`, `0C055B40` |
| `a_mode.cc` | `0C057920` |
| `a_race.cc` | `0C05FAE0`, `0C061B00` |
| `a_select.cc` | `0C0753E0`, `0C075940` |
| `a_singleseq.cc` | `0C076980`, `0C076B80` |
| `a_timeattack.cc` | `0C07A9C0`, `0C07AB60` |
| `a_versus.cc` | `0C088F60`, `0C089140`, `0C089520` |
| `a_visit.cc` | `0C08E400` |
| `mdledit.cc` | `0C0D7D60` |
| `reccar.h` | `0C0DF420` |
| `rivalobj.cc` | `0C0F5720` |
| `src/kuro/net_game.cc` | `0C161B20`, `0C161C20`, `0C161F60` |
| `src/kuro/net_session.cc` | `0C163D40`, `0C163E00` |
| `d2h_buntaselcrs.cc` | `0C1832A0`, `0C183CE0` |
| `d2h_buntaseq.cc` | `0C1848C0` |
| `d2h_buntasubseq.cc` | `0C186400`, `0C1871C0` |

The board's libraries carry the marks of the version control system for these files: `amhard.h`, `backup.c`, `boot.c`, `comread.c`, `debug.h`, `eeprom.c`, `eeprom.h`, `getcrc.c`, `jamma.c`, `maple.c`, `maple.h`, `mapleam.h`, `nlag1.c`, `nlag1.h`, `nlam.c`, `nlam.h`, `nlasrvdt.c`, `nlcb.c`, `romread.c`, `sh4.h`, `sysreg.h`, `userbkup.c`, `usereep.c`. Some also say when they were built: libintr Ver 1.051 Nov 21 2001, libsnd Ver.1.05 Nov 21 2001, libspr Ver 0.2 Nov 21 2001.

