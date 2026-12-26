# A tour: from the coin to the result

This is the order in which things happen, with a link to the code at each stop. Everything runs 60 times a second; the program calls one round of it an update.

## 1. The cabinet wakes up

[startup/main_loop.cpp](startup/main_loop.cpp) starts the card reader, tests the wheel motor for ten seconds, and then repeats one thing for ever: run whatever is on the screen.
How the cabinet talks to its card reader, its disc and its sound chip is in [hardware](hardware/README.md).
What is on the screen is always one object that has an update of its own. When it has finished it says so, and the object around it decides what comes next. Learn this once and the whole
program becomes readable: *screen, "I am finished", next screen*.

## 2. Nobody plays

[attract/attract.cpp](attract/attract.cpp) goes through its list: logos, title, a film of 97 seconds, petrol station, ranking. A coin or START ends it. What each screen shows is in [attract/SHOW.md](attract/SHOW.md). If a second cabinet is linked and somebody plays there, this one shows that race live ([attract/relay.h](attract/relay.h)).

## 3. A credit, a card, a car

- [credits](credits/README.md): is there enough money, and what a coin does.
- [sequence](sequence/README.md): the parts of a play and the map of all menus. [story/selection.cpp](story/selection.cpp) has the menus themselves. They share one clock, whose seconds are a third too long.
  What they look like is in [panels3d](panels3d/README.md): small flat models in front of a camera.
- [cards](cards/README.md): what is on the magnetic stripe and how it is protected; [cards/counter.cpp](cards/counter.cpp) sells and checks cards.

Now the program knows who you are, which car you drive and which list of tuning parts it follows.

What every one of these screens starts with, clock, sounds, music, cursor, is in one table: [sequence/STARTS.md](sequence/STARTS.md).

## 4. Which race

- Story: [story/rivals.cpp](story/rivals.cpp). Opponent, weather and points come from tables; what he says comes from small scripts in a language of its own ([story/script.h](story/script.h)).
- Time attack: [time_attack](time_attack/README.md). Bunta Challenge: [bunta](bunta/README.md). Another player: [versus](versus/README.md).

Whatever you chose ends up in the same few numbers: course, direction, day or night, dry or wet, two cars. [rules/setup.cpp](rules/setup.cpp) turns them into a race: time limit, checkpoints, extensions.

Then the picture stands still, and everything is loaded in one go: [loading](loading/README.md) has the order, the files and the grid. A car is put together from 212 numbered places
([cars/ASSEMBLY.md](cars/ASSEMBLY.md)), and [driving/start.cpp](driving/start.cpp) tells the driving code once what it needs to know: car, tuning, weather, opponent, and how often you have finished the
story, because everybody gets faster each time.

## 5. One update of a race

[rules/race_flow.cpp](rules/race_flow.cpp), `update_race()`, is the centre of the game. In this order:

1. **Where are the cars on the course?** [rules/course_path.cpp](rules/course_path.cpp) finds the nearest point of the line. Nearly everything else asks by the number of that point: checkpoints, scenery, reflections, the sun.
2. **The display and the phase.** Five phases follow each other: standby, countdown, race, finish, fade-out. In the race itself this is where [rules/rules.cpp](rules/rules.cpp) looks at the time limit, the checkpoints and the goal.
3. **The cars move** ([race/race.cpp](race/race.cpp)):
   - they collide where they were at the end of the last update ([race/collision.cpp](race/collision.cpp)),
   - yours is driven ([driving/driving.cpp](driving/driving.cpp)): first steering and drift, then drag, gears and engine, and the car moves by what comes out of it,
   - it is put on the road ([contact/contact.cpp](contact/contact.cpp)): each wheel looks for its triangle, walls push it back,
   - the rival follows his line ([rival/rival.cpp](rival/rival.cpp)). He has no engine, gears or grip, so he cannot spin or miss a gear.
4. **Smoke, marks, reflections** ([effects](effects/README.md)) look at what the cars have done and change nothing.
5. **The network**, if there is another cabinet.

The cars leave behind a small description of themselves, the snapshot ([driving/car_snapshot.h](driving/car_snapshot.h)). Nearly everything that comes afterwards works from that: [cameras](camera/README.md), the
[drawing of the cars](cars/README.md), [engine and tyre sound](sound/README.md), the [recording](camera/README.md) for the replay, the other cabinet. If you want to change how
something looks, start there; if you want to change how a car drives, start in `driving`.

## 6. Why the car feels the way it does

Read `update_driving()` at the bottom of [driving/driving.cpp](driving/driving.cpp) and this will be clear:

- The nose and the car go different ways. The angle between them *is* the drift; there is no tyre behind it.
- Braking, lifting off and flicking fill a store of extra steering. It sharpens a turn that has begun, a moment later.
- The table that says how much differs from car to car. That is what makes an AE86 an AE86.

[driving/TECHNIQUES.md](driving/TECHNIQUES.md) measures what the known techniques bring.

## 7. The goal, and after

[rules/finish.cpp](rules/finish.cpp) works out the exact time between two updates and writes the result to the card's data: wins, defeats, levels. Then [story/screens_result.cpp](story/screens_result.cpp) counts the points,
[garage/garage.cpp](garage/garage.cpp) offers the next part, [story/screens.cpp](story/screens.cpp) lets the opponent speak and asks "Continue?", and `next_scene()` in [story/rivals.cpp](story/rivals.cpp) says where the story goes.
The pages themselves, with every number and picture, are in [panels](panels/README.md).
With a card, [cards/session.cpp](cards/session.cpp) writes everything back to the stripe.

## Where to go from here

- What nobody could know from playing: [DISCOVERIES.md](DISCOVERIES.md). What was cut or left behind: its last part, [story/first_draft.h](story/first_draft.h), [devtools](devtools/README.md) and [files](files/README.md).
- How sure all of this is: [verify](verify/README.md). Each part was run beside the original machine code, on the same memory, and had to leave the same bytes.
- What is at a certain address: [ADDRESSES.md](ADDRESSES.md).
- Whose names these are: the classes are Sega's ([CLASSES.md](CLASSES.md)); functions and fields are ours, and `(?)` marks a guess.
