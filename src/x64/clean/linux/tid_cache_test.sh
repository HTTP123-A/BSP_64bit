#!/bin/bash
# tid_cache_test.sh - tid_cache_test.cpp against the three Linux shims; plants: the fork handler does not clear the cache / one cache for all threads. Linux, g++; DXVK=<dxvk-native prefix> for the third shim (its windows.h).
X=$(cd "$(dirname "$0")/../.." && pwd); DXVK="${DXVK:-$HOME/bsp_native/dxvk-native}"; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; BAD=0
run() {   # NAME HEADER INCLUDES
  g++ -std=c++20 -O2 -w -fpermissive -DSHIM_H="\"$2\"" $3 "$X/clean/linux/tid_cache_test.cpp" -o $T/t -lpthread -ldl 2> $T/err || { echo "$1: COMPILE FAILED"; head -5 $T/err; return 2; }
  timeout 100 $T/t; }
shim() {   # NAME HEADER INCLUDES
  echo "$1:"; run "$1" "$2" "$3" || BAD=1
  D=$(dirname "$2")/tid_plant_$$; trap 'rm -rf "$T" "$D".*' EXIT; cp "$2" $D.fork.h; sed -i 's/\[\] { tidCache() = 0; }/[] {}/' $D.fork.h; cp "$2" $D.shared.h; sed -i 's/{ thread_local DWORD t = 0; return t; }/{ static DWORD t = 0; return t; }/' $D.shared.h
  for p in fork shared; do cmp -s "$2" $D.$p.h && { echo "  plant $p: NOT PLACED"; BAD=1; continue; }
    run "$1 plant $p" $D.$p.h "$3" > $T/out 2>&1; case $? in 1) echo "  plant $p: caught ($(tail -1 $T/out))";; *) echo "  plant $p: NOT CAUGHT"; tail -3 $T/out; BAD=1;; esac; done; rm -f "$D".*; }
shim "boot shim" "$X/clean/linux/boot/inc/windows.h" "-I$X/clean/linux/boot/inc"
shim "native shim" "$X/clean/linux/native/inc/windows.h" "-I$X/clean/linux/native/inc"
shim "d3d9 shim" "$X/d3d9/linux/d3d9_posix.h" "-DNOMINMAX -I$X/renderer/linux -I$DXVK/include/dxvk"
[ $BAD = 0 ] && echo "tid cache test: ok" || echo "tid cache test: FAILED"; exit $BAD
