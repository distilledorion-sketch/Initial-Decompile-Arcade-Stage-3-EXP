# Routines nobody explains

In December 2026 420 routines that may decide something were neither described in this folder nor run by a test. All were looked at then, and most have been written out since. **None of the
177 that are left holds a rule of the game.** They are listed here so that nobody has to look again, sorted by reading, not tested.

| What they are | Routines |
| --- | ---: |
| The linked game as a text-only prototype | 43 |
| Old text-only story screens | 1 |
| Between the two cabinets: messages and waiting | 5 |
| For the developers: values and cameras changed by hand, tests | 14 |
| The older tail-lamp effect that nothing creates | 4 |
| Cameras: copying a pose, binding a car | 26 |
| Card reader and cleaning card: one command after another | 3 |
| Loading and preparing: ask for files, wait, connect them | 8 |
| Taking objects apart, filed under the wrong kind | 32 |
| Passing a call on to the part that is active | 3 |
| Reading or changing one field | 33 |
| Numbers and pictures: digits, coordinates, colours | 5 |

## The linked game as a text-only prototype

`ChaApp`, `ChaGame...`: a whole game for linked cabinets in plain text. It has a title ("INITIAL D - ARCADE STAGE", "(C)2001 ..."), a demo, joining, car choice, race, result, continue and game over, each screen only a line of text and a clock. Every step prints `DEMO : ...` for the developers. Nothing we found calls the two routines that start and run it (`0C1617A0`, `0C1617C0`). The finished game does the same with [sequence](sequence/README.md) and [versus](versus/README.md).

`0C1602C0` challenge app exec; `0C160FA0` chagame awaiting tick; `0C161600` challenge continue tick; `0C160660` chagame start;
`0C161740` challenge game over tick; `0C161120` chagame select tick; `0C161440` challenge result tick; `0C160EE0` chagame awaiting next;
`0C160CC0` challenge advertise demo tick; `0C160AA0` challenge advertise title tick; `0C1604C0` challenge advertise tick;
`0C031440` count awaiting adv nodes; `0C162080` challenge write command record; `0C1614C0` challenge result command;
`0C1613E0` challenge result enter; `0C161340` challenge race command; `0C1611C0` challenge select command; `0C1610C0` chagame select enter;
`0C160BE0` challenge advertise wait tick; `0C160B60` challenge advertise wait closed; `0C160A40` challenge advertise title enter;
`0C160980` challenge advertise sync command; `0C160900` challenge advertise accept game; `0C160720` challenge update active state;
`0C161860` challenge discard signal; `0C161700` challenge game over enter; `0C1615C0` challenge continue enter; `0C160F60` chagame awaiting enter;
`0C160E60` chagame preamble next; `0C160E20` chagame preamble tick; `0C160C80` challenge advertise demo enter;
`0C1608A0` challenge return to advertise; `0C160860` challenge install game state; `0C160820` challenge deliver command;
`0C160780` challenge game host determined; `0C1605E0` challenge install advertise state; `0C1605A0` challenge advertise receive command;
`0C160480` challenge advertise enter; `0C1603C0` challenge install mode; `0C160D60` challenge switch outer mode; `0C160D40` challenge switch substate;
`0C1608E0` challenge switch advertise state; `0C160400` challenge change mode.

## Old text-only story screens

"Rival Appear", "Rival Scene2 (PUSH START TO NEXT)", a yes/no question: they wait for START or a few seconds and go on. Forerunners of the screens in [story/SCREENS.md](story/SCREENS.md), or a shell around one race.

`0C08F5A0` visit rival appear enter.

## Between the two cabinets: messages and waiting

Open a waiting picture, wait for the partner, close it. The decisions are in [versus](versus/README.md) and [sequence](sequence/README.md). `0C13CEE0` draws the other player's records while you wait.

`0C05A440` step participant phase sync; `0C16DB00` race other peer value; `0C05A3C0` clear local participant phase;
`0C163980` coordinator deliver join result; `0C163040` guest deliver join result.

## For the developers: values and cameras changed by hand, tests

A camera steered with the buttons, lists of numbers that can be edited on the screen, the paint editor, a test of the steering motor (`0C15A1C0`), screenshots.

`0C029FA0` car material screen; `0C185FE0` bunta set branch selector; `0C177200` `0C1770C0` copy checkerboard banks; `0C176F80` reorder linear pixels;
`0C167740` card copy all section times; `0C157760` record player copy segment; `0C156420` apply direction frame; `0C1562A0` temporary direction scale;
`0C1575C0` record player prepare segment export; `0C09E320` control camera2 apply preset; `0C159AE0` default analog calibration;
`0C159AA0` capture analog calibration; `0C0D41E0` mapped analog sample.

