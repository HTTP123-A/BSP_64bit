#!/usr/bin/env bash
# Fuzz lon song song tren may Ubuntu (ngoai CI). Moi SEED chay trong ban chep rieng (tranh build chung .so).
#   bash ~/bsp_ci/fuzz_par.sh <ten> <seed_dau> <seed_cuoi> <lenh voi {SEED}> [mutate_lenh]
# Nguon: ~/bsp_ci/src (da dong bo). Ket qua: ~/bsp_ci/fuzz/<ten>/s<SEED>.log + summary.txt
set -u
NAME="$1"; S0="$2"; S1="$3"; CMD="$4"; MUT="${5:-}"
CI="$HOME/bsp_ci"; W="$CI/fuzz/$NAME"
rm -rf "$W"; mkdir -p "$W"
export PATH="$CI/venv/bin:$PATH" BSP_VANILLA_EXE="$CI/samples/bsp_vanilla.exe" PYTHONDONTWRITEBYTECODE=1
run() {  # $1 = nhan, $2 = lenh
  local d="$W/w_$1"; mkdir -p "$d"; cp -r "$CI/src/migrate" "$d/"
  ( cd "$d" && bash -c "$2" ) > "$W/$1.log" 2>&1; echo "rc=$?" >> "$W/$1.log"
}
for s in $(seq "$S0" "$S1"); do run "s$s" "${CMD//\{SEED\}/$s}" & done
[ -n "$MUT" ] && run mutate "$MUT" &
wait
{ echo "# fuzz $NAME $(hostname) $(date '+%F %T')"; for f in "$W"/*.log; do echo "$(basename "$f" .log): $(grep -E '^RESULT' "$f" | tail -1) $(tail -1 "$f")"; done; } > "$W/summary.txt"
rm -rf "$W"/w_*
cat "$W/summary.txt"
