#!/bin/bash
# native_probe.sh - which hand-written own/ modules compile natively with gcc (no Windows headers, no -fpermissive, no oracle headers):
# the first step of the Ubuntu port. Compat for the MSVC words: compat_gcc.h + inc/intrin.h (Linux-only, never on the Windows path).
#   from the repo (Windows, Git Bash):  bash src/x64/clean/linux/native/native_probe.sh [folders...]   (default: the game-logic folders)
#   -> copies src/x64/clean (without generated_*/lanec_*) and src/x64/runtime headers to big ~/bsp_ci/agents/linuxhost/native,
#      compiles each .cpp there with g++ -fsyntax-only (nice 19, 12 jobs), prints per folder "ok/total" and the most common first errors.
# Result of a file: OK, or the first error line. Full log: native/out/probe.txt on big.
set -u
ROOT=$(cd "$(dirname "$0")/../../../../.." && pwd)
HOST=${HOST:-${BSP_BIG:-big}}
DIRS=${*:-own/physics own/ships own/weapons own/ai own/mission own/units own/planes}   # ALL = every hand-written own/ folder and own/*.cpp
cd "$ROOT/src/x64" || exit 2
tar --exclude='clean/own/generated_*' --exclude='clean/own/lanec_*' --exclude='*.tsv' -czf - clean runtime/*.h | \
  ssh "$HOST" "rm -rf ~/bsp_ci/agents/linuxhost/native/clean ~/bsp_ci/agents/linuxhost/native/runtime; mkdir -p ~/bsp_ci/agents/linuxhost/native/out && cd ~/bsp_ci/agents/linuxhost/native && tar -xzf -" || exit 2
ssh "$HOST" "cd ~/bsp_ci/agents/linuxhost/native && DIRS='$DIRS' bash -s" <<'EOF'
F="-std=c++20 -fsyntax-only -w -include clean/linux/native/compat_gcc.h -include clean/pre_x64.h -Iclean/linux/native/inc -Iclean -Iclean/lua/lua_cpp -Iclean/lua/gui -Iclean/lua -Iclean/gen_src/modules/lua_cpp -Iclean/gen_src/modules/gui -Iclean/gen_src/modules -Iclean/gen_src/dll -Iclean/gen_src"
one() { e=$(g++ $F "$1" 2>&1 | grep -m1 -E 'error|fatal'); [ -z "$e" ] && echo "OK $1" || echo "ERR $1 :: $e"; }
export -f one; export F
if [ "$DIRS" = ALL ]; then DIRS="own/top $(cd clean && ls -d own/*/ | grep -vE 'generated_|lanec_' | tr -d / | sed 's,^own,own/,' | tr '\n' ' ')"; fi
for d in $DIRS; do [ $d = own/top ] && ls clean/own/*.cpp || find clean/$d -name '*.cpp'; done | sort | xargs -P 12 -I{} nice -n 19 bash -c 'one {}' | sort > out/probe.txt
for d in $DIRS; do p="clean/$d/"; [ $d = own/top ] && p="clean/own/[^/]*\.cpp"; t=$(awk '{print $2}' out/probe.txt | grep -cE "^$p"); k=$(grep -cE "^OK $p" out/probe.txt); echo "$d $k/$t"; done
echo "ALL $(grep -c '^OK' out/probe.txt)/$(wc -l < out/probe.txt)"
echo "--- first errors, most common (file:line stripped):"
grep '^ERR' out/probe.txt | sed -E 's/^ERR [^ ]+ :: [^ ]+:[0-9]+:[0-9]+: //' | sed -E "s/'[^']*'/'X'/g" | sort | uniq -c | sort -rn | head -12
echo "--- headers named in first errors:"
grep '^ERR' out/probe.txt | sed -E 's/^ERR [^ ]+ :: ([^:]+):.*/\1/' | sort | uniq -c | sort -rn | head -12
echo "--- full compile (-c -O2) of the files with platform code, and the unit test of that code:"
for f in clean/own/lua64.cpp clean/own/crt.cpp clean/own/motion.cpp clean/own/shared/frame_jobs.cpp clean/own/lua_cpp.cpp clean/own/fx/water_rounds.cpp; do
  g++ ${F/-fsyntax-only/-c -O2} $f -o out/one.o 2>&1 | grep -m1 -E 'error' | sed "s,^,$f: ," ; done
g++ -std=c++20 -O2 -w -include clean/linux/native/compat_gcc.h -Iclean/linux/native/inc clean/linux/native/tests/platform_test.cpp -o out/platform_test -pthread && ./out/platform_test
EOF