## The older tail-lamp effect that nothing creates

An early, literal translation (not included) calls it "collision probe", which is wrong: it is `KY_LightEffect`.

`0C181874` probe project history; `0C181C34` probe collision gate; `0C181A88` probe build strip; `0C181E20` probe repeat history.

## Cameras: copying a pose, binding a car

What the cameras decide is in [camera](camera/README.md).

`0C09A3E0` point pair direction; `0C09B000` wrap sample index; `0C033960` camera read forward; `0C0A36E0` copy current camera pose;
`0C055440` store direction parameter vector; `0C0552A0` store primary parameter vector; `0C055220` read parameter channels; `0C033860` camera aim at;
`0C09AFC0` reverse sample position; `0C09A3A0` reverse live sample index; `0C033920` camera read position; `0C033720` camera store position;
`0C09B0C0` disable full path scan; `0C09B0A0` enable full path scan; `0C0554E0` store parameter angles; `0C055420` store direction components;
`0C055400` store parameter range; `0C055280` store primary components; `0C055200` store parameter channels; `0C0551E0` disable third parameter flag;
`0C0551C0` enable third parameter flag; `0C0551A0` disable second parameter flag; `0C055180` enable second parameter flag;
`0C055160` disable first parameter flag; `0C055140` enable first parameter flag; `0C055120` primary enable byte.

## Card reader and cleaning card: one command after another

"If the reader is ready, send the next command." What is written on the card is in [cards](cards/README.md).

`0C165860` card pack word name; `0C032D20` read signed best record; `0C165C80` card map six values.

## Loading and preparing: ask for files, wait, connect them

[loading](loading/README.md) tells the whole story and has the most important ones as readable code. Each update asks "is the file here?" and goes one step further. Cars fit the chosen parts and paint to their model here.

`0C0364A0` car apply parts only preset; `0C0E4F00` attract check status; `0C023800` curve bind three axes; `0C0C3C00` prepare local audio pack path;
`0C1912E0` car first parameter; `0C029000` car base select; `0C028440` car set choice bit6; `0C191420` car selection lookup.

## Taking objects apart, filed under the wrong kind

Destructors.

`0C183C20` `0C1762E0` `0C175AA0` `0C170300` `0C132B60` `0C108A20` `0C105E60` `0C103720` `0C100360` `0C0FC080` pool destructor;
`0C1950A0` `0C197560` `0C0FFD40` `0C0AD040` mixin destructor;
`0C175080` `0C174920` `0C173CA0` `0C173560` `0C121880` `0C120FC0` `0C120000` `0C11CF60` `0C11BEA0` flagged member deleting destructor;
`0C0A70E0` `0C0A6EC0` `0C0A6CA0` `0C0A6BE0` `0C0A50C0` `0C0A4460` `0C0A3C60` `0C0A3980` `0C09E800` two base deleting destructor.

## Passing a call on to the part that is active

A screen inside a screen: draw it, look whether it has finished, close it. Includes the short waits of the first title and the picture of an extra result.

`0C045440` demo recorded driving update; `0C1101C0` selection car name select row; `0C0753E0` mode process requests.

## Reading or changing one field

One or two lines each.

`0C09C7C0` step held index; `0C1BE600` ranking adjacent tint; `0C1BA1A0` parts cursor resize positions; `0C071AA0` result current purchase row;
`0C06BC00` race update secondary attachment; `0C1913E0` car rear tuning; `0C1913A0` car front tuning; `0C071A60` result current level row;
`0C071A20` result current tuning row; `0C0719E0` result has current tuning step; `0C06BBC0` race mark secondary car;
`0C06BB80` race update primary attachment; `0C0354A0` car active bit14; `0C035460` car active bit13; `0C1BA280` parts cursor set position;
`0C09C7A0` seed held index; `0C06BD00` race is mode one; `0C06BCC0` race read result argument; `0C06BCA0` race store extra flags;
`0C06BC80` race request stage; `0C06BC60` race clear low stage; `0C0355A0` car read ae0; `0C035580` car store ae0; `0C035440` car clear primary bit13;
`0C035420` car set primary bit13; `0C035400` car set primary bit15; `0C0353E0` car clear primary bit15; `0C035320` car active component;
`0C035300` car store 9dc reset next; `0C0352E0` car store 9d8; `0C0352C0` car set override; `0C0352A0` car set primary; `0C0286A0` car set phase word.

## Numbers and pictures: digits, coordinates, colours

Splitting a number into digits, turning a cell number into a place in a picture.

`0C09B720` indexed segment distance; `0C0DD680` decimal pack low eight; `0C06DD40` grid cell materialize and submit;
`0C0D3640` collision update from frame; `0C0DD600` ipoltime bar set scale.
