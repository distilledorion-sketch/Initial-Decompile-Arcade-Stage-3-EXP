// Pictures made from what is on the screen, and a picture sheet cut into cells.
#pragma once
#include <cstdint>

namespace idas3 {

// The "manga" test screen takes the picture on the screen and makes it grey: the average of red, green and blue, each as a part of its own largest value. 0C0D7780
constexpr int kGreyPixels=512*512;                          // a texture of that size, at 0C402128
std::uint16_t grey(std::uint16_t pixel);                    // 5 bits red, 6 green, 5 blue

// The picture of the player's screen when a challenger breaks in (0C16C720). The two video chips draw alternate parts of the picture and leave the rest black, so both halves are put
// together. 0C177080
void join_halves(std::uint16_t* to,const std::uint16_t* first,const std::uint16_t* second,int pixels);

// iGridUVObj: a flat picture that shows one cell of a sheet. The cells are counted from the top left, line by line; textures begin at the bottom. 0C0D2900
struct CellCorners {float u[4],v[4];};                      // top left, top right, bottom left, bottom right
CellCorners corners_of_cell(int cell,int columns,int rows,float cell_width,float cell_height);
}   // namespace idas3
