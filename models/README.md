# Models and textures

How a thing on the disc becomes a thing on the screen. The formats below are what the program reads, worked out from its code. No game file was available when this was written; on 2026-12-25 the 362 models of the decrypted disc were counted for the questions marked below;
for your own copy only.

| File | What it is |
| --- | --- |
| [model_set.h](model_set.h), [model_set.cpp](model_set.cpp) | Loading: four files become a list of models. Sega's class `AModel` |
| [model_file.h](model_file.h), [model_file.cpp](model_file.cpp) | A shape on the disc, a compiled model in memory, how one becomes the other, and how to walk through a model |
| [textures.h](textures.h), [textures.cpp](textures.cpp) | How textures are stored, and how many models share one |
| [matrices.h](matrices.h), [matrices.cpp](matrices.cpp) | Looking at a point, and the perspective of the picture |
| [edit.h](edit.h), [edit.cpp](edit.cpp) | Changing a compiled model while the game runs: its colour, its corners. Sega's file `mdledit.cc`, classes `iMdlEdit` and `iMdlEditVtx` |

## From the disc to the screen

1. A model called `NAME` is four files: `NAME_pol.tbl`, `NAME_pol.bin`, `NAME_tex.tbl`, `NAME_tex.bin`. A `.bin` may be packed; then only `.bin.nz` exists
([../files](../files/README.md)).
2. The tables are turned into addresses in memory.
3. For every shape: its textures go into the graphics memory, unless they are there already. Then the shape is **compiled** into a list of packets for the
geometry chip.
4. The files are thrown away. Only compiled models and textures stay.
5. To draw a model the program sets the place and hands over three addresses, one per pass (`0C1D7900`, `0C1D8060`). The chip reads the packets by itself.
Nothing is worked out per corner by the processor.

If the graphics memory is full, a model is left out ("can't load tex") and the game goes on without it. If a file is missing, the loading screen never ends:
only the developers see "POL NOTFOUND".

## `NAME_pol.tbl` and `NAME_tex.tbl`

All numbers are little-endian, 32 bits unless said otherwise.

- `_pol.tbl`: one word per shape, where it begins in `_pol.bin`. These are addresses from the artists' computer. **Subtract the first one** from all of them.
  The number of shapes is the file size divided by 4.
- `_tex.tbl`: 16 bytes per texture.

| Offset | Contents |
| ---: | --- |
| 0, 2 | Width and height, 16 bits each, 8 to 1024 |
| 4 | Kind, see below |
| 8 | Where its pixels are in `_tex.bin`; again subtract the first texture's |
| 12 | A number in a common list (?), only used by routines that nobody calls while loading. It is 0 in all 4,064 textures of the 362 models on the disc |

## A shape in `_pol.bin`

First 24 bytes:

| Offset | Contents |
| ---: | --- |
| 0 | Format. `100` (hexadecimal) = already compiled; highest bit set = empty; otherwise as described here, 1 = some corners are references, 0 = none (only the code for shadows looks at this difference) |
| 4 | (?) Cannot be counted: every shape on the disc is already compiled (7,588 of 7,597; the other nine are empty) |
| 8 | Centre x, y, z and radius of a ball around the shape |

Then **materials**, 80 bytes each plus their strips, until a material begins with 0:

| Offset | Contents |
| ---: | --- |
| 0 | Settings for the chip. Bits 24 to 26 are the pass: 0 solid, 2 see-through, 4 with holes; 1 and 3 are invisible volumes |
| 4 | Depth test and visible side |
| 8 | Blending, filter, edges. Bits 0 to 5 (size) are filled in while loading |
| 12 | Where the texture is; filled in while loading |
| 16 | Centre and radius of this part |
| 32 | Number of the texture in `_tex.tbl`, or -1 |
| 36 | Shading: -1 without highlights, -2 with a relief map, -3 colours painted on the corners, 0 or more with highlights. The number says how sharp they are, on the same scale as the car's gloss divided by 10 |
| 40 | (?) Is overwritten with 1.0 and not used. No shape on the disc is in this form, so what stood there is not known |
| 44 | Colour: opacity, red, green, blue, 0.0 to 1.0 |
| 60 | Colour of the highlight, the same. For textures with a palette the first is the number of the palette |
| 76 | Length of the strips in bytes; the next material begins after them |

