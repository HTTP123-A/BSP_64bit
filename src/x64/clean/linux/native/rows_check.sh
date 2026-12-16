#!/bin/bash
# rows_check.sh - unit test of C++ rows against the exe's translation, on big: the oracle (fn_ora: random and learned cases, edge values, 300 a function)
# with OUR files compiled natively (plain g++, compat_gcc.h) linked in place of its own bodies.
#   bash src/x64/clean/linux/native/rows_check.sh "own/hot_math.cpp own/hot_pose.cpp" 413920 414DB0 ...      (from the repo, Git Bash)
# TOL=1e-5: relative tolerance of the comparison (our rule for float code: ULP / 1e-5); default 0 = bit-equal.
# Prints one line per function: equal / diff / ... with the oracle's detail. Stage: big ~/bsp_ci/agents/linuxhost/native (native_probe.sh copies the tree).
set -u
FILES=$1; shift; VAS="$*"
ROOT=$(cd "$(dirname "$0")/../../../../.." && pwd); HOST=${HOST:-${BSP_BIG:-big}}
cd "$ROOT/src/x64" || exit 2
tar --exclude='clean/own/generated_*' --exclude='clean/own/lanec_*' --exclude='*.tsv' -czf - clean runtime/*.h | \
  ssh "$HOST" "rm -rf ~/bsp_ci/agents/linuxhost/native/clean; mkdir -p ~/bsp_ci/agents/linuxhost/native/rows && cd ~/bsp_ci/agents/linuxhost/native && tar -xzf -" || exit 2
ssh "$HOST" "cd ~/bsp_ci/agents/linuxhost/native && FILES='$FILES' VAS='$VAS' TOL='${TOL:-0}' bash -s" <<'EOF'
R=../../fn_ora
F="-std=c++20 -O2 -g1 -Iclean/linux/native/inc -I$R/rt_gcc -w -fwrapv -fno-strict-aliasing -fno-delete-null-pointer-checks -ffp-contract=off -fno-math-errno -fno-stack-protector -fcf-protection=none -fno-pie -DBSP_ORACLE_RUNTIME -include clean/linux/native/compat_gcc.h -include clean/pre_x64.h -Iclean -Iclean/gen_src/modules/lua_cpp -Iclean/gen_src/modules/gui -Iclean/gen_src/modules"
objs=; for f in $FILES own/gui_call.cpp; do o=rows/$(echo $f | tr / _).o; g++ $F -c clean/$f -o $o 2>&1 | grep -m3 error && exit 1; objs="$objs $o"; done
[ -f rows/nocov.o ] || g++ -std=c++20 -I$R/rt -I$R/rt_gcc -I$R -w -fpermissive -O1 -c $R/nocov.cpp -o rows/nocov.o
g++ -no-pie -Wl,-Ttext-segment=0x70000000 -o rows/ora_rows $R/o/rt.o $R/o/world.o $R/o/cmp.o $R/o/uc.o $R/o/batch.o $R/o/b_entry.o $objs rows/nocov.o -Wl,--whole-archive $R/o/core.a -Wl,--no-whole-archive -ldl 2>&1 | grep -E "undefined|multiple" | head -5
cd rows && cp ../$R/recipes.txt ../$R/dict.txt . && BSP_REF_EXE=$PWD/../$R/bsp_hybrid.exe timeout 1200 nice -n 19 ./ora_rows --tol $TOL test $VAS 2>&1 | grep -E '^[0-9A-F]{8}' | cut -c1-300
EOF
