# The menus before a race, as they are drawn

What the menus decide is in [story/selection](../story/selection.h) and [time_attack/course_choice](../time_attack/course_choice.h). This is what you see of them. They are not pictures but
small flat models in front of a camera, and every page is one class with one drawing routine.

| File | What it shows | Original | Compared in |
| --- | --- | --- | --- |
| [stage](stage.h) | What all pages share: places, shades, the frame that flickers, the camera, the light under the chosen entry, the clock | `0C1B90E0`, `0C1B9940`, `0C1BA2A0`, `0C1BABC0` | `panels3d_choices_test` |
| [choices](choices.cpp) | What to play; direction, weather and time of day; the three best times; mission; maker, car and colour | `0C193740`, `0C197E00`, `0C198880`, `0C1992E0`, `0C199B20`, `0C1B7CC0`, `0C1B68E0`, `0C1B6020`, `0C1B4660` | `panels3d_choices_test` |
| [courses](courses.cpp) | The row of courses, a course of the story, its opponents, name and music, the Bunta Challenge | `0C194C60`, `0C195780`, `0C196CE0`, `0C199F60`, `0C19A220`, `0C19A980` | `panels3d_courses_test` |
| [tuning](tuning.cpp) | Choosing a tuning course, typing the name | `0C1AF680`, `0C1B1300` | `panels3d_tuning_test` |
| [showroom](showroom.h) | The real car on a page: while you choose it, type your name or decide about your old card, and the one in the ranking | `0C10F420`, `0C10F8C0`, `0C10FA00`, `0C128500`, `0C12EB20`, `0C124C80`, `0C02F8E0`, `0C02FA60` | `panels3d_showroom_test` |
| [small_pages](small_pages.h) | The page on which a course is chosen, waiting for the other cabinet, the two questions about the card, and the fade they all share | `0C138AE0`, `0C1356C0`, `0C176940`, `0C10E800`, `0C10E8C0`, `0C10EE60`, `0C10EF40`, `0C109680` | `panels3d_small_pages_test` |

## How to read a page

`out.show(model, place, shade)` puts one model on the screen. Without a place it goes where the artist modelled it. The number of a model means nothing by itself; the sets are named after
their files, `v3sS07tune` for instance.

Every page follows the same few rules:

- **What you are pointing at is white and large, everything else is grey and small.** The grey is painted into the corners of the models, from dark on one side to light on the other.
- **The frame around it is steady while you choose and flickers once you have confirmed,** six pictures of every eight, while the others shrink away.
- **Lists that are longer than their row** move the light first and, at the ends, the whole row: five courses, four cars.
- Two lights exist. One glides along a row and slows down at both ends (`gliding_mark`), the other leans towards the side the wheel is turned to (`entry_mark`). Both breathe.

## What the pages give away

- **A beaten opponent is grey** on the page of his course. In the list he also gets a mark, and a different one from the second win on. Until the story has got far enough, a question mark lies over
  Bunta's face on Akina and over Keisuke's and Takumi's on Tsuchisaka, their second races.
- **The row of stars on a course page is how often you have finished the story.** The card counts up to seven.
- The list says what the next race will be like. **Once you have beaten somebody, his next race is always in the rain** (except in the snow): the word on the page comes from the same table.
- **Bunta's picture comes out of the dark in three parts,** one for every five levels you have beaten, and the stars drop in from a greater height the higher the level.
- The makers stand in the order Suzuki, Mazda, Honda, Toyota, Nissan, Mitsubishi, Subaru.
- When a car belongs to somebody in the story, his face and name appear beside it.
- Some paints are nearly black. Five of them are shown three times as bright on their chips, picked by hand, so you can tell them apart.

## The car on the page

- **It is the car you race with**, the same model with all its parts, only with another camera and without a road. It turns once in 8.7 seconds. Its shadow is a flat black shape with round corners, stretched to the width and length of the car, the same for every car. The files have it in four strengths (half, 70, 85 and 100 percent), and the pages use the last two.
- **The ranking's car stands on a mirror, but nothing is mirrored.** The car is drawn a second time upside down below a floor that lets it shine through. Turning a shape inside out makes the graphics chip hide the wrong side of
  it, so that has to be switched round for the second car. This one turns once in 14 seconds.
- **The room is a plain box** without a door or a window, 12.8 metres wide and 28 long, with one light picture on it. There are two of it: in one (`selcrs2`) a part is solid and a part lets 30 percent through, the other (`s_ground`) is half transparent all over; that one is the "mirror" of the
  ranking. After a race the class `ATenjijo` shows your car in this room, its name is Japanese for exhibition hall. The page for a password and the one for the colour (`D2S_SelColor`) draw it too, turned half round. The three pages in [showroom.h](showroom.h) (name, choice of car, old card) do not.

## Leftovers and slips

- The car on a page works out the direction to the camera, and nothing uses it.
- An older page for a course (`0C115160`) still goes through all its opponents and asks who was beaten, and forgets the answers.

- The page with the best times draws six more `'` and `"` that nobody ever sees. The steps between them are given in pixels but used as hundreds of pixels, so they land far outside the screen.
- There is a tenth picture, between Myogi and Shomaru in the alphabet, without a map or a second line. Nothing shows it. **It is not a cut course:** on the picture stands NOT AVAILABLE.
- The Impreza V has a single tuning course, and its page was never adjusted to that: the letter is bright but small, and the light shines at the left edge, because the page reads in front of its table.
- `set_tuning_makers` corrects the first maker when the second or the third is wrong. Nothing passes a wrong one.
- Two objects were made for the page of the tuning course, the name and the car, one of them only for the background. The camera of each has another angle; seen from the front that makes no
  difference.

## What is not here

How the pages come and go (constructors, destructors, loading and releasing the sets: [loading/scenes](../loading/scenes.h)). The pages of a race between two cabinets and those after a race are in
[panels](../panels/).

Only mentioned: `0C1B3AC0` gives a camera of these menus (`krCamera`) its first values, `0C1B3B20` and `0C1B3C20` set it back and turn it into a matrix, `0C12ED00` puts the camera in front of a car, `0C10F840` puts the car somewhere,
`0C1121C0` and `0C112220` look through the camera of an old page. `0C137DA0`, `0C138040` and `0C1382A0` are the moments in which direction, time of day and weather are confirmed; `0C135620` runs the page of the time attack on top of the common one, `0C1997E0` gives
it one of its three times. `0C1BC260` draws a menu that is made of a list of models, `0C133100` the screen on which the card is written (clock and fade). **The Bunta Challenge:** `0C186400`, `0C186620` and `0C186680` open, run and close the
choice of a course, `0C1846E0` and `0C184780` draw and close what is on it (its debug text calls that "moromoroobj", all sorts of things), `0C186E60` ends the loading.
