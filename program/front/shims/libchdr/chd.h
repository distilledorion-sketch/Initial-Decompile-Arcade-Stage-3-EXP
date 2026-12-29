#pragma once
// Disc images are unpacked by setup.py, so nothing here reads one. These declarations only let the unused boards compile.
#include <cstdint>
#include <cstddef>
struct chd_core_file { void* argp; uint64_t(*fsize)(chd_core_file*); size_t(*fread)(void*,size_t,size_t,chd_core_file*); int(*fclose)(chd_core_file*); int(*fseek)(chd_core_file*,int64_t,int); };
struct chd_file; enum chd_error { CHDERR_NONE, CHDERR_NOT_SUPPORTED };
struct chd_header { uint32_t hunkbytes, totalhunks, unitbytes, version; uint64_t logicalbytes, unitcount; uint8_t sha1[20]; };
enum { CHD_OPEN_READ = 1 };
inline chd_error chd_open_core_file(chd_core_file*,int,chd_file*,chd_file** c){*c=nullptr;return CHDERR_NOT_SUPPORTED;}
inline const chd_header* chd_get_header(chd_file*){static chd_header h{};return &h;}
inline chd_error chd_read(chd_file*,uint32_t,void*){return CHDERR_NOT_SUPPORTED;}
inline void chd_close(chd_file*){}
