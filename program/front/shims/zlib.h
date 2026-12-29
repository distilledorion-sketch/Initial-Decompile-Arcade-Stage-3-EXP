#pragma once
// The two uses here only need the checksum.
#include <cstddef>
typedef unsigned long uLong; typedef unsigned int uInt; typedef unsigned char Bytef;
inline uLong crc32(uLong crc,const Bytef* p,uInt n){
    if(!p)return 0; crc=~crc&0xffffffff;
    while(n--){crc^=*p++;for(int k=0;k<8;++k)crc=crc&1?(crc>>1)^0xedb88320u:crc>>1;}
    return ~crc&0xffffffff;
}
// Memory cards of the home console are not used by these games.
typedef unsigned long uLongf;
enum { Z_OK = 0, Z_DATA_ERROR = -3 };
inline int uncompress(unsigned char*,uLongf*,const unsigned char*,uLong){return Z_DATA_ERROR;}
