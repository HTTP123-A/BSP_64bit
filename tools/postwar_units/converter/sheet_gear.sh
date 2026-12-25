#!/bin/bash
# sheet_gear.sh OUT_DIR BEFORE_ROOT unit... : <OUT_DIR>/<unit>_gear.png = the installed plane (<PW_OUT>/fixed) and the one in BEFORE_ROOT, gear down and
# in flight (end of every animation: gear, doors, flaps, hook), seen from below / side / front. Blender renders of the MMOD's LOD0, not game pictures.
cd "$(dirname "$0")" || exit 2; eval "$(python -B paths.py)"; export OPENBLAS_NUM_THREADS=1 OMP_NUM_THREADS=1
O=$1; B=$2; shift 2; mkdir -p "$O"
one() {   # mmod, texture folder, out prefix
  mkdir -p $3; python -B m2obj.py $1 $3 0 0 $2 > /dev/null && "$P_BLENDER" -b --factory-startup -t 4 -P rend_below.py -- $3/m.obj $3/r > $3/blender.log 2>&1 || echo "RENDER FAIL $3"; }
for u in "$@"; do R=$(python -B paths.py units | tr ' ' '\n' | grep "^$u:" | cut -d: -f2); X=${P_TMP}sheet_$u; rm -rf "$X"; mkdir -p "$X"; A=()
  for w in before after; do D=$B/$u; [ $w = after ] && D=${P_OUT}fixed/$u; T=$D/models/textures
    one $D/$R $T $X/$w; python -B retract_pose.py $D/$R $X/${w}_up.mmod all > /dev/null && one $X/${w}_up.mmod $T $X/${w}_up
    N=$(echo $w | tr a-z A-Z); A+=("$X/$w/r|$N gear down" "$X/${w}_up/r|$N in flight: gear + flaps at the end of their animation"); done
  python -B msheet.py "$O/${u}_gear.png" "$u: landing gear before / after (Blender render of the MMOD, LOD0; not a game picture)" "${A[@]}"; echo "SHEET $O/${u}_gear.png"; done
