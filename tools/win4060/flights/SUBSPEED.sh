#!/bin/bash
# SUBSPEED.sh PACKAGE_DIR IJN08|USN21 [MACHINE=win4060]  - how fast the player's boat runs at each depth level ([realism] sub_speed), and GetBorderCross on
#   a map of 100 km ([scale_fire] big_map). IJN08: Type B (8 kn below), map 99 x 100 km; USN21: Gato (8.75 kn). The test package gets the mission's
#   script = the game's own + subspeed_tail.lua. DATA=<dir>: an overlay folder (scripts/...) laid into the package first (the table
#   zz_realism_x_sub_speed.lua when the installed data has none). Verdict: subspeed_judge.py on engine.log.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; K=${2:?IJN08 or USN21}; M=${3:-win4060}; O=out/package_test; mkdir -p $O out/w4060; FD=tools/win4060/flights; N=SBS_$K; T=$O/sbs_pkg_$K
case $K in IJN08) S=scripts/missions/ijn/ijn_8_north_sol.lua;; USN21) S=scripts/missions/usn/usn_sibuyan.lua;; *) echo "SUBSPEED INFRA: mission $K"; exit 2;; esac
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; [ -f "$GAME/$S" ] || { echo "SUBSPEED INFRA: no $GAME/$S"; exit 2; }
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)"; [ -z "${DATA:-}" ] || cp -r "$DATA/." "$T/BSP64/user/"
cat "$GAME/$S" $FD/subspeed_tail.lua > "$T/BSP64/user/$S"; echo "sbs $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:75;key:13;w:3;key:13;w:${SBS_WAIT:-420};end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-4} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} bash tools/win4060/w4060_run.sh $N "$T" $K 900 "$STEPS" 1500 > $O/r_$N.txt 2>&1
grep -a "SBS border\|SBS boat\|SBS night\|SBS ERROR\|accel: " out/w4060/$N/*.log | cut -c1-240 | head -30; tail -n1 $O/r_$N.txt | cut -c1-200
python -B $FD/subspeed_judge.py out/w4060/$N/engine.log --seen out/w4060/$N/guest64.log; rc=$?; rm -rf "$G/${T:?}"; return $rc
}
main "$@"
