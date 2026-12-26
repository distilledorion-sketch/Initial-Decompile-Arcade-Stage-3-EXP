# Race

One update of everything that moves, 60 times a second. Start with `update_race()` at the bottom of [race.cpp](race.cpp).

1. **Collide** the two cars, using where they were at the end of the last update ([collision.cpp](collision.cpp)).
2. **Drive the player's car** ([driving](../driving/README.md)), then put it on the road ([contact](../contact/README.md)).
3. **Drive the rival** ([rival](../rival/README.md)).
4. **Check for falling off.**

**Falling off the road.** There is no crash. The game keeps a copy of the car from the last update with all four wheels on the
road. When three wheels have left it, that copy is put back, speed included. The engine and gears are not part of the copy.

**Car against car.** Each car is a box. Where the edges of one pass through the other gives the point of contact, and your car
is pushed apart along the line between the two centres. The rival is never pushed.

## Things you might not expect

- The collision code measures each car with the *other* car's size. It is almost certainly a slip, worth a few centimetres.
- The crash sound was meant to play once per contact. It forgets about minus signs, so in some directions it repeats every
  update. The very first contact of a race is silent.
- Hits undone by falling off are still kept in the list for the results screen.
- Wheels roll 3.6 times too slowly, for both cars. The speed is divided by 3.6 once too often.
