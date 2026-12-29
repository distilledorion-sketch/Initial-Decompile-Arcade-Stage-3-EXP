# Road

How the game knows what is under a car. See [road.h](road.h) for the layout and [road.cpp](road.cpp) for the queries.

- **The road the cars use is not the road you see.** Each course has a separate triangle mesh with a surface code per triangle.
- **Two layers.** Big triangles find the rough area. From there the code walks from small triangle to small triangle, and
  remembers where it ended, so the next query is nearly free.
- **Bridges** only matter the first time a point is placed: it takes the closest floor below. After that it stays on its level.
- **Walls are not objects.** A wall is any edge with nothing drivable on the other side, and it is infinitely tall.
- **The road is flat inside each triangle,** although the height formula is one for smoothly curved surfaces. All its control
  points are on the flat triangle. Curved roads look like an idea that was planned and dropped.

## The surface codes

What the codes in the road meshes of the nine courses lie on, found by drawing each mesh with its scenery. What a code *does* is certain; what it looks like is marked where we are not sure.

| Code | Where | What the game does with it |
| --- | --- | --- |
| 16 | The road | Nothing |
| 32 and up | Gutters and the edge | Bit 32 is the gutter |
| 20 | Strips painted across the road: Myogi, Akina, Shomaru, Happogahara | The wheel shakes, the cup of water trembles |
| 21 | Some bends of Akina and Myogi, with arrows or grooves (?) | Nothing found |
| 22, 54 | Under a roof: the galleries of Usui and Irohazaka | Echo, headlights, no spray |
| 23 | The tunnel of Tsuchisaka | The same, and its own light |
| 24 | One hairpin of Tsuchisaka | Oil: 60 percent less grip |
| 25 | A strip along the edge on Akina (?) | Nothing found |
| 28 | One place on Irohazaka, downhill only | The jump |
| 18, 49 | The edge of Usui and Irohazaka: leaves | Leaves fly up |
| 57 | Three places on Shomaru | Not known what lies there (?) |

A code below zero closes the triangle: no car may enter it.

## An older kind of road

[old_path.h](old_path.h), [old_path.cpp](old_path.cpp): `ARoadPath`, complete and never used. It describes a course as a line with a left and a right edge, and answers "where on the course is this point": how far along (0 to 1), how
far to the side (-1 to 1), how wide the road is there and how many metres are left to both edges. To be quick, the course is divided into four-sided fields seen from above, and each field knows which piece of the line lies in it.

- The place between two points of the line is found with the shortest distance to each piece (`0C071D60`), then the edges beside it give width and side (`0C0726E0`).
- On a circuit the last point is joined to the first. For the other direction every answer is turned round at the end.
- **What replaced it:** the mesh above for the driving, and the lines of [../loading/course.h](../loading/course.h) for progress and gaps. A modder who finds files with a middle, a left and a right line has these in front of
  them, but not this class: nothing makes one any more. `0C071FC0` would load it, `0C072E40` leads from a place back to a point, `0C0733A0` prints the fields.

`road_old_path_test` compares made-up roads, 1,000,000 cases (1,945,170 comparisons).

## Use

`probe_road()` finds the road under a point. `probe_path()` also checks for walls between the last position and this one.
Names are ours. `unknown_*` fields are not read by this code.