**Strips:** a word of flags, the number of corners, then the corners. A flag word of 0 or a negative one ends them.

| Bits of the flags | Meaning |
| --- | --- |
| 0, 1 | Which side is visible, copied to the chip |
| 3 | Single triangles; the number counts triangles |
| 4 | A strip, where every corner makes a triangle with the two before. Without bits 3 and 4: a fan, where all triangles share the first corner |
| 6 | Smooth shading, copied to the chip |
| 7 | Goes on with the settings of the strip before |
| 8 | The texture shows the surroundings and is placed by the chip |

**Corners** are 32 bytes: position, normal, texture position (u, v), eight floats. If the lowest bit of the first word is 0 it is not a corner but a reference:
the second word is the distance from the end of these 8 bytes to the corner that is meant, normally negative. The tools therefore always set the lowest bit of
x. Two shadings have other corners:

| | -2, relief map (56 bytes, no references) | -3, painted corners (32 bytes) |
| --- | --- | --- |
| 0 | Position | Position |
| 12 | Normal | Normal as three signed bytes, z first |
| 16 | | Two colours |
| 24 | Two more directions, along u and along v | u, v |
| 48 | u, v | |

To draw a shape elsewhere, this is all that is needed. The next section is only about what the program keeps in memory.

## A compiled model

96 bytes: the word `100`, a word that says what is inside (below), centre and radius, the whole size at 24, the numbers of triangles, corners, materials and strips at 32 to 44, and at 64 four pairs of offset and size for the passes solid, see-through and with holes
(the fourth is empty). An offset counts from its own place. Then packets, which begin with a word whose bits 8 to 11 tell what they are:

| Bits | Packet | Size |
| ---: | --- | --- |
| 0 | Empty | 8 |
| 5 | Material: gloss, how it is lit, colour, highlight, the texture's number. The developers call it `GMP` | 64 |
| 7 | Strip: settings, two textures, format of the corners, their number (`ich` in a debug text) | 32 + corners |

A normal corner is 24 bytes: a control word, position, u, v. The control word holds the normal as three signed bytes and says how the corner makes a triangle
with those before it: bits 29 and 30 are 0 = not yet, 3 = the first triangle, 1 = strip (with the two corners before), 2 = fan (with the first corner and the one before); bit 31 marks the last corner. So on Naomi 2 a normal has 7 bits per direction, not the 24 of the file.

Two more corner formats occur: 32 bytes with two colours behind u and v (74), and 16 bytes with only the control word and the position (2), used for everything that reflects the surroundings, where the chip works out u and v.

The word at 4: 1 is always there, 4 = reflects the surroundings, 8 = a picture with a palette, 16 = a relief map, 2 = (?). It is 3, 1, 7, 11 or 17 on the disc (4,242, 3,169, 1,663, 17 and 13 shapes).
The four numbers at 32 were counted again in all 9,104 shapes and are right in every one. Nobody was found in the program who reads them.

Changing the colour, opacity or texture of a thing in the game always means walking through these packets and writing into them (`each_packet`). A model that is
shown twice in different colours has to be there twice.

**Moving corners** is harder, because a corner that several strips share stands in the packets several times. Models that are bent while you drive, such as the light of the headlights on the road, therefore come with two more files: `/driveA/binary/NAME.bin`
has every corner once, 32 bytes: the number of its first place, then x, y, z, u, v and two colours (the colours are only copied for format 74, whose corners carry them; in the eight `k_light_test` files on the disc they are white or light grey). `NAME.tbl` has all the places, counted from the beginning of the compiled model. `NAME.bin` is loaded twice, once to be moved and once to start
from (`0C0D8240`). Only the two corner formats 10 and 74 can be moved. `0C0D7EC0` draws the result.

## Kinds of texture

Bits 0 to 7 of the kind are the colours: 0 = 1+5+5+5 bits, 1 = 5+6+5, 2 = 4+4+4+4, 3 = YUV, 4 = relief. Bits 8 to 15 are the arrangement:

