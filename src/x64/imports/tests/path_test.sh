#!/bin/bash
# path_test.sh - plan L3 check on Linux: build path_test (one g++, nice 10) and run it on an ext4 copy of the game folder, then with the plant.
#   bash imports/tests/path_test.sh <game folder copy>        (run from src/x64; the list is imports/tests/path_list.tsv, made on Windows)
# Last line: L3 PASS (path_test PASS and the plant CAUGHT) or L3 FAIL.
set -u
GAME=${1:?usage: path_test.sh <game folder>}
HERE=$(cd "$(dirname "$0")" && pwd)
OUT=${PATH_TEST_OUT:-$HERE/../../o}
mkdir -p "$OUT"
nice -n 10 g++ -std=c++20 -O2 -g1 -Wall -o "$OUT/path_test" "$HERE/path_test.cpp" "$HERE/../linux/file_posix.cpp" || { echo "L3 FAIL: build"; exit 1; }
"$OUT/path_test" "$GAME" "$HERE/path_list.tsv"; a=$?
FILE_POSIX_PLANT=case "$OUT/path_test" "$GAME" "$HERE/path_list.tsv" --expect-fail | tail -1; b=${PIPESTATUS[0]}
if [ $a -eq 0 ] && [ $b -eq 0 ]; then echo "L3 PASS"; else echo "L3 FAIL (test $a, plant $b)"; exit 1; fi
