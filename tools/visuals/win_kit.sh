#!/bin/bash
# win_kit.sh NAME JOBDIR [RES] - one hidden Windows flight of a feature job (win4060 slot 2) through the kit (TRAIN.md rule 15: the kit takes and frees the lock),
#   then the judges. JOBDIR/job.env: MISSION PLAY LIMIT SHOTS="shot_clock=N" RENDER="k=v .."; JOBDIR/save = overlay for BSP64\user (only files the package does
#   not have: the feature cameras come in scripts/global/messagesender.lua, see r5.py overlay()). OVERLAY= (empty) = the package (PKG=DIR) has the cameras already. EXTRA = more d3d9.ini lines ('shader_dump=1' = every
#   shader compiled from its text, never a .cso by its date: TRAIN3_data has stale bush*.cso). Never wrap it in timeout. JUDGE = judges to run.
n=${1:?name}; J=${2:?job dir}; RES=${3:-1280x720}; HERE=$(cd "$(dirname "$0")" && pwd); export G=D:/BSP_work/ng2_visuals/runs/win; O=$G/out/w4060/$n
tasklist 2>/dev/null | grep -qi bsp_hybrid && { echo "RUN WAIT bsp_hybrid.exe runs on the main PC"; exit 3; }
MISSION=; PLAY=60; LIMIT=700; SHOTS=; RENDER=; . <(tr -d '\r' < "$J/job.env")
OPT=lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,ocean_v5_region=1,ocean_v5_shore=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1,thin=2,post_sun=1   # ring.cpp: options= replaces the shipped line
X=${EXTRA:-}; [ -z "$RENDER" ] || X="${X:+$X;}options=$OPT,$(echo $RENDER | tr ' ' ',')"; [ -z "$X" ] || X=" -D3d9Extra '$X'"
W4060_MACHINE=win4060_2 BSP_TESTDLL=D:/BSP_work/ng2_visuals/testdll/bsp_test.dll W4060_OVERLAY=${OVERLAY-$J/save} W4060_HR_ARGS="-Res $RES -Shots 999999999 -ShotClock ${SHOTS#*=}$X" \
  bash D:/BSP_work/kit/tools/win4060/w4060_run.sh "$n" "${PKG:-D:/BSP_work/train3/package/TRAIN3_data}" "$MISSION" "$PLAY" "" "$LIMIT"; rc=$?
[ -d "$O" ] && cp "$J/job.env" "$O/job.env"
for j in ${JUDGE-reef wake island}; do python -B "$HERE/${j}_judge.py" "$O" 2>&1 | tail -3 | tee -a "$O/JUDGE.txt"; done; exit $rc
