#include "screen_picture.h"
#include <cmath>

namespace idas3 {

std::uint16_t grey(std::uint16_t pixel){
    constexpr float kMost5=31,kMost6=63;
    const float blue=static_cast<float>(pixel&31)/kMost5,green=static_cast<float>(pixel>>5&63)/kMost6,red=static_cast<float>(pixel>>11)/kMost5;
    const float average=(blue+green+red)/3;
    const int five=static_cast<int>(average*kMost5)&31,six=static_cast<int>(average*kMost6)&63;
    return static_cast<std::uint16_t>(five|six<<5|five<<11);
}

void join_halves(std::uint16_t* to,const std::uint16_t* first,const std::uint16_t* second,int pixels){
    for(int i=0;i<pixels;++i)to[i]=static_cast<std::uint16_t>(first[i]|second[i]);
}

CellCorners corners_of_cell(int cell,int columns,int rows,float w,float h){
    const int row=cell/columns,column=cell-row*columns;
    const float left=static_cast<float>(column)*w,right=w+left;
    const float top=std::fma(static_cast<float>(rows-row),h,1.0f-static_cast<float>(rows)*h),bottom=top-h;              // a sheet that is not full leaves room at the bottom
    return {{left,right,left,right},{top,top,bottom,bottom}};
}
}   // namespace idas3
