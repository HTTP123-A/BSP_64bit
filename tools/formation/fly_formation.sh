#!/bin/bash
# fly_formation.sh PACKAGE_DIR [MACHINE=lg] [RUN] [MISSION=USN13] - a hidden flight of the formation screen's zoom / pan / drag (B20.11 deployzoom,
# src/x64/clean/own/menu/formation_view.cpp). Never the main PC (refused here; the owner plays there).
#   The test package gets the Controls tables of this tree (tools/keys/keys_patch.py stage -> BSP64/user/scripts/datatables: IC_FORM_ZOOM 112,
#   IC_FORM_PAN 113, rows "Formation zoom in / out", "Formation pan (hold)"), the test module of this tree with test.ini formation=30
#   (src/x64/test/formation_test.cpp: 30 s after the player steers a ship with a formation group the screen opens as Orders > Formations
#   does (HudOrder_OpenSubmenu 5F98B0), the cursor goes to the middle), and these steps:
#     '=' x3 (zoom in), '-' x8 (zoom out to the limit), '=' x6 (about 2x), then the test puts the cursor on a member ship and the steps press,
#     move and release the left mouse button (a drag at about 2x). A picture every SHOT_EVERY frames (default 90).
#   PASS = the module's box line came (circle at 90 % of the height), zoom in / out / in seen on the screen object, the zoom limits held
#   (module lines within 0.55 .. 8), the drag started and "FORMTEST drop PASS" (the dropped ship sits under the cursor by the game's own
#   mapping, off < 0.01), no STOP / CRASH, no 'FORMTEST FAIL'. Log: out/w4060/FV_<RUN>/guest64.log, pictures out/w4060/FV_<RUN>/shots.
#   MISSION: USN13 (Enterprise with escorts: the player's ship has a unit group). IJN12 is a lone submarine: no Formations there.
#   FV_PLANT=1: PLANT, the train1 driver call (interface 42, formation=10:old): the screen is never entered, the line must say FAIL.
#   FV_FLY_TREE (flight tools, default C:/BSP/g2d_wt), FV_DLL_DIR (where the test dll of this tree is built, default out/testdll).
main() {
G=$(cd "$(dirname "$0")/../.." && pwd); cd "$G" || exit 2; PK=${1:?package dir}; M=${2:-lg}; RUN=${3:-RUN}; MIS=${4:-USN13}; N=FV_${M}_$RUN; O=out/package_test
case "$M" in main) echo "REFUSED: never the main PC (the owner plays there)"; exit 2;; esac
FLY=${FV_FLY_TREE:-C:/BSP/g2d_wt}                        # the flight tools (w4060_run.sh, machines/*.env incl. the Lenovo); output lands in $FLY/out/w4060/$N
T=${FV_PKG_TMP:-D:/BSP_work/tmp}/fv_pkg_${M}_$RUN; mkdir -p $O "$(dirname "$T")"
python -B tools/keys/keys_patch.py stage C:/BSP/BSP_Source/assets out/keys_stage >/dev/null || exit 2
DD=${FV_DLL_DIR:-out/testdll}; bash tools/win4060/build_testdll.sh "$DD" >/dev/null 2>&1 || { echo "test dll build failed"; exit 2; }
grep -q 'keys .*formation' "$DD/bsp_test.dll.info" || { echo "test dll without formation="; exit 2; }
FI=formation=30; [ "${FV_PLANT:-0}" = 1 ] && FI=formation=30:old   # 30 s: after the intro fade of USN13 (FV_lg_H2: opened at 10.5 s, closed by it at once)
rm -rf "${T:?}"; cp -r "$PK" "$T" || exit 2
mkdir -p "$T/BSP64/user/scripts/datatables"; cp out/keys_stage/after/tables/*.lua "$T/BSP64/user/scripts/datatables/"
echo "formation keys $(cat out/keys_stage/after/tables/*.lua | sha256sum | cut -c1-16)" >> "$T/SHA256.txt"
I() { local s=""; for _ in $(seq "$2"); do s="$s;key:$1;w:1"; done; printf '%s' "${s#;}"; }   # key VK N times, one a second
STEPS="until:profile: screen open:180;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180;w:5;key:13;w:3;key:13"
STEPS="$STEPS;until:FORMTEST opened:300;w:4;$(I 187 3);w:4;$(I 189 8);w:4;$(I 187 6);until:FORMTEST cursor on member:60;w:3"
STEPS="$STEPS;mdown;w:1;move:30:-20;w:1;move:30:-20;w:1;mup;w:4;end"
[ "${FV_PLANT:-0}" = 1 ] && STEPS="until:profile: screen open:180;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180;w:5;key:13;w:3;key:13;until:FORMTEST FAIL:200;w:20;end"   # PLANT: the driver must give up (no screen entered)
rm -rf "$FLY/out/w4060/${N:?}"
BSP_TESTDLL=$(cygpath -w "$(cd "$DD" && pwd)/bsp_test.dll") G=$FLY W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-3600} \
  W4060_HR_ARGS="-Shots 999999999 -ShotClock 0 -D3d9Extra 'shot_every=${SHOT_EVERY:-90}' -TestIni '$FI'" \
  bash "$FLY/tools/win4060/w4060_run.sh" $N "$T" $MIS 900 "$STEPS" 1500 > $O/r_$N.txt 2>&1
L=$FLY/out/w4060/$N/guest64.log; V=$(tail -n1 $O/r_$N.txt | cut -c1-200)
grep -a "formation_view\|FORMTEST" "$L" | cut -c1-260 | head -60
w=""
grep -aq "formation_view: formation screen" "$L" || w="$w module never ran;"
f=$(grep -a 'FORMTEST FAIL' "$L" | head -1 | sed 's/.*FORMTEST FAIL: //' | cut -c1-160); [ -n "$f" ] && w="$w driver: $f;"
# the circle's share of the visible height at zoom 1: 2 R / (box height x vf), vf = the GUI frame's height factor (module line "aspect wf vf")
fit=$(grep -a "formation_view: zoom 1.00 " "$L" | head -1 | awk '{for(i=1;i<=NF;i++){if($i=="box")h=$(i+3);if($i=="radius")r=$(i+1);if($i=="aspect")v=$(i+2)} if(h>0&&v>0)printf "%.3f", 2*r/(h*v)}')
awk -v f="${fit:-0}" 'BEGIN{exit !(f > 0.88 && f < 0.92)}' || w="$w circle at ${fit:-?} of the screen height at zoom 1, want 0.90;"
grep -aq "FORMTEST seen zoom in:" "$L" || w="$w no zoom in by '=';"
grep -aq "FORMTEST seen zoom out:" "$L" || w="$w no zoom out by '-';"
grep -aq "FORMTEST drag started" "$L" || w="$w the left mouse did not start a drag;"
grep -aq "FORMTEST drop PASS" "$L" || w="$w drop not under the cursor ($(grep -a 'FORMTEST drop\|FORMTEST FAIL' "$L" | head -1 | cut -c1-160));"
z=$(grep -ao "formation_view: zoom [0-9.]*" "$L" | awk '{print $3}' | sort -g | sed -n '1p;$p' | tr '\n' ' ')
for v in $z; do awk -v v="$v" 'BEGIN{exit !(v < 0.6 || v > 8.001)}' && w="$w zoom $v beyond the limits;"; done
case "$V" in *STOP*|*CRASH*) w="$w runner: $V";; esac
echo "FORMATION $([ -z "$w" ] && echo PASS || echo FAIL)$([ "${FV_PLANT:-0}" = 1 ] && echo ' (PLANT: want FAIL)') $M $(basename "$PK") | circle ${fit:-?} of the height, zoom range ${z:-none} |${w:- zoom, limits, drag exact} | runner: $V | log $L"
rm -rf "${T:?}"
}
main "$@"
