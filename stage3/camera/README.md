# Cameras and replays

| File | What it is |
| --- | --- |
| [camera.h](camera.h), [camera.cpp](camera.cpp) | What every camera does, the two race views, fixed, sliding and menu cameras |
| [trackside.h](trackside.h), [trackside.cpp](trackside.cpp) | Cameras beside the road or on a car that keep a car in the picture |
| [director.h](director.h), [director.cpp](director.cpp) | Which camera is on, and how one takes over from another |
| [replay.h](replay.h), [replay.cpp](replay.cpp) | Recording the two cars, playing them back |
| [shots.h](shots.h), [shots.cpp](shots.cpp) | The way of a shot from a file into a camera and back, copying a camera, and the names the cameras give themselves |
| [by_hand.h](by_hand.h), [by_hand.cpp](by_hand.cpp) | Three cameras the developers steered with a joystick |

## The one idea behind all of them

A camera has the pose it wants and the pose it had. Every update it goes part of the way:

```
now = (2 * wanted - (1 - smoothing) * before) / (1 + smoothing)
```

With smoothing 1 it is there at once. With smoothing n it covers 2/(n+1) of the remaining way, 60 times a second. All the lag, the glides
between cameras and the soft landings of the garage camera are this line.

## The two race views

| | Bumper | Chase |
| --- | --- | --- |
| Place, seen from the car | 1 m up, 1 m forward | 1.7 m up, 4.6 m behind |
| Lens | 61.3 degrees | 70.7 degrees |
| Smoothing of the angles | 1: tied to the car | 30: turns 6.5 percent of the way per update |
| Smoothing of the distance | none | none |

- In the chase view only the *direction* lags. The camera's centre is the car itself, so the car never pulls away from it: when you turn,
  the car swings round in front of a camera that follows a little later. That is all there is to the feeling of the chase view. Speed
  changes nothing: no wider lens, no longer distance, no shaking.
- It follows the car's pitch and roll too, just as late.
- If the car jumps more than 10 metres in one update (put back on the road), the angles jump along instead of sweeping round.
- **The rear-view mirror** belongs to the driver's view, and only to races with an opponent. In a time attack there is none.
- VIEW toggles the two. The camera glides, because both views have their joint flag set. The choice is kept for the next race.

## Before the start

Two cameras slide past the grid, two seconds each. The first starts behind the cars on one side, the second in front of them on the other side.
They speed up slowly (0.01 metres per update, every update) and would cross from 2 metres on one side to 2 metres on the other. On one start line,
course 6 forwards, the slide is half as long and a metre higher.

## Beside the course

- Every trackside camera owns a stretch of the course. The first car's progress along the course decides which one is on, forwards or backwards.
- A camera that follows a car never turns faster than 4 degrees per update. A very close car gets ahead of it.
- One kind zooms so that a car keeps its size. One follows whichever car is nearer. One keeps both cars in the picture while they are close
  together, and otherwise takes the nearer one.
- One kind shakes when a car goes past closer and faster than its limits.
- A camera can ride on a car, look from one car to the other, slide along a line or circle a car.
- The flag for a soft joint belongs to the *joint* between a camera and the one after it. Going back therefore asks the camera arrived at.

## Replays

- The game writes down 168 bytes per car, 60 times a second: exactly what the drawing code reads (`CarSnapshot`). No buttons, no physics.
- Two recordings run in every race (`0C067000`). One always holds the last 60 seconds. The other starts 43 percent along the course (point reached divided by the last point) in the first lap and
  holds 83 seconds.
- The attract mode plays the 60 second one with the trackside cameras. The last second and a half fades to black.
- **The ending plays the other one.** What you see after beating the story is your own last race. (Read from an early, literal translation (not included): the ending's
  scene asks for that recording's memory, `0C764A0C`.)
- A replay moves the cars and chooses cameras by progress, so the same race can be watched from any place.

## Cameras steered by hand

Three cameras in the program obey the joysticks of the developers' desk. Two of them (`iLCControl`, `iLCControl2`) are cameras like the others; the second hangs at a
point that the camera tool moves along the course, and leaves a fixed camera behind when somebody chooses "ADD". The third, `CSampleCamera`, belongs to test screens.
Its horizon stays level, SHOT3 turns the stick from turning to sliding, SHOT6 (?) held down brings it home to the middle of the world, and with SHOT3 as well it
stands upright again.

- In the first two, SHOT1 moves backwards and SHOT2 forwards. In the third it is the other way round.
- The third was meant to glide to a stop: without a push its speed drops by a tenth per update. But any speed below 1 counts as standing, and 1 is the highest speed.
  So it stops at once.

## Shots in and out

Every camera class has its own routines to take a shot, to give it back and to make a copy of itself, more than 50 routines that do three things. One table in
[shots.cpp](shots.cpp) replaces them. It also shows what the cameras call themselves on the page of the camera tool: RACE, FIX, LATING, ZOOM, ZOOMSIZE, SIZEFIX, AROUND,
CAR2CAR, COUNT, HOMING, ONE FRAME, FIX SHAKE, RAIL, LOADCAR, and outside the files GARAGE, ROTATE, UPDOWN and NORMAL.

- Only mentioned: `0C0A91E0` makes the camera with this number the one that is on; `0C0A9380` puts another camera in the place of the one that is on (the tool uses it when
  the kind is changed); `0C156260` writes three numbers on the screen, the place or the angles of `iLCControl`.
- `iLCRailCam2`, the camera before the start of a race, never got routines of its own. Copied, it would become a plain `CCamera` without its shot. Nobody copies it.
- A copy of a HOMING or ONE FRAME camera keeps the old camera's ring of two cars. "COPY" in the camera tool makes such copies; if the old camera is then deleted, the copy
  reads memory that is no longer its own. (?)

| What | Test | Largest run |
| --- | --- | --- |
| Shots and the cameras by hand | `camera_shots_test` | 300,000 cameras of 20 classes, 3,148,801 updates by hand, 8,397,602 comparisons |

## Oddities of the original, kept

- **Shaking gets stronger with distance.** The push of a passing car is distance times speed. Inside the radius, a car further away shakes the
  camera more. It was probably meant the other way round.
- **From one car to the other:** setting the camera up uses the first car's offset for both cars; the updates use the right one. Only the first
  picture can differ.
- **Progress lost:** if no stretch fits after as many steps as there are cameras, the camera list stops following for good, even when the last
  step found the right one. With stretches that join up this cannot happen.
- The rail camera and the zoom cameras ignore a soft joint. They always cut.

## Left out

- Loading shots from the disc, creating and deleting cameras, the lists they are kept in. A shot file holds the number of cameras, for each a length
  and a shot as in the headers here, and then `end` and `start` of every stretch.
- The camera editor (class names `iCamApl...`) is in [../devtools/camera_tool.h](../devtools/camera_tool.h).
- The attract mode's film: it steps through its own list of cameras, one per scene.
- How a camera's matrix reaches the graphics chip.
