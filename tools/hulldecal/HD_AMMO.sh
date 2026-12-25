#!/bin/bash
# HD_AMMO.sh win|lx RUN on|dbg|off [FIXED_MODELS_DIR] - the hull decal ammo flight (ammo_tail.lua on TRN9), hidden. on = decals, quality high (the pictures);
#   dbg = the same with the decal boxes' rims ([render] hull_decals_dbg=2: which target carries marks); off = [damage_fx] hull_decals=0 (the plant and control).
#   FIXED_MODELS_DIR (models/ships/...): model fixes laid over the data (24.12: DDG-173 hull wedge, 3 LOD2). Private models are refused here.
#   win: first relink_win.py and stage_win.sh, then the shared kit, W4060_MACHINE (default win4060; win4060_2 = the same packages). lx: HD_KIT/a40/a40_feat.sh, HD_LX_PKG=pkg_fix = the program of relink_lx.sh.
#   [damage_model] ai_expected=0: every gun fires its historical shell (8 in APHE, 5 in/38 HE); with 1 the AI chose SAP for both (scouting flight 24.12).
#   Result: HD_WORK/runs/<RUN>; then ammo_judge.py ON DBG OFF.
HERE=$(cd "$(dirname "$0")" && pwd); P=${1:?win or lx}; RUN=${2:?run}; K=${3:?on, dbg or off}; MD=$4
WORK=${HD_WORK:-D:/BSP_work/hulldecal_t3}; KIT=${HD_KIT:-$WORK/kit}; J=$WORK/jobs/$RUN; PLAY=${HD_PLAY:-350}; S=scripts/missions/traininggrounds/community_allied.lua
case $K in on) D=1; DBG=0;; dbg) D=1; DBG=2;; off) D=0; DBG=0;; *) echo "on, dbg or off"; exit 2;; esac
[ -z "$MD" ] || ! find "$MD/models" -iname 'salem*' -o -iname 'kirov*' -o -iname 'stereg*' | grep -q . || { echo "REFUSED: a private model in $MD"; exit 2; }
rm -rf "${J:?}"; mkdir -p "$J"
if [ $P = lx ]; then tr -d '\r' < "$HERE/ammo_tail.lua" > "$J/tail.lua"; [ -z "$MD" ] || { mkdir -p "$J/save"; cp -r "$MD/models" "$J/save/"; }
cat > "$J/job.env" <<EOF
MISSION=TRN9; PLAY=$PLAY; SPEED=2; LIMIT=900; W=1600; H=900; SHOTS="shot_clock=1"; TAIL_SCRIPT=$S
INI="damage_fx.hull_decals=$D damage_fx.quality=3 damage_model.log_hits=3000 damage_model.ai_expected=0 damage_fx.log_marks=200"; RENDER="hull_decals_dbg=$DBG"; PKGDIR=${HD_LX_PKG:-pkg}
EOF
  LXF_OUT=$WORK/runs LXF_SLOTS=3 LXF_KEEP=1 bash "$KIT/a40/a40_feat.sh" fly "$RUN" "$J" > "$J/fly.txt" 2>&1; rc=$?; tail -8 "$J/fly.txt"; exit $rc; fi
# Windows: a package of stage_win.sh, the shared kit (TRAIN.md rule 15); pictures only while the views run (229 .. 325 s of the game)
export G=$WORK/winout W4060_MACHINE=${W4060_MACHINE:-win4060} W4060_SPEED=2 W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-7200} BSP_TESTDLL=${BSP_TESTDLL:-C:/BSP/w/t3prep/out/testdll/bsp_test.dll}
export W4060_HR_ARGS="-Shots 999999999 -ShotClock 40 -Res 1600x900" W4060_BURST=${HD_BURST:-229:96:40} BSP_TAR_TMP=${BSP_TAR_TMP:-/d/BSP_work/tmp}; mkdir -p "$G/out"; cp -n C:/BSP/g2d_wt/out/*ssh*.txt "$G/out/" 2>/dev/null
bash "${HD_WINKIT:-D:/BSP_work/kit/tools/win4060}/w4060_run.sh" "$RUN" "$WORK/winpkg/HD_$K" TRN9 $PLAY "" 1500 > "$J/fly.txt" 2>&1; rc=$?
rm -rf "${WORK:?}/runs/$RUN"; mkdir -p "$WORK/runs"; mv "$G/out/w4060/$RUN" "$WORK/runs/$RUN"; python -B "$HERE/ammo_thin.py" "$WORK/runs/$RUN" --delete; tail -3 "$J/fly.txt" | cut -c1-600; exit $rc
