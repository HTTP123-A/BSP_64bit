#!/bin/bash
# MSL_PLANE.sh PACKAGE_DIR [MACHINE=win4060] [RUN]  - the missile keys of the player's jet (msl groups 23.12, own/weapons/parts/weapon_groups.cpp
#   planeMissileKeys), BSM01 Pearl Harbor. The test package gets scripts/missions/bsm/bsm_01_stationed_at_pearl.lua = the game's own +
#   tools/win4060/flights/msl_plane_tail.lua (an F-15 with AIM-9 + AIM-120C is spawned at mission clock 20 s and selected). Keys: 6 (AAM), 6 (next AAM),
#   G (next in the group), 5 (air-to-surface: the F-15 has none -> "NO AIR-TO-SURFACE MISSILE"), 1 (back to bombs / rockets or "ONLY MISSILES").
#   PASS = the F-15 was selected, >= 2 lines "plane missiles: WEAPON SELECTED: AAM" with two different AAM names (AIM-9 and AIM-120C), a line for 5,
#   0 Lua errors, no guest fault, runner not FAIL. Lines and pictures: out/w4060/MSLP_<RUN>/. Run it on a flight machine, never on the main PC.
#   The ship side (groups 6 / 7 on a ship) stays the msl3 flight (TRN9); the submarine key 5 needs a mission with a Typhoon / Akula / Kilo.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; N=MSLP_${3:-RUN}; T=$O/mslp_pkg_${3:-RUN}
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/bsm/bsm_01_stationed_at_pearl.lua
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)"; cat "$GAME/$S" $FD/msl_plane_tail.lua > "$T/BSP64/user/$S"; echo "mslp $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"
# keys (VK): 54 = 6, 71 = G, 53 = 5, 49 = 1. The F-15 comes at mission clock 20 s (W4060_SPEED 2: ~10 s), the keys from 40 s on
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:40;key:54;w:3;key:54;w:3;key:71;w:3;key:53;w:3;key:49;w:10;end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-2} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 5" bash $H/w4060_run.sh $N "$T" BSM01 300 "$STEPS" 900 > $O/r_$N.txt 2>&1
D=out/w4060/$N; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
grep -ah "MSLP " $D/engine.log 2>/dev/null | cut -c25-300 | head -40
grep -ah "plane missiles:" $D/*.log 2>/dev/null | head -40
sel=$(grep -ah "MSLP selected true" $D/engine.log 2>/dev/null | wc -l)
aam=$(grep -ah "plane missiles: WEAPON \(SELECTED\|EMPTY\): AAM" $D/*.log 2>/dev/null | wc -l)
kinds=$(grep -aoh "plane missiles: WEAPON \(SELECTED\|EMPTY\): AAM [^(]*" $D/*.log 2>/dev/null | sort -u | wc -l)
five=$(grep -ah "plane missiles: .*\(AGM\|AIR-TO-SURFACE\)" $D/*.log 2>/dev/null | wc -l)
le=$(grep -aci "lua error\|LUA ERR\|MSLP ERROR" $D/engine.log 2>/dev/null); gf=$(grep -ac "guest fault" $D/guest64.log 2>/dev/null)
w=""; [ "$sel" -ge 1 ] || w="$w the F-15 was not selected;"; [ "$aam" -ge 2 ] || w="$w $aam AAM selections (want >= 2);"; [ "$kinds" -ge 2 ] || w="$w $kinds AAM names (want AIM-9 and AIM-120C);"
[ "$five" -ge 1 ] || w="$w no answer to key 5;"; [ "${le:-0}" = 0 ] || w="$w $le Lua errors;"; [ "${gf:-0}" = 0 ] || w="$w $gf guest faults;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "MSL_PLANE $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") |${w:- F-15 selected, $aam AAM selections ($kinds names), key 5 answered, 0 Lua errors} | pictures $D/shots"; rm -rf "$G/${T:?}"
}
main "$@"
