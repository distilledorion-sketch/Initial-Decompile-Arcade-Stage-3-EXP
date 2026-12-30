cmake_minimum_required(VERSION 3.20)
project(IDAS_PC C CXX)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded)
file(TO_NATIVE_PATH "${CMAKE_SOURCE_DIR}" HERE)
set(H ${CMAKE_SOURCE_DIR}/hardware)
set(C ${H}/core)
if(WIN32)
  set(SYSTEM_PART ${C}/windows/fault_handler.cpp ${C}/windows/unwind_info.cpp ${C}/windows/win_vmem.cpp)
else()
  set(SYSTEM_PART ${C}/linux/common.cpp ${C}/linux/context.cpp ${C}/linux/posix_vmem.cpp ${C}/linux/unwind_info.cpp)
endif()
file(GLOB HW ${C}/hw/*/*.cpp ${C}/hw/sh4/*/*.cpp)
file(GLOB REST ${C}/imgread/ImgReader.cpp ${C}/imgread/common.cpp ${C}/imgread/isofs.cpp ${C}/imgread/cue.cpp ${C}/imgread/gdi.cpp
  ${C}/input/maplelink.cpp ${C}/network/ggpo.cpp ${C}/network/naomi_network.cpp ${C}/network/net_handshake.cpp ${C}/network/output.cpp ${C}/network/alienfnt_modem.cpp
  ${C}/oslib/directory.cpp ${C}/oslib/storage.cpp ${C}/reios/*.cpp ${C}/rend/*.cpp ${C}/rend/norend/*.cpp ${C}/rend/dx11/*.cpp ${C}/rend/dx11/oit/*.cpp
  ${C}/wsi/context.cpp ${C}/wsi/switcher.cpp ${C}/cheats.cpp ${C}/nullDC.cpp ${C}/serialize.cpp ${C}/stdclass.cpp ${C}/emulator.cpp ${C}/rec-x64/rec_x64.cpp ${C}/rec-x64/idas_blocks.cpp
  ${SYSTEM_PART}
  ${C}/deps/xbrz/xbrz.cpp ${C}/deps/md5/*.cpp ${C}/deps/md5/*.c ${C}/deps/chdpsr/*.cpp ${C}/deps/libelf/src/*.c ${C}/deps/nowide/src/*.cpp ${C}/deps/xxHash/xxhash.c)
set(L ${C}/deps/libretro-common)
set(OUTER ${L}/memmap/memalign.c ${L}/file/file_path.c ${L}/file/file_path_io.c ${L}/vfs/vfs_implementation.c ${L}/encodings/encoding_utf.c ${L}/compat/compat_strl.c ${L}/compat/fopen_utf8.c
  ${L}/compat/compat_strcasestr.c ${L}/file/retro_dirent.c ${L}/streams/file_stream.c ${L}/time/rtime.c ${L}/string/stdstring.c
  ${H}/shell/libretro/audiostream.cpp ${H}/shell/libretro/libretro.cpp ${H}/shell/libretro/LogManager.cpp ${H}/shell/libretro/option.cpp ${H}/shell/libretro/oslib.cpp ${H}/shell/libretro/storage.cpp ${H}/shell/libretro/vmu_xhair.cpp)
file(GLOB FRONT CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/front/*.cpp)
add_library(board STATIC ${HW} ${REST} ${OUTER})
target_include_directories(board PUBLIC front/shims ${C} ${C}/deps ${C}/deps/stb ${C}/deps/json ${H}/shell/libretro ${L}/include ${C}/deps/glm ${C}/deps/nowide/include ${C}/deps/libelf/include ${C}/deps/xxHash ${C}/deps/xbyak ${C}/deps/xbyak/xbyak)
if(NOT WIN32)
  # Linux: Direct3D 11 comes from DXVK (-DDXVK=folder it was installed to), window, sound and controls from SDL 2
  find_package(PkgConfig REQUIRED)
  pkg_check_modules(SDL2 REQUIRED sdl2)
  if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
  endif()
  set(CMAKE_CXX_FLAGS_RELEASE "-O2")
  set(CMAKE_C_FLAGS_RELEASE "-O2")
  target_include_directories(board BEFORE PUBLIC front/linux)
  target_include_directories(board PUBLIC ${DXVK}/include/dxvk ${SDL2_INCLUDE_DIRS})
  target_compile_definitions(board PUBLIC LIBRETRO HAVE_D3D11 XBYAK_NO_OP_NAMES XXH_STATIC_LINKING_ONLY FEAT_NO_MINIUPNPC _FILE_OFFSET_BITS=64)
  target_compile_options(board PUBLIC -g1 -w -fno-strict-aliasing -ffp-contract=off -fwrapv -msse4.1 -pthread -include ${CMAKE_SOURCE_DIR}/front/shims/limits_path.h "-ffile-prefix-map=${CMAKE_SOURCE_DIR}=.")
  file(GLOB LINUX_FRONT CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/front/linux/*.cpp)
  set(G ${C}/deps/imgui)
  add_executable(SH-4AGE ${FRONT} ${LINUX_FRONT} ${C}/deps/lzma/LzmaDec.c ${C}/deps/lzma/Alloc.c ${G}/imgui.cpp ${G}/imgui_cjk.cpp ${G}/imgui_draw.cpp ${G}/imgui_tables.cpp ${G}/imgui_widgets.cpp ${G}/backends/imgui_impl_dx11.cpp)
  set_source_files_properties(front/cpu.cpp PROPERTIES COMPILE_OPTIONS -mfma)
  target_include_directories(SH-4AGE PRIVATE ${G} ${G}/backends)
  target_compile_definitions(SH-4AGE PRIVATE IMGUI_DISABLE_DEMO_WINDOWS _7ZIP_ST)
  target_link_directories(SH-4AGE PRIVATE ${DXVK}/lib)
  target_link_libraries(SH-4AGE PRIVATE -Wl,--whole-archive board -Wl,--no-whole-archive dxvk_d3d11 dxvk_dxgi SDL2 dl pthread -static-libstdc++ -static-libgcc)
  set_target_properties(SH-4AGE PROPERTIES SKIP_BUILD_RPATH TRUE)
  target_link_options(SH-4AGE PRIVATE -rdynamic "-Wl,-rpath,$ORIGIN/lib" -Wl,-z,stack-size=16777216)
  return()
endif()
target_compile_definitions(board PUBLIC LIBRETRO HAVE_D3D11 _CRT_NONSTDC_NO_WARNINGS _CRT_SECURE_NO_WARNINGS _WINSOCK_DEPRECATED_NO_WARNINGS _WINSOCK_DEPRECATED_NO_WARNING NOMINMAX _USE_MATH_DEFINES _WIN32_WINNT=0x0A00 WINVER=0x0A00 XBYAK_NO_OP_NAMES XXH_STATIC_LINKING_ONLY FEAT_NO_MINIUPNPC)
target_compile_options(board PUBLIC "/d1trimfile:${HERE}" /GR /GS- /utf-8 /bigobj /Z7 /w /MP /EHsc /Zc:preprocessor /FIlimits_path.h $<$<COMPILE_LANGUAGE:CXX>:/Zc:__cplusplus>)
set(G ${C}/deps/imgui) # Dear ImGui (MIT), the F1 menu
add_executable(IDAS_PC WIN32 ${FRONT} front/program.rc ${C}/deps/lzma/LzmaDec.c ${C}/deps/lzma/Alloc.c ${G}/imgui.cpp ${G}/imgui_cjk.cpp ${G}/imgui_draw.cpp ${G}/imgui_tables.cpp ${G}/imgui_widgets.cpp ${G}/backends/imgui_impl_dx11.cpp)
target_include_directories(IDAS_PC PRIVATE ${G} ${G}/backends)
target_compile_definitions(IDAS_PC PRIVATE IMGUI_DISABLE_DEMO_WINDOWS _7ZIP_ST)
target_link_libraries(IDAS_PC PRIVATE board d3d11 d3dcompiler dxgi dxguid winmm ws2_32 iphlpapi mswsock shell32 ole32 user32 gdi32 xinput avrt dinput8 msimg32 dbghelp crypt32 wintrust)
target_link_options(IDAS_PC PRIVATE /WHOLEARCHIVE:board.lib /DEBUG /OPT:REF /OPT:ICF psapi.lib /STACK:16777216 /MANIFEST:NO /PDBALTPATH:%_PDB%)

# Built under a name of its own, so a running game is never in the way; tools/publish.sh puts it in place
set_source_files_properties(${G}/backends/imgui_impl_dx11.cpp PROPERTIES COMPILE_DEFINITIONS D3DCompile=idasCompile) # front/shaders.cpp
set_target_properties(IDAS_PC PROPERTIES OUTPUT_NAME IDAS_TEST)
