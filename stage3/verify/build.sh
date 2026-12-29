#!/bin/sh
# usage: build.sh <test name> <output directory> [module sources...]
set -e
here=$(cd "$(dirname "$0")" && pwd); name=$1; out=$2; shift 2
g++ -std=c++17 -O2 -mfma -ffp-contract=off -Wall -Wextra -Wno-misleading-indentation -Werror "$here/$name.cpp" "$@" -o "$out/$name"
