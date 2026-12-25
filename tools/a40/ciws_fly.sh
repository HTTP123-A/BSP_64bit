#!/bin/bash
# ciws_fly.sh [RUN] - runs ON the A40 in ~/bsp_farm/bspgame: BSM03 with a CIWS ship while the mouse goes round in circles (tools/win4060/flights/ciws_tail.lua; what it
#   proves: ciws_judge.py). A copy of the package A40_PKG (default pkg) in /dev/shm gets the mission script and [aa] ciws_log=0.25; the installed one is not touched.
#   Needs beside it: ciws_tail.lua, ciws_judge.py, ini_set.py, a40_fly.sh. CIWS_CLASS=n: another ship; CIWS_LAYER=dir: the data layer (tools/scale_release_stage/ciws_layer.py stage).
#   Last line: "CIWS flight: PASS|FAIL"; pictures of the mount: runs/CIWS_<RUN>/*.jpg (shots 1..6).
main() {
H=$(cd "$(dirname "$0")" && pwd); B=$HOME/bsp_farm/bspgame; cd "$B" || exit 2; N=CIWS_${1:-1}; S=scripts/missions/bsm/bsm_03_running_the_palawan_passage.lua
P=/dev/shm/bsp_farm/bspgame/$N; rm -rf "${P:?}"; mkdir -p "$P" && cp -a "$B/${A40_PKG:-pkg}/BSP64" "$P/" && ln -sfn "$P" "$B/pkg_$N" || { echo "CIWS flight INFRA: no copy of the package"; exit 2; }
U=$P/BSP64/user; mkdir -p "$U/$(dirname $S)"; { cat "game/$S"; sed "s/^CIWS_CLASS = .*/CIWS_CLASS = ${CIWS_CLASS:-985}/" "$H/ciws_tail.lua"; } > "$U/$S"; [ -z "$CIWS_LAYER" ] || cp -r "$CIWS_LAYER"/. "$U/"
python3 -B "$H/ini_set.py" "$(find "$P/BSP64" -name bsp_ultra.ini | head -1)" aa.ciws=1 aa.ciws_log=0.25 || { echo "CIWS flight INFRA: ini"; exit 2; }
# 49 = key 1 (the AA group). One circle = 8 moves, about 5 s; 40 circles last over the raids at 70, 110 and 150 s of mission clock
circle="move:240:0 move:170:-60 move:0:-90 move:-170:-60 move:-240:0 move:-170:60 move:0:90 move:170:60"; steps=(until:"screen open":90 key:13 until:"signed in as":90 key:13 until:"MISSION start":900 w:25 key:49 w:1 key:49)
for i in $(seq 1 40); do steps+=($circle w:2); [ $((i % 7)) != 0 ] || steps+=(shot:$((i / 7)) key:49); done
A40_PKG=pkg_$N bash "$H/a40_fly.sh" "$N" "mission=BSM03;play=280;end=1" "" "${steps[@]}" "until:MISSION RESULT:900"; rm -rf "${P:?}" "$B/pkg_$N"
python3 -B "$H/ciws_judge.py" $(ls runs/$N/*.log runs/$N/*.txt)
}
main "$@"
