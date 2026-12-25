#!/bin/bash
# fly_formation_linux.sh [RUN] [MISSION=USN13] [LANE=deployzoom] - the formation screen flight (fly_formation.sh) on Linux big, hidden (Xvfb, no sound):
# the lane's bsp_boot_rows (lane_build.sh of this tree), the test driver with formation=30 (G64_TEST) and the input script tools/formation/fv_linux.txt
# (G64_INPUT: SDL key / mouse events, the way a player's keyboard and mouse come in), the Controls tables of this tree in the run's overlay.
#   Result: out/linux/fv_RUN/{boot.txt,shots/*.png}; last line FORMATION_LINUX PASS|FAIL with the same conditions as fly_formation.sh.
main() {
G=$(cd "$(dirname "$0")/../.." && pwd); cd "$G" || exit 2; RUN=${1:-RUN}; MIS=${2:-USN13}; LANE=${3:-deployzoom}
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; T="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" | cut -d= -f2)"; O=out/linux/fv_$RUN
python -B tools/keys/keys_patch.py stage C:/BSP/BSP_Source/assets out/keys_stage >/dev/null || exit 2
rm -rf out/linux/fv_overlay "$O"; mkdir -p out/linux/fv_overlay/scripts/datatables "$O"; cp out/keys_stage/after/tables/*.lua out/linux/fv_overlay/scripts/datatables/
cp tools/formation/fv_linux.txt out/linux/fv_overlay/
bash "$MOD/tools/autotest/ub.sh" big "$LANE" "rm -rf fv_input; mv fv_overlay fv_input && echo UPLOADED" out/linux/fv_overlay | tail -1 | grep -q UPLOADED || { echo "upload failed"; exit 2; }
LB_NAME=$LANE M1_EXTRA="d3d9 test" bash src/x64/clean/linux/boot/m1_run.sh \
  "export G64_TEST='mission=$MIS;play=900;end=1;formation=30' M3_ARGS='skipLogos skipTitle' M3_OVERLAY_ADD=\$HOME/bsp_ci/agents/$LANE/fv_input SHOT_EVERY=${SHOT_EVERY:-90} M3_TAIL=80; bash clean/linux/boot/m3_input.sh fv_$RUN ../fv_input/fv_linux.txt 900" > "$O/run.txt" 2>&1
ssh -o BatchMode=yes "$T" "cd ~/bsp_ci/agents/$LANE/x64/fv_$RUN && tar cz boot.txt shots" | tar xz -C "$O" || echo "fetch failed"
L=$O/boot.txt; tail -3 "$O/run.txt"
grep -a "formation_view\|FORMTEST\|INPUT mark" "$L" | cut -c1-260 | head -60
w=""
grep -aq "formation_view: formation screen" "$L" || w="$w module never ran;"
fit=$(grep -a "formation_view: zoom 1.00 " "$L" | head -1 | awk '{for(i=1;i<=NF;i++){if($i=="box")h=$(i+3);if($i=="radius")r=$(i+1);if($i=="aspect")v=$(i+2)} if(h>0&&v>0)printf "%.3f", 2*r/(h*v)}')
awk -v f="${fit:-0}" 'BEGIN{exit !(f > 0.88 && f < 0.92)}' || w="$w circle at ${fit:-?} of the screen height at zoom 1, want 0.90;"
grep -aq "FORMTEST seen zoom in:" "$L" || w="$w no zoom in by '=';"
grep -aq "FORMTEST seen zoom out:" "$L" || w="$w no zoom out by '-';"
grep -aq "FORMTEST drag started" "$L" || w="$w the left mouse did not start a drag;"
grep -aq "FORMTEST drop PASS" "$L" || w="$w drop not under the cursor ($(grep -a 'FORMTEST drop\|FORMTEST FAIL' "$L" | head -1 | cut -c1-160));"
z=$(grep -ao "formation_view: zoom [0-9.]*" "$L" | awk '{print $3}' | sort -g | sed -n '1p;$p' | tr '\n' ' ')
for v in $z; do awk -v v="$v" 'BEGIN{exit !(v < 0.6 || v > 8.001)}' && w="$w zoom $v beyond the limits;"; done
grep -aqE "STOP|guest fault" "$L" && w="$w $(grep -aE 'STOP|guest fault' "$L" | head -1 | cut -c1-120);"
echo "FORMATION_LINUX $([ -z "$w" ] && echo PASS || echo FAIL) big $LANE | circle ${fit:-?} of the height, zoom range ${z:-none} |${w:- zoom, limits, drag exact} | shots $(ls "$O/shots" 2>/dev/null | wc -l) | log $L"
}
main "$@"
