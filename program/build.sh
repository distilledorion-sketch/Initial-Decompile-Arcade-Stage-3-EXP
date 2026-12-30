#!/bin/sh
# Builds SH-4AGE on Linux. Needed: gcc 13 or newer, cmake, ninja, pkg-config, SDL 2 (libsdl2-dev), and DXVK built as a native library:
#   git clone --recursive -b v3.2.1 https://github.com/doitsujin/dxvk && cd dxvk
#   meson setup --buildtype release --prefix "$HOME/dxvk-native" build && ninja -C build install
# Then: sh build.sh "$HOME/dxvk-native"      The result is in the folder "out".
set -e
cd "$(dirname "$0")"; D="$1"; [ -d "$D/include/dxvk" ] || { echo "Usage: sh build.sh FOLDER_OF_DXVK"; exit 1; }
cmake -G Ninja -S . -B build -DDXVK="$D" && ninja -C build SH-4AGE
mkdir -p out/lib out/data/dc; cp build/SH-4AGE out/; cp -L "$D"/lib*/libdxvk_d3d11.so.0 "$D"/lib*/libdxvk_dxgi.so.0 out/lib/
cp data/Roboto-Medium.ttf data/intro.wav out/data/; cp data/dc/* out/data/dc/
