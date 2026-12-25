#!/bin/bash
# range.sh NAME PLAN [k=v ...] - one hidden flight of the sailing range (helmrange.lua) on the A40; start several at once. PLAN = turns | form | island | shore | boats
#   boats MISSION=id: the untouched mission, boatwatch.lua only writes down where its ships go (boats.py judges)
# It only STARTS the flight (WAIT=1: waits and fetches); range_judge.sh judges finished runs on the A40, nothing is copied home.
# SPEED 2.5: at 60 frames/s a frame is 42 ms of game time, below the 50 ms the game cuts at (25.12: the same turn times as SPEED=1 to 0.5 s)
#   boats EARLY=1 (BSM03): its two harbour boats sail at t 60 instead of 2390, in the pose they have at 2390 (HEAD=164,161; HEAD=none: as they lie at t 60, 78 deg)
#   BIN=base|watch|fix...  SET=a|b (classes)  ONLY=p|c (one kind of order)  PLANT=n  PLAY=s  SPEED=n (game clock)  LAW="law=1 look=1"  LUA="more Lua in front"
# turns, form: the River Plate mission (WW2RPLT: open sea, no land, 42 km); island: the ship range TRN8 (two islands). judge.py reads run/guest64.log.
HERE=$(cd "$(dirname "$0")" && pwd); N=${1:?name}; PLAN=${2:?turns|form|island|shore|boats}; shift 2
BIN=base SET=a ONLY= PLANT= PLAY= SPEED=2.5 LAW="law=1 look=1" LUA= WAIT= MISSION=BSM03 EARLY= HEAD=164,161; for a in "$@"; do declare "${a%%=*}=${a#*=}"; done
JOBS=${HR_JOBS:-D:/BSP_work/aihelm/harness/jobs}; AH=${HR_AH:-D:/BSP_work/aihelm/tools/ah.sh}; J=$JOBS/$N; rm -rf "${J:?}"; mkdir -p "$J"
REM='HR_REMOVE = { "Exeter", "Ajax", "Achilles", "GrafSpee" }'; M=WW2RPLT; S=scripts/missions/newmis/ww2_river_plate.lua
case $PLAN in turns) PLAY=${PLAY:-1500};; form) PLAY=${PLAY:-1800};;
  island) PLAY=${PLAY:-3000}; M=TRN8; S=scripts/missions/traininggrounds/shipmods_allied.lua
    REM='HR_REMOVE = { "Captured Cargo", "Decomissioned DD", "Decomissioned SS", "Decomissioned CV", "Decomissioned CA", "Decomissioned BB" }; HR_RING = { x = 1500, z = -2000, r = 6500 }; HR_EDGE = 9500';;
  shore) PLAY=${PLAY:-2300}; M=TRN8; S=scripts/missions/traininggrounds/shipmods_allied.lua   # x z = the edge of the shoal (12 m), bear = the way to it, gx gz = behind it
    REM='HR_REMOVE = { "Captured Cargo", "Decomissioned DD", "Decomissioned SS", "Decomissioned CV", "Decomissioned CA", "Decomissioned BB" }; HR_EDGE = 9500
HR_LANES = { { x = 1250, z = 1250, bear = 90, gx = 5750, gz = -500 }, { x = 2400, z = -3250, bear = 90, gx = 6000, gz = -5000 }, { x = 3250, z = 1500, bear = 270, gx = -1750, gz = 3000 }, { x = 3250, z = -3000, bear = 270, gx = -750, gz = -1500 } }';;
  boats) PLAY=${PLAY:-1500}; M=$MISSION; S=scripts/global/smartweapons.lua;;
  *) echo "plan?"; exit 2;; esac
INI=; for k in $LAW trace=1 stat=1 $([ "$PLAN" = boats ] || echo test=turns) ${PLANT:+plant=$PLANT}; do INI="$INI helm.$k"; done
{ printf '\n-- helm range (tools/helm/range.sh)\nHR_PLAN = "%s"; HR_SET = "%s"; %s\n%s\n%s\n' "$PLAN" "$SET" "${ONLY:+HR_ONLY = \"$ONLY\"}" "$REM" "$LUA"; tr -d '\r' < "$HERE/helmrange.lua"; } > "$J/tail.lua"
[ "$PLAN" != boats ] || { [ -z "$EARLY" ] || printf '\nBW_EARLY = 60; BW_HEAD = { %s }\n' "$([ "$HEAD" = none ] || echo "$HEAD")"; tr -d '\r' < "$HERE/boatwatch.lua"; } > "$J/tail.lua"
cat > "$J/job.env" <<X
MISSION=$M; PLAY=$PLAY; LIMIT=$((PLAY * 2 + 1200)); ${SPEED:+SPEED=$SPEED;} BIN=$BIN; TAIL_SCRIPT=$S; INI="$INI"
X
export LXF_KEEP=1 LXF_WAIT=$([ -n "$WAIT" ] && echo 7200 || echo 1); bash "$AH" fly "$N" "$J" > "$J/fly.txt" 2>&1; echo "RANGE $N $PLAN bin $BIN set $SET plant ${PLANT:-0}: $([ -n "$WAIT" ] && grep -a '^RUN' "$J/fly.txt" | tail -1 | cut -c1-160 || { grep -q 'not done in 1 s' "$J/fly.txt" && echo started || cat "$J/fly.txt"; })"
