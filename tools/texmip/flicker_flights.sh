#!/bin/bash
# flicker_flights.sh PACKAGE_DIR [MACHINE=win4060] [VARIANTS...] - one hidden flight per renderer variant on ONE machine: TRN9 with the
# flicker_scene.py overlay (ships at rest, still script camera), burst of every frame from mission second 24 for 4 s, 1280x720,
# then flicker_frames.py on the ship boxes. Result: out/w4060/FLK_<variant>/ (shots + flicker.json). Variants (renderer [v] keys added to
# the owner's options of ring.cpp OPT): base | noshadow (shadow_off=1) | nothin (thin=0) | nosun (post_sun=0) | taa (upscaler=taa) |
# noaniso (aniso=0) | nomsaa (msaa=1) | nosea (ocean_v5=0)
# FLK_RES (default 1280x720): the game size. 24.12 train 2: a hidden run (session 0 of win4060 / LG / Lenovo) lists 18 display modes without
# 1280x720, and the game falls back to 640x480 ('d3d9: device 640x480' in guest64.log; train 1 FLK_* frames 640x480). 1920x1080 is in the list:
# FLK_RES=1920x1080 there, and the queue-line boxes x1.5 (same 16:9 view) for flicker_frames.py.
PK=${1:?package}; M=${2:-win4060}; shift 2; V=${*:-base noshadow nothin nosun taa noaniso}
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,ocean_v5_region=1,ocean_v5_shore=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1,thin=2,post_sun=1"
G=${G:-C:/BSP/g2d_wt}; H=$(cd "$(dirname "$0")" && pwd)
for v in $V; do
  case $v in base) X="";; noshadow) X=",shadow_off=1";; nothin) X=",thin=0";; nosun) X=",post_sun=0";; taa) X=",upscaler=taa";; noaniso) X=",aniso=0";; nomsaa) X=",msaa=1";; nosea) X=",ocean_v5=0";; *) echo "unknown $v"; continue;; esac
  O="${OPT//,thin=2/}"; O="$O$X"; [ $v = nothin ] || O="$O,thin=2"; [ $v = noaniso ] && O="${O//aniso=16,/}"; [ $v = nomsaa ] && O="${O//msaa=4,/}"; [ $v = nosun ] && O="${O//,post_sun=1/}"; [ $v = nosea ] && O="${O//ocean_v5=1,/}"
  N=FLK_$v
  W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-7200} W4060_BURST=24:4:1 W4060_HR_ARGS="-Shots 999999999 -ShotClock 0 -Res ${FLK_RES:-1280x720} -D3d9Extra 'options=$O'" \
    bash $G/tools/win4060/fly_any.sh --on $M $N "$PK" TRN9 45 "" 900 2>&1 | tail -1
  echo "$v done $(date +%T): $(ls $G/out/w4060/$N/shots 2>/dev/null | wc -l) frames, $(grep -a -m1 -o 'd3d9: device [0-9]*x[0-9]*' $G/out/w4060/$N/guest64.log 2>/dev/null) (asked ${FLK_RES:-1280x720})"
done
