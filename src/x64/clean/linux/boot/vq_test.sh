#!/bin/bash
# vq_test.sh - VirtualQuery of the Linux boot against /proc/self/maps (vq_test.cpp), then the plants: each kind of change left out of the page table must
# be found. From anywhere, Linux + g++; no game files.
cd "$(dirname "$0")/../../.." || exit 2; B=clean/linux/boot; T=$(mktemp -d); trap 'rm -rf "$T"' EXIT; BAD=0
F="-std=c++20 -O2 -g1 -w -pthread -include clean/linux/native/compat_gcc.h"
g++ $F -I$B/inc -Iruntime -c runtime/mem.cpp -o $T/mem.o && g++ $F -I$B/inc -Iruntime -c $B/vq_test.cpp -o $T/t.o && g++ $F -Iclean/linux/native/inc -c $B/vq_test_native.cpp -o $T/n.o || { echo "VQ BUILD FAILED"; exit 2; }
g++ $F -Iclean/linux/native/inc -Dbsp_vm_protect=not_in_the_program -c $B/vq_test_native.cpp -o $T/n_plant.o
g++ -pthread -o $T/vq $T/t.o $T/mem.o $T/n.o && g++ -pthread -o $T/vq_native $T/t.o $T/mem.o $T/n_plant.o || { echo "VQ LINK FAILED"; exit 2; }
timeout 300 $T/vq | grep -v "^log:"; [ ${PIPESTATUS[0]} = 0 ] || BAD=1
timeout 300 env G64_VQ=check $T/vq short 2>&1 | tail -2; [ ${PIPESTATUS[0]} = 0 ] || BAD=1
plant() { local n="$1"; shift; timeout 300 "$@" > $T/out 2>&1; if grep -q "^VQ FAIL" $T/out; then echo "plant $n: caught ($(grep -m1 -oE 'WRONG \([a-z ]*\)' $T/out))"; else echo "plant $n: NOT CAUGHT"; tail -3 $T/out; BAD=1; fi; }
for p in vqcommit vqdecommit vqprotect; do plant $p env BOOT_RT_PLANT=$p $T/vq; done; plant native_direct $T/vq_native
[ $BAD = 0 ] && echo "VQ TEST: ok" || echo "VQ TEST: FAILED"; exit $BAD
