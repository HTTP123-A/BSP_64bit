#!/bin/bash
# lx_fly.sh ID RUN [pctest] [PLAY_S=1560] [SPEED=3] [quick] - a hidden flight of a round-3 mission on the Linux test machine pctest, from the main PC
# (B20.12 NEWMIS3; no game ever runs on the main PC). Stage: D:/BSP_work/newmis3/st_<ID> (lx_stage.sh ID) or NM3_STAGE. quick: the script is staged again
# from tools/newmis/lua (pack.py --quick) - for Lua-only changes. Result: D:/BSP_work/newmis3/flights/<ID>_<RUN>/ (summary.txt, engine.log,
# shots), the verdict line "NM3 <ID> PASS|FAIL ..." on stdout. On pctest: ~/bsp_kit/logs/runs/newmis3_<ID>_<RUN>.
# 24.12: straight to pctest (tools/linuxfly/pctest.py), nothing on big: the third word "big" is refused (the owner's play machine).
# Env, passed on to nm3_fly.sh: NM3_PKG=<Linux package folder on pctest, e.g. '~/bsp_release_test/L20.11b'>, NM3_GAME=<game data folder there>, NM3_LUA, SHOT_CLOCK,
#      NM3_CPUS, NM3_DRY=1 (all but the game's start; verdict "NM3 <ID> DRY ok").
ID=${1:?id}; RUN=${2:?run}; HOST=${3:-pctest}; PLAY=${4:-1560}; SP=${5:-3}; Q=${6:-}
HERE=$(cd "$(dirname "$0")" && (pwd -W 2>/dev/null || pwd)); NM=$(dirname "$HERE"); W=${NM3_WORK:-D:/BSP_work/newmis3}; ST=${NM3_STAGE:-$W/st_$ID}; L=$W/flights/${ID}_$RUN
PC="python -B $NM/../linuxfly/pctest.py"; D=bsp_kit/logs/runs/newmis3_${ID}_$RUN
$PC machine "$HOST" || exit 2
case "$ID$RUN" in *[!A-Za-z0-9_.-]*) echo "NM3 INFRA ID and RUN: letters, digits, _ . - only"; exit 2;; esac
[ -f "$ST/files.tsv" ] || { echo "NM3 $ID INFRA no stage $ST (lx_stage.sh $ID)"; exit 2; }
rm -rf "${L:?}"; mkdir -p "$L"
python -B "$HERE/pack.py" "$ST" "$ID" "$L/ov.tar" ${Q:+--quick} || exit 2
NEWMIS_ONLY3=$ID python -B "$NM/flight_tail.py" "$ID" > "$L/tail.lua" || exit 2
K=$($PC kit newmis_fly "$HERE/nm3_fly.sh") && $PC put "$D" "$L/ov.tar" "$L/tail.lua" || { echo "NM3 $ID INFRA upload"; exit 2; }
E=""; for v in NM3_PKG NM3_GAME NM3_LUA SHOT_CLOCK NM3_CPUS NM3_DRY; do [ -z "${!v}" ] || E="$E $v=$(printf %q "${!v}")"; done
$PC run "$E bash $K/nm3_fly.sh $ID ~/$D $PLAY $SP" < /dev/null > "$L/remote.txt" 2>&1
if [ -n "$NM3_DRY" ]; then V=$(grep -a '^NM3 ' "$L/remote.txt" | tail -1); echo "${V:-NM3 $ID DRY FAIL ($(tail -2 "$L/remote.txt" | tr '\n' ' ' | cut -c1-200))}"; case "$V" in *" DRY ok"*) exit 0;; *) exit 1;; esac; fi
$PC get "$D" "$L" summary.txt boot.txt shots run/engine.log; [ -f "$L/run/engine.log" ] && mv "$L/run/engine.log" "$L/" && rmdir "${L:?}/run"
V=$(grep -a '^NM3 ' "$L/summary.txt" 2>/dev/null | tail -1); [ -n "$V" ] || V="NM3 $ID FAIL | no summary ($(tail -2 "$L/remote.txt" | tr '\n' ' ' | cut -c1-200))"
echo "$V [$HOST $RUN]" | tee "$L/verdict.txt"; case "$V" in *" PASS "*) exit 0;; *) exit 1;; esac
