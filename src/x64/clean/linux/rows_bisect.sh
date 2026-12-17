#!/bin/bash
# rows_bisect.sh "TEST" "SIGN": finds the C++ row behind a failure of a Linux host test (run on big in the agent folder, after linux_sim.sh built ./sim).
# SIGN = an extended regex of the failure in TEST's output (e.g. "endless loop"). TEST runs with the exe for the first k addresses of the player's
# chosen rows (ROWS_LIST, ROWS_EXE) and ours for the rest; binary search for the smallest k whose output has no SIGN: the culprit is address k.
#   bash clean/linux/rows_bisect.sh "./sim ships Fletcher" "endless loop"
T="$1"; S="$2"; W=$(mktemp -d)
export ORA_EXE=$PWD/../fn_ora/bsp_hybrid.exe GAME=$PWD/game/scripts KEYS=$PWD/clean/linux/settings_keys.tsv LC_ALL=C
ROWS_LIST=$W/all.txt timeout 900 nice -n 19 setarch -R $T > /dev/null 2>&1
n=$(wc -l < $W/all.txt); [ "$n" -gt 0 ] || { echo "rows_bisect: no rows listed"; exit 2; }
bad() { head -n $1 $W/all.txt > $W/exe.txt; ROWS_EXE=$W/exe.txt timeout 900 nice -n 19 setarch -R $T 2>&1 | grep -qE "$S"; }
bad 0 || { echo "rows_bisect: no \"$S\" with every row ours"; exit 2; }
bad $n && { echo "rows_bisect: \"$S\" also with every row the exe's (not a row)"; exit 2; }
lo=0; hi=$n                                     # bad lo, not bad hi
while [ $((hi - lo)) -gt 1 ]; do m=$(((lo + hi) / 2)); if bad $m; then lo=$m; else hi=$m; fi; echo "rows_bisect: exe for $lo still fails, for $hi not"; done
echo "rows_bisect: culprit $(sed -n ${hi}p $W/all.txt) (\"$S\" goes away when the exe runs the first $hi of $n addresses, not $lo)"
rm -rf $W
