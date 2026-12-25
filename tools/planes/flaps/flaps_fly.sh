#!/bin/bash
# flaps_fly.sh lx|win NAME jm07|usn04 [plant]  - one hidden flight of flaps_tail.lua, then flaps_judge.py.
#   plant: [realism] plane_flaps=0 (nothing moves, no plane_flaps lines): the judge must FAIL it.
#   lx : a40_feat.sh of FLAPS_TOOLS (own copy, its BASE / OUT). win: w4060_run.sh of the kit (W4060_MACHINE), package FLAPS_PKG.
#   FLAPS_BIN=bin_flaps (lx): the package with the program of this branch (lane_inc.sh in FLAPS_TOOLS), else the package as it is.
# FLAPS_D = data folder (jobs/, runs/). FLAPS_SPEED (default 1), FLAPS_PLAY seconds.
set -u; HERE=$(cd "$(dirname "$0")" && pwd); P=${1:?lx|win}; N=${2:?name}; M=${3:?jm07|usn04}; PL=${4:-}; D=${FLAPS_D:-D:/BSP_work/ng2_flapsfire/flaps}; T=${FLAPS_TOOLS:-$D/tools}
J=$D/jobs/$N; rm -rf "${J:?}"; mkdir -p "$J"
[ -n "${FLAPS_SAVE:-}" ] && cp -r "$FLAPS_SAVE" "$J/save"                # lx: more files for the user overlay of this flight
case $M in
jm07) ID=JM07; S=scripts/missions/COTP-IJN/PRCPIJN/prcpijn_midway.lua
  C='{ think = "lua_Think", start = 45, cv = "Kaga-class 01", own = PARTY_JAPANESE, foe = PARTY_ALLIED, side = 90, classes = { 150, 158, 162, 37 }, deck = { 158, 150, 162 }, dive = { { cls = 158, race = JAPAN, ship = 37, shipRace = USA }, { cls = 158, race = JAPAN, ship = 37, shipRace = USA, new = true } } }';;
usn04) ID=USN04; S=scripts/missions/USN/usn_19_coralus.lua
  C='{ think = "Think", start = 12, cv = "Lexington-class01", own = PARTY_ALLIED, foe = PARTY_JAPANESE, side = 90, classes = { 101, 108, 113, 87 }, deck = { 108, 113, 101 }, dive = { { cls = 108, race = USA, ship = 87, shipRace = JAPAN }, { cls = 108, race = USA, ship = 87, shipRace = JAPAN, new = true } } }';;
*) echo "mission $M?"; exit 2;; esac
C=$C python -B - "$HERE/flaps_tail.lua" "$J/tail.lua" <<'EOF'
import os, sys
t = open(sys.argv[1], encoding='utf-8').read(); assert t.count('%CONFIG%') == 1
open(sys.argv[2], 'w', encoding='utf-8', newline='\n').write(t.replace('%CONFIG%', os.environ['C']))
EOF
if [ $P = lx ]; then
  I=; [ "$PL" = plant ] && I="realism.plane_flaps=0"
  cat > "$J/job.env" <<EOF
MISSION=$ID; PLAY=${FLAPS_PLAY:-520}; SPEED=${FLAPS_SPEED:-1}; LIMIT=1500; SHOTS="shot_clock=${FLAPS_SHOT:-1}"; TAIL_SCRIPT=$S; INI="$I"; BIN="${FLAPS_BIN:-}"; GAME_ARGS="skipLogos"
EOF
  { echo "state 13 900"; echo "clock 3"; echo "key Return"; for i in 1 2 3 4 5 6; do echo "w 4"; echo "key Return"; done; } > "$J/input.txt"
  bash "$T/a40_feat.sh" fly "$N" "$J" > "$J/fly.txt" 2>&1; cat "$J/fly.txt"
fi
if [ $P = win ]; then
  # Flown with the kit's runner (TRAIN.md rule 15). The mission script + tail goes over the staged package as W4060_OVERLAY; a script (or, for the plant, the
  # ini) the package itself holds wins over an overlay, so then a variant package of hard links is made and staged (1.4 GB). Results: FLAPS_WIN/out/w4060/NAME
  # -> FLAPS_D/runs/NAME, pictures as jpg.
  PK=${FLAPS_PKG:-D:/BSP_work/train3/package/TRAIN3_data}; W=${FLAPS_WIN:-$D/win}; GAME=${FLAPS_GAME:-C:/BSP/BSP_Source/out/game}; KIT=${BSP_KIT:-D:/BSP_work/kit}; OV=
  src=$PK/BSP64/user/$S; [ -f "$src" ] || src=$GAME/$S; [ -f "$src" ] || { echo "no $S"; exit 2; }
  if [ -f "$PK/BSP64/user/$S" ] || [ "$PL" = plant ]; then
    V=$J/$(basename "$PK"); mkdir -p "$V"; cp -rl "$PK/BSP64" "$V/" && cp "$PK/SHA256.txt" "$V/" || exit 2; X=$V/BSP64/user/$S; echo "flaps $N $PL" >> "$V/SHA256.txt"
    if [ "$PL" = plant ]; then I=$V/BSP64/bin/bsp_ultra.ini; rm -f "$I"; cp "$PK/BSP64/bin/bsp_ultra.ini" "$I" && python -B "$T/ini_set.py" "$I" realism.plane_flaps=0 || exit 2; fi
  else V=$PK; OV=$J/overlay; X=$OV/$S; fi
  mkdir -p "$(dirname "$X")"; rm -f "$X"; { cat "$src"; echo; cat "$J/tail.lua"; } > "$X"
  STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180"
  for i in 1 2 3 4 5 6; do STEPS="$STEPS;w:4;key:13"; done                  # no "end" step: the test module ends the run after PLAY seconds of game time
  export G=$W TMPDIR=${TMPDIR_D:-/d/BSP_work/tmp}; rm -rf "${W:?}/out/w4060/${N:?}"
  W4060_SPEED=${FLAPS_SPEED:-1} W4060_MACHINE=${W4060_MACHINE:-win4060_2} W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$W/out/testdll/bsp_test.dll} W4060_OVERLAY=$OV \
    W4060_HR_ARGS="-Shots 999999999 -ShotClock ${FLAPS_SHOT:-1}" bash "$KIT/tools/win4060/w4060_run.sh" "$N" "$V" $ID ${FLAPS_PLAY:-520} "$STEPS" 1700 > "$J/fly.txt" 2>&1
  echo "rc $? $(tail -n 1 "$J/fly.txt" | cut -c1-400)"; [ "$V" = "$PK" ] || rm -rf "${V:?}"
  rm -rf "$D/runs/${N:?}"; mv "$W/out/w4060/$N" "$D/runs/" || exit 2
  python -B - "$D/runs/$N/shots" <<'EOF'
import glob, os, sys
from PIL import Image
for f in glob.glob(os.path.join(sys.argv[1], '*.png')): Image.open(f).convert('RGB').save(f[:-4] + '.jpg', quality=90); os.remove(f)
EOF
fi
[ -f "$D/runs/$N/guest64.log" ] && python -B "$HERE/flaps_judge.py" "$D/runs/$N" "$M"