| Number | Arrangement | Bytes |
| ---: | --- | --- |
| 1, 2 | Square, in the chip's zigzag order | 2 per pixel |
| 3, 4 | 256 blocks of 2 by 2 pixels, then a byte per block | 2048 + a quarter of the pixels |
| 5, 6 | 16 colours from a palette | half a byte per pixel |
| 7, 8 | 256 colours from a palette | 1 per pixel |
| 9 | Row by row | 2 per pixel |
| 11 | Row by row, rows of another length in memory. No texture on the disc is of this kind | 2 per pixel |
| 13 | A rectangle in zigzag order | 2 per pixel |
| 14, 15 | Like 1 and 2. No texture on the disc is of these kinds: only 1, 2, 3, 7, 9 and 13 occur (2,475, 1, 10, 17, 34 and 1,527 textures) | 2 per pixel |
| 16, 17 | Fewer blocks: 16, 16, 32 or 128 for sides of 8, 16, 32, 64 | 8 per block + a quarter of the pixels |

2, 4, 6, 8, 15 and 17 also hold smaller copies for the distance, each half as wide and high, and are always square. With them the smallest codebooks have 16,
16, 64 and 256 blocks. `describe_texture` works out the exact size.

## Sharing and replacing textures

Every file numbers its textures from 0. While a file is prepared, `base` is added, and the next file begins where this one ended. A list by this number counts
the materials that show a texture. The first user brings it into the graphics memory, the last one takes it out.

A picture can be replaced while the game runs, as long as size and kind stay the same (`replace_picture`): the pixels are written over the old ones, and every
model that shows them changes at once. This is how the reflections on the cars move. The car viewer and some menus replace the reflections by a finished
picture, `/driveA/binary/j_env_select128_b.bin.nz` (`0C029DA0`).

## Oddities of the original

- A pass that begins with an invisible volume gets no textures, nor do the passes after it: the routine that prepares them gives up when the first packet is not
  a material.
- Six switches of the compiler, for example "show everything solid as see-through", are still there but nothing sets them.

- The program also contains curves through points (Catmull-Rom, Hermite, Bezier, B-spline; `0C0238xx`, `0C1D14A0`), turning by quaternions (`0C024C40`,
  `0C024EA0`) and a "matrix of cofactors" (`0C024560`). **Nothing calls them**, so they are only listed here.
- `look_at` does not work straight up or down: the picture shrinks to a line.

## Pictures from the screen, and cells of a sheet

[screen_picture.h](screen_picture.h): how the picture of the screen is turned grey (the "manga" test), how it is kept when a challenger breaks in (two video chips draw half of it each), and how a
flat picture shows one cell of a sheet. Compared in `screen_updates_test`: grey for all 65,536 colours, 400,000 cells. `0C0C5380` only cuts a rectangle out of the picture of the screen; what lies outside the screen becomes black.

## Left out

Only mentioned, the loading of one set of models (class `ARamModel`): `0C06C120` at once, `0C06C280` in the background with four files side by side; both do what `model_set.cpp` does. `0C057DC0` makes a list of models out of such a set, `0C04D0C0`, `0C04D120` and
`0C04D520` ask what is in a folder.

Texture memory itself (which block is free, the transfer to the chip), palettes, volumes with two sets of settings, and the older loader with a whole folder per
scene (`0C0D8A80`, class `iModel`). That one looks through all scene folders for `/model/` plus the wanted name; its files and tables are the same.

## How it was checked

| Test | What it compares |
| --- | --- |
| `models_file_test` | Made-up shapes with every shading, all kinds of strips and references are compiled by both versions; sizes; walking through the result packet by packet; tables |
| `models_textures_test` | Size and codes for every kind of texture; three models sharing textures, then released again |
| `models_matrices_test` | Tangent, looking at a point, and perspective |
| `models_set_test` | Which files are asked for and in which order everything is prepared, at once and in the background |
| `models_edit_test` | Reading and changing colours, moving the corners of both formats, moving a texture: 1,000,000 models |
