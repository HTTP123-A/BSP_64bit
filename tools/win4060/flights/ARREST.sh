#!/bin/bash
# ARREST.sh PACKAGE_DIR [MACHINE=win4060] [RUN]  - carrier landings on the arresting wires ([carrier] arrest, own/planes/arrest.h), JM07 Midway.
#   The test package gets PRCPIJN/jm07.lua = the game's own + tools/win4060/flights/arrest_tail.lua: at mission clock 40 s up to 4 slots of a
#   player carrier launch, 70 s later they are told to land on it; the camera then sits behind the stern (pictures every 2 s, ARREST_BURST for a film).
#   PASS = >= 1 plane down on the deck ("arrest: plane .. down"), every plane down ends in a TRAP or BARRIER line, none lost to the wires
#   (planes down == traps + barriers once the flight ends), 0 Lua errors, runner not FAIL. Lines and pictures: out/w4060/ARR_<RUN>/.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; N=ARR_${3:-RUN}; T=$O/arr_pkg_${3:-RUN}
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/COTP-IJN/PRCPIJN/jm07.lua
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)"; cat "$GAME/$S" $FD/arrest_tail.lua > "$T/BSP64/user/$S"; echo "arr $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:75;key:13;w:3;key:13;w:${ARR_WAIT:-600};end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-2} W4060_BURST=${ARREST_BURST:-} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 2" bash $H/w4060_run.sh $N "$T" JM07 900 "$STEPS" 1500 > $O/r_$N.txt 2>&1
D=out/w4060/$N; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
grep -ah "ARR " $D/engine.log 2>/dev/null | cut -c25-300 | head -60
grep -ah "arrest:" $D/*.log 2>/dev/null | head -80
down=$(grep -ah "arrest: plane .* down on deck" $D/*.log 2>/dev/null | wc -l); trap=$(grep -ah "arrest: plane .* TRAP wire" $D/*.log 2>/dev/null | wc -l); bar=$(grep -ah "arrest: plane .* BARRIER" $D/*.log 2>/dev/null | wc -l)
le=$(grep -aci "lua error\|LUA ERR\|ARR ERROR" $D/engine.log 2>/dev/null)
w=""; [ "$down" -ge 1 ] || w="$w no plane came down on the deck;"; [ $((trap + bar)) -ge "$down" ] || w="$w $down down but $trap traps + $bar barriers;"; [ "${le:-0}" = 0 ] || w="$w $le Lua errors;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "ARREST $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") |${w:- $down down, $trap traps, $bar barriers, 0 Lua errors} | pictures $D/shots"; rm -rf "$G/${T:?}"
}
main "$@"
