# Red streaks behind tail lamps

`light_trails` (original `0C1A9CE0`, `0C1A9A40`, `0C1A9320`, `0C1A91A0`; the class is called `KY_LightEffect21`), compared in `verify/light_trails_test.cpp`.

**Only on film.** The effect needs three things: night, the car's lights switched on, and a recorded scene: a replay (`0C0E2560`) or the demo on the title screens
(`0C0E6280`). The race itself (`0C068C80`) switches it off for both cars, although it goes on noting where the rival's lamps are.

What happens to every tail lamp, 60 times a second:

1. The game remembers **where the lamp was on the picture** in the last nine updates, 0.13 seconds. The streak is drawn on the picture and not on the road, so it also grows when only the camera moves.
2. The lamp glows if it is on the picture, in front of the camera, not more than 100 metres away, and no road or wall is between. If one of these fails for a single update, the whole trail is
   forgotten and starts again.
3. The glow is as strong as the lamp points at the camera: the square of the cosine.
4. A streak is drawn once the lamp has moved sideways by at least its own width in those nine updates. A car driving straight away from the camera has round lamps without a streak.
5. The streak is as wide as the glow, and a third weaker at its end.
6. After the camera has jumped, nothing glows for 10 updates. Otherwise there would be a streak from the old picture to the new one.

Oddities: headlights are followed in the same way but can never be lit here. A check for a lamp that did not move at all has the comparison the wrong way round and never works.

There is an older version of the same effect in the program, `KY_LightEffect` (`0C1821C0`; `0C181EA0` goes through the lamps of a car, `0C181780` through the points of one trail). It also lets the tail lamps glow while braking, by day in the rain or at night, and the
headlights of cars with their lights on. That is how its source reads; it is not compared here, and we found nothing in the program that creates it.
