#!/bin/bash
# BINOC.sh PACKAGE_DIR [MACHINE=win4060] [RUN] [CLASSES=59,7,1,295,381,974] - the binocular view from the bridge of several ship classes (owner 23.12:
#   on big ships the own superstructure filled the binoculars). TRN9 (community_allied) + tools/win4060/flights/binoc_tail.lua: every 60 s from clock 15
#   one class is spawned for the player and selected; the steps press mouse button 3 (the zoom toggle: 2x, 4x, 8x, down) at +15 s over the bow,
#   then turn the view left and press it again at +33 s. Pictures every 2 s of mission clock: out/w4060/BINOC_<RUN>/shots (frame_*_clock<10 x s>.png).
#   PASS = every class selected, (BINOC_ZOOM=mouse: mclick reached the game), 0 Lua errors, runner not FAIL. The pictures are judged by eye
#   (tools/win4060/flights/binoc_sheet.py makes the before / after sheet).
#   24.12 PASS also needs every class held selected >= 80 % of its minute and the binoculars seen up in its pictures over the bow and to the left (binoc_sheet.py --up).
#   BINOC_TOOLS=C:/BSP/w/train/tools/win4060: fly with the runner (w4060_run.sh) of another tree. BINOC_ZOOM=lua (default: the tail presses the zoom toggle) | mouse
#   (the steps' mclicks, which did not raise the binoculars on 24.12) | none. BINOC_PITCH=DY: a mouse move 0,DY before the first press of each class
#   (default none: the chase camera's own pitch, looking down at the bow). 24.12, not settled: the pitch a move gives differs per class and
#   flight (PITCHE -450: Yamato on the horizon with the 5.1 km target in the reticle, Baltimore sky; FIX6 -450 once: Yamato sky, the rest deck). Plants that must FAIL: BINOC_PLANT=noselect (never selects), BINOC_ZOOM=none.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; RUN=${3:-RUN}; CL=${4:-59,7,1,295,381,974}
O=out/package_test; mkdir -p $O out/w4060; H=${BINOC_TOOLS:-tools/win4060}; FD=tools/win4060/flights; N=BINOC_$RUN; T=$O/binoc_pkg_$RUN
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/traininggrounds/community_allied.lua
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)"
{ cat "$GAME/$S"; sed "s/%LIST%/$CL/; s/%PLANT%/${BINOC_PLANT:-}/; s/%ZOOM%/${BINOC_ZOOM:=lua}/" $FD/binoc_tail.lua; } > "$T/BSP64/user/$S"; echo "binoc $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"
n=$(echo "$CL" | tr ',' '\n' | wc -l)
CYC="mclick;w:3;mclick;w:3;mclick;w:3;mclick;w:3"; [ "$BINOC_ZOOM" = mouse ] || CYC="w:3;w:3;w:3;w:3"   # lua / none: the tail presses (or not), the steps keep the timing and the turn
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION played 10.:400;w:2;key:13"
for k in $(seq 1 $n); do s=$((15 + 60 * (k - 1) + 15)); STEPS="$STEPS;until:MISSION played $((s / 10 * 10)).:200;w:$((s % 10));${BINOC_PITCH:+move:0:$BINOC_PITCH;}w:1;$CYC;move:-${BINOC_TURN:-300}:0;w:3;$CYC"; done
STEPS="$STEPS;w:20;end"   # 24.12: past +60 s of the last class, so its "held" line is written
rm -rf "out/w4060/${N:?}"; W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 2" bash $H/w4060_run.sh $N "$T" TRN9 $((60 * n + 60)) "$STEPS" $((60 * n + 900)) > $O/r_$N.txt 2>&1
E=out/w4060/$N/engine.log; HR=out/w4060/$N/hidden_run.txt; V=$(tail -n1 $O/r_$N.txt | cut -c1-200)
grep -a "BINOC " $E | cut -c1-200
sel=$(grep -ac "BINOC [0-9]* class [0-9]* selected" $E); le=$(grep -aci "lua error\|LUA ERR" $E); mc=$(grep -ac "mclick: [1-9]" $HR)
# 24.12: selected once is not enough: the camera must stay on the ship through the binocular presses (held = 1 s looks with it selected, of all looks)
lost=$(grep -a "BINOC [0-9]* class [0-9]* held " $E | awk '{for(i=1;i<=NF;i++) if($i=="held"){h=$(i+1); m=$(i+3)}; if (m == 0 || h < 0.8 * m) n++} END {print n+0}')
held=$(grep -ac "BINOC [0-9]* class [0-9]* held " $E); nocb=$(grep -ac "NO SPAWN CALLBACK" $E)
w=""; [ "$sel" = "$n" ] || w="$w $sel of $n classes selected;"; [ "$held" = "$n" ] && [ "$lost" = 0 ] || w="$w $lost of $held classes not held 80 % of their minute;"; [ "$nocb" = 0 ] || w="$w $nocb spawns without callback;"
UP=$(python -B $FD/binoc_sheet.py --up out/w4060/$N 2>&1); echo "$UP"; nup=$(printf '%s\n' "$UP" | grep -c "NOT UP\|no class selected"); [ "$nup" = 0 ] || w="$w binoculars not up for $nup classes (pictures);"   # 24.12: the picture shows the binoculars (binoc_sheet.py --up)
[ "$le" = 0 ] || w="$w $le Lua errors;"; { [ "$BINOC_ZOOM" != mouse ] || [ "$mc" -gt 0 ]; } || w="$w mclick reached no window;"; [ -n "${BINOC_PLANT:-}" ] && w="$w PLANT ${BINOC_PLANT};"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "BINOC $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") |${w:- $sel classes selected and held, binoculars up in each, zoom $BINOC_ZOOM, 0 Lua errors} | pictures out/w4060/$N/shots"; rm -rf "$G/${T:?}"
}
main "$@"
