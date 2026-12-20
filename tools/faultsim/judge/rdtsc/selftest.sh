#!/bin/bash
# selftest.sh: proof of fs_rdtsc.cpp (run on big or any x86-64 Linux). OK = deterministic; planted old behaviour (ORA_RDTSC=0) must FAIL.
cd "$(dirname "$(readlink -f "$0")")" && T=$(mktemp -d) && g++ -std=c++20 -O1 selftest.cpp fs_rdtsc.cpp -Wl,--wrap,sigaction -o $T/st || exit 9
$T/st; a=$?; ORA_RDTSC=0 $T/st; b=$?; rm -rf $T
echo "new rdtsc exit $a (want 0), planted old rdtsc exit $b (want 1)"; [ $a = 0 ] && [ $b = 1 ]
