#!/usr/bin/env bash
# Hoi quy offline lon cho cac module migrate (ngoai CI thuong). Chay tren ban chep ~/bsp_ci/regress/<may>.
#   bash ~/bsp_ci/regress.sh <seed_goc> <so_job> [phan,...]   (phan: flight,physics,collide,guns,lua)
# Moi may dung seed_goc khac nhau (mau doc lap). Ket qua: ~/bsp_ci/regress/out/summary.md + logs.
set -u
SEED0="${1:-1}"; JOBS="${2:-$(nproc)}"; PARTS="${3:-flight,physics,collide,guns,lua}"
CI="$HOME/bsp_ci"; W="$CI/regress/work"; OUT="$CI/regress/out"
rm -rf "$CI/regress"; mkdir -p "$W" "$OUT"
cp -r "$CI/src/migrate" "$W/"
M="$W/migrate"
export PATH="$CI/venv/bin:$PATH" BSP_VANILLA_EXE="$CI/samples/bsp_vanilla.exe" BSP_LIVE_EXE="$CI/samples/bsp_live.exe" PYTHONDONTWRITEBYTECODE=1 PYTHONIOENCODING=utf-8
want() { case ",$PARTS," in *",$1,"*) return 0 ;; esac; return 1; }
SUM="$OUT/summary.md"
echo "# Hoi quy $(hostname) $(date '+%F %T') seed_goc=$SEED0 job=$JOBS" > "$SUM"
row() { echo "| $1 | $2 | $3 |" >> "$SUM"; }
echo "| phan | buoc | ket qua |" >> "$SUM"; echo "|---|---|---|" >> "$SUM"
run() {  # $1 phan $2 buoc $3 lenh -> log, ket qua = dong RESULT/CI cuoi hoac rc
  local log="$OUT/$1__$2.log"
  ( bash -c "$3" ) > "$log" 2>&1; local rc=$?
  local r; r=$(grep -E '^(RESULT|CI collide|=+ .*(passed|failed)|.*passed|.*failed)' "$log" | tail -1)
  row "$1" "$2" "rc=$rc ${r//|//}"
}

# ---- flight (P1/P2 CoreLaw, integrator; harness rieng cua Codex o flight/harness)
if want flight; then
  F="$M/flight/harness"
  run flight build "cd '$F' && bash build.sh"
  for g in "$F"/golden/*.jsonl.gz; do
    fp=""; case "$g" in *_pc53*) fp="--fpcw pc53" ;; esac   # golden PC53 (integrator luong worker) so voi ban _pc53
    run flight "golden_$(basename "$g" .jsonl.gz)" "cd '$F' && python run_harness.py $fp --check-golden '$g' --lib '$F/build/libbsp_phys_ref.so'"
  done
  # fuzz Unicorn PC24: chia seed theo job
  for j in $(seq 0 $((JOBS - 1))); do
    s=$((SEED0 + j))
    ( cd "$F" && python run_harness.py --n 20000 --seed "$s" --lib "$F/build/libbsp_phys_ref.so" > "$OUT/flight__fuzz_s$s.log" 2>&1 ) &
  done; wait
  for f in "$OUT"/flight__fuzz_s*.log; do row flight "$(basename "$f" .log)" "$(grep -E '^RESULT' "$f" | tail -1)"; done
  run flight "mutate_s$SEED0" "cd '$F' && python run_harness.py --n 2000 --seed $SEED0 --mutate --mut-n 300 --lib '$F/build/libbsp_phys_ref.so'"
fi

# ---- physics (P3 tau, shipphys): lib x64 = .so dat ten bspship.dll (ship_lib.py nap theo duong dan)
if want physics; then
  P="$M/physics"
  run physics build "mkdir -p '$P/build/x64' && g++ -std=c++17 -O2 -fPIC -shared -ffp-contract=off -fno-fast-math -I'$P/include' '$P/src/ship_hydro.cpp' '$P/src/ship_motion.cpp' -o '$P/build/x64/bspship.dll' && echo RESULT: ok"
  run physics "pytest_x64" "cd '$P/verify' && python -m pytest -q -p no:cacheprovider -k 'not x86' 2>&1"
fi

# ---- collide (dyn_collide/dyn_fast thay doi 09/12 11:16)
if want collide; then
  run collide ci_fuzz "cd '$M' && bash collide/tools/ci_fuzz.sh --dyn 20000 --near 5000 --dmg 500000 --seed $((SEED0 * 1000 + 1)) --jobs $JOBS"
fi

# ---- guns (19 ham)
if want guns; then
  for j in $(seq 0 $((JOBS - 1))); do
    s=$((SEED0 + j)); d="$W/g$s"; mkdir -p "$d"; cp -r "$M/guns" "$M/harness" "$d/"
    ( cd "$d" && bash guns/ci/run_guns_linux.sh 20000 "$s" > "$OUT/guns__s$s.log" 2>&1 ) &
  done; wait
  for f in "$OUT"/guns__s*.log; do row guns "$(basename "$f" .log)" "$(grep -E '^RESULT' "$f" | tail -1)"; done
fi

# ---- lua (luaSmartTick: C++ port cac he moi tick vs Lua 5.1.5 that; x64, khong PC24)
if want lua; then
  L="$M/lua"; LS="$L/lua51/lua-5.1.5/src"; LB="$W/luab"; mkdir -p "$LB"
  printf '#pragma once\n#define _PC_24 0\n#define _PC_53 0\n#define _MCW_PC 0\nstatic inline int _controlfp_s(unsigned*, unsigned, unsigned) { return 0; }\n' > "$LB/msvc_shim.h"
  run lua build "cd '$LB' && for c in '$LS'/*.c; do case \$(basename \$c) in lua.c|luac.c|print.c) continue;; esac; gcc -O2 -c \$c -o \$(basename \$c .c).o || exit 1; done && ar rcs liblua51.a *.o && g++ -std=c++20 -O2 -ffp-contract=off -include '$LB/msvc_shim.h' -I'$L/include' -I'$LS' '$L/test/sys_diff.cpp' liblua51.a -o sys_diff -lm && echo RESULT: ok"
  for sn in ch:sys_world.lua sw:sw_world.lua auto:auto_world.lua; do
    s="${sn%%:*}"; w="${sn#*:}"
    run lua "sys_diff_$s" "cd '$L/test' && '$LB/sys_diff' work/${s}_sys.lua $w 30 1200"
  done
fi

cat "$SUM"
