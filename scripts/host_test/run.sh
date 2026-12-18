#!/bin/sh
# Plays Road Trip on this computer (not the board): a driver that mostly
# holds A and steers, for many frames, saving a frame of each view it reaches
# to scripts/host_test/shots/*.ppm.
#
#     sh scripts/host_test/run.sh [frames] [seed] [cheat]      (from the sketch folder)
#
# inc/ stands in for the CHGame library, enough to see the layout.
set -e
cd "$(dirname "$0")"
rm -rf shots; mkdir -p shots
clang++ -std=c++17 -O1 -g -fsanitize=undefined -fno-sanitize-recover=undefined -Wno-everything \
    -Iinc -I../.. main.cpp ../../src/*.cpp ../../src/*/*.cpp -o roadtrip_host
./roadtrip_host "${1:-100000}" "${2:-1}" ${3:+"$3"}
