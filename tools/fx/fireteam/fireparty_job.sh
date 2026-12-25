#!/bin/bash
# fireparty_job.sh NAME [KEY=VALUE ...]  - writes the job dir $FP_JOBS/NAME (job.env, tail.lua, save/) of a FIREPARTY flight for a40_feat.sh / a40_run.sh.
#   FIRE=gun|pool  SHIPS='{23,"fletcher"},{19,"northampton"}'  CAMS='{eye x,y,z, at x,y,z, s},...'  AIM='{x,y,z}'  WIN=90 BURN=60 HOLD=0 GUN=18 GUN_M=1200
#   LAYER=new (the hosestream data, 4 files over the package) | none (the data of TRAIN3_data as it is: the plant)   INI="crew.fire_spray_cut=1 ..."
#   EXTRA="LUA code after FP_CFG"   SHOTS="shot_clock=2"   PLAY=seconds (default: 25 + ships x WIN)
#   MISSION=IJN06 (or, VIA=scoring, any mission that loads scoring.lua: CHG04)   Windows: VIA=scoring, W4060_OVERLAY=J/save, the ini stays the package's own (INI= is for Linux only)
set -e
N=${1:?name}; shift
FIRE=gun; SHIPS='{23,"fletcher"}'; CAMS='{-24,16,-52,0,4,-34,20},{24,16,-52,0,4,-34,15},{-26,12,-20,0,4,-34,15},{-2,34,-36,0,3,-34,15},{26,12,-20,0,4,-34,15}'; WIN=90; BURN=60; HOLD=0; GUN=18; GUN_M=1200; KEEP=0.5
LAYER=new; INI="crew.deck=2"; EXTRA=; AIM=nil; SHOTS="shot_clock=2"; PLAY=; SPEED=; MISSION=IJN06; VIA=
for kv in "$@"; do k=${kv%%=*}; v=${kv#*=}; case $k in FIRE|SHIPS|CAMS|WIN|BURN|HOLD|GUN|GUN_M|KEEP|LAYER|INI|EXTRA|AIM|SHOTS|PLAY|SPEED|MISSION|VIA) printf -v $k %s "$v";; *) echo "unknown $k"; exit 2;; esac; done
HERE=$(cd "$(dirname "$0")" && pwd); J=${FP_JOBS:-D:/BSP_work/ng2_flapsfire/fire/jobs}/$N; DATA=${FP_LAYER:-D:/BSP_work/ops/ultra/f5_hosestream/data/overlay}
rm -rf "$J"; mkdir -p "$J/save"
[ $LAYER = none ] || cp -r "$DATA/." "$J/save/"
n=$(grep -o '{[0-9]*,"' <<< "$SHIPS" | wc -l); PLAY=${PLAY:-$((25 + n * WIN))}
{ echo "FP_CFG = { fire = \"$FIRE\", burn = $BURN, hold = $HOLD, win = $WIN, gun = $GUN, gun_m = $GUN_M, keep = $KEEP, aim = $AIM, ships = { $SHIPS }, cams = { $CAMS } }"; echo "$EXTRA"
  sed 's/THINKFN/lua_Think/g' "$HERE/fireparty_tail.lua"; } > "$J/tail.lua"
printf 'MISSION=%s\nPLAY=%s\nLIMIT=%s\nTAIL_SCRIPT=scripts/missions/ijn/ijn_6_indian.lua\nSHOTS="%s"\nINI="%s"\nSPEED=%s\n' "$MISSION" "$PLAY" "$((PLAY + 600))" "$SHOTS" "$INI" "$SPEED" > "$J/job.env"
# VIA=scoring: everything as a plain overlay of new files (the same on Linux, save/, and on Windows, W4060_OVERLAY=J/save, where a file of the package stays the
# package's): scoring.lua of the game (FP_SCORING) + the tail, the hose rows again in zzz_fire_team_look.lua under other .pes names
if [ "$VIA" = scoring ]; then [ -f "${FP_SCORING:?the scoring.lua of the game, scripts/datatables/scoring.lua}" ] || exit 2
  mkdir -p "$J/save/scripts/datatables/autoload"; sed -i 's/^FP_CFG = {/FP_CFG = { defer = true,/' "$J/tail.lua"; { cat "$FP_SCORING"; echo; echo "if table and SetThink and SpawnNew and not FP then      -- the file is also loaded at the start of the game, in a state without these, and twice by some missions"; cat "$J/tail.lua"; echo "end"; } > "$J/save/scripts/datatables/scoring.lua"
  if [ $LAYER != none ]; then ( cd "$J/save"; for f in particles/fireteam_hose_*.pes; do mv $f ${f/fireteam_hose_/fireteam_look_}; done; python -B "$HERE/fireparty_rows.py" scripts/datatables/autoload/zz_fire_team.lua scripts/datatables/autoload/zzz_fire_team_look.lua; rm scripts/datatables/autoload/zz_fire_team.lua ); fi
  sed -i '/^TAIL_SCRIPT=/d' "$J/job.env"; fi
echo "$J: $n ships, play $PLAY s, fire $FIRE, layer $LAYER, ini $INI"
