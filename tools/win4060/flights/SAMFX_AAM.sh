#!/bin/bash
# SAMFX_AAM.sh PACKAGE_DIR DATA_OVERLAY [MACHINE=lg] [RUN=RUN]  - the air-to-air side of SAMFX.sh (owner 23.12: does an AAM kill also make the plane
#   vanish?). BSM01 + the MSL_PLANE F-15 (msl_plane_tail.lua) + samfx_aam_tail.lua: flights of 3 Japanese bombers put 1.6-2.4 km ahead of the F-15;
#   the steps select the AAM (6) and fire (click) every 4 s. Every Kill / SetFailure on a plane is one "SFXA KILL|FAIL ... by <caller>" line, every
#   target gone one "SFXA DEAD ... BROKE|VANISH". SAMFX_LUA, SAMFX_G, SAMFX_O as SAMFX.sh. Hidden, never on the main PC.
#   PASS = >= SAMFX_AAM_MIN (3) plane deaths by the AAM code (luaAamStep / luaMslDownPlane), 0 VANISH, 0 Lua errors, runner not FAIL.
main() {
TREE=$(cd "$(dirname "$0")/../../.." && pwd); G=${SAMFX_G:-C:/BSP/g2d_wt}; cd "$G" || exit 2; export G; PK=${1:?package dir}; DATA=${2:?data overlay}; M=${3:-lg}; RUN=${4:-RUN}
H=$TREE/tools/win4060; FD=$H/flights; N=SAMFXA_$RUN; O=${SAMFX_O:-D:/BSP_work/samfx}; T=$O/pkga_$RUN; mkdir -p "$O" out/w4060
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/bsm/bsm_01_stationed_at_pearl.lua; SW=scripts/global/smartweapons.lua
rm -rf "${T:?}"; cp -r "$PK" "$T" || exit 2; cp -r "$DATA/." "$T/BSP64/user/" || exit 2
mkdir -p "$T/BSP64/user/$(dirname $S)"; cat "$GAME/$S" $FD/msl_plane_tail.lua $FD/samfx_aam_tail.lua > "$T/BSP64/user/$S" || exit 2
SV="$T/BSP64/user/user_folders/csidl_5/Battlestations-Pacific/save"; UNL=${SAMFX_SAVE:-C:/BSP/BSP_Source/tools/save/out/all_unlocked/save/0}   # a release package carries no profile: "0 profiles", the flight stalls at PRESS ENTER
[ -f "$SV/0/player" ] || { mkdir -p "$SV/0" && cp -r "$UNL/." "$SV/0/" || exit 2; }
[ -f "$DATA/$S" ] && cat "$DATA/$S" $FD/msl_plane_tail.lua $FD/samfx_aam_tail.lua > "$T/BSP64/user/$S"; [ -n "${SAMFX_LUA:-}" ] && { cp "$SAMFX_LUA" "$T/BSP64/user/$SW" || exit 2; }
{ echo "samfx tail $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)"; echo "samfx sw $(sha256sum < "$T/BSP64/user/$SW" | cut -c1-16)"; echo "samfx data $(cd "$DATA" && find . -type f | sort | head -c 1000000 | sha256sum | cut -c1-16)"; } >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180;until:MISSION played 10.0 s:240;w:20;key:54;w:2;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;click;w:4;w:10;end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-2} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 1" bash $H/w4060_run.sh $N "$T" BSM01 600 "$STEPS" 1200 > $O/r_$N.txt 2>&1
D=out/w4060/$N; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
grep -ah "SFXA \|MSLP \(spawn\|selected\)" $D/engine.log 2>/dev/null | cut -c25-300 | head -150
msl=$(grep -ah "SFXA \(KILL\|FAIL\) .* by .*\(Aam\|luaMslDownPlane\)" $D/engine.log 2>/dev/null | wc -l)
van=$(grep -ah "SFXA DEAD .* VANISH" $D/engine.log 2>/dev/null | wc -l); brk=$(grep -ah "SFXA DEAD .* BROKE" $D/engine.log 2>/dev/null | wc -l); fel=0
le=$(grep -aci "lua error\|LUA ERR\|SFXA ERROR\|MSLP ERROR" $D/engine.log 2>/dev/null)
w=""; [ "$msl" -ge "${SAMFX_AAM_MIN:-3}" ] || w="$w $msl AAM kills (want >= ${SAMFX_AAM_MIN:-3});"; [ "$van" = 0 ] || w="$w $van planes VANISHED (no wreck);"; [ "${le:-0}" = 0 ] || w="$w $le Lua errors;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "SAMFX_AAM $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") [$M] | AAM kills $msl, deaths: vanish $van broke $brk |$w | pictures $D/shots"; rm -rf "${T:?}"
}
main "$@"
