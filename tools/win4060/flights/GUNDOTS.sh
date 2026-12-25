#!/bin/bash
# GUNDOTS.sh PACKAGE_DIR [MACHINE=win4060] [RUN]  - the gun-group sight icons of a SUBDOORS submarine (owner photo 23.12 iboat_6dots): IJN13 Yorktown, the
#   scene's I-111 (GUNDOTS_MISSION=BSM01: Pearl Harbor, a Type B spawned).
#   The test package gets the mission script = the game's own + tools/win4060/flights/gundots_tail.lua (a Type B I-boat,
#   VehicleClass 93, spawned at mission clock 15 s, invincible, surfaced, selected). Keys: 2 (the gun group) a few times once it is up.
#   PASS (runner) = the boat was selected, its weapon read "artilleryrole" at least once, 0 Lua errors, no guest fault, pictures in out/w4060/GUNDOTS_<RUN>/shots.
#   The icon count is read from the pictures: before the fix (B20.11) 1 above + 6 below the crosshair, after it 1 above (tools/checks/hud_group_dots.py VC 93).
#   Run it on a flight machine (win4060 / lg / lenovo), never on the main PC.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; N=GUNDOTS_${3:-RUN}; T=$O/gundots_pkg_${3:-RUN}
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; MI=${GUNDOTS_MISSION:-IJN13}; case $MI in IJN13) S=scripts/missions/ijn/ijn_13_yorktown.lua;; *) MI=BSM01; S=scripts/missions/bsm/bsm_01_stationed_at_pearl.lua;; esac
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)"; cat "$GAME/$S" $FD/gundots_tail.lua > "$T/BSP64/user/$S"; echo "gundots $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"
# keys (VK): 50 = 2 (IC_GUNC_ARTILLERY). The boat comes at mission clock 15 s (W4060_SPEED 2: ~8 s), surfaces, then 2 is pressed from 60 s on
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:60;key:50;w:8;key:50;w:8;key:50;w:15;key:50;w:15;end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-2} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 5" bash $H/w4060_run.sh $N "$T" $MI 300 "$STEPS" 900 > $O/r_$N.txt 2>&1
D=out/w4060/$N; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
grep -ah "GUNDOTS " $D/engine.log 2>/dev/null | cut -c25-300 | head -40
sel=$(grep -ah "GUNDOTS selected true" $D/engine.log 2>/dev/null | wc -l)
art=$(grep -ah "GUNDOTS t .* weapon artilleryrole" $D/engine.log 2>/dev/null | wc -l)
le=$(grep -aci "lua error\|LUA ERR\|GUNDOTS ERROR" $D/engine.log 2>/dev/null); gf=$(grep -ac "guest fault" $D/guest64.log 2>/dev/null)
w=""; [ "$sel" -ge 1 ] || w="$w the boat was not selected;"; [ "$art" -ge 1 ] || w="$w the gun group was never active;"; [ "${le:-0}" = 0 ] || w="$w $le Lua errors;"; [ "${gf:-0}" = 0 ] || w="$w $gf guest faults;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "GUNDOTS $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") |${w:- boat selected, gun group active $art times, 0 Lua errors} | pictures $D/shots"; rm -rf "$G/${T:?}"
}
main "$@"
