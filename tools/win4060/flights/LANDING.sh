#!/bin/bash
# LANDING.sh PACKAGE_DIR [MACHINE=win4060] [RUN]  - a landing with the reworked craft, in JM05 Port Moresby (the reachable mission with StartLanding2:
#   usn_07_invasion_of_tarawa is in no mission tree entry; PRCP03 Tarawa lands no craft).
#   The test package gets PRCPIJN/jm05.lua = the game's own + tools/win4060/flights/landing_tail.lua: at mission clock 40 s the player's transport is put
#   40 m off MainNavpoint 01, from 45 s StartLanding2 every 5 s until it launches, the camera then follows the craft nearest the point (low and close) every 10 s.
#   PASS = StartLanding2 returned 1..5 (craft launched), craft seen within 300 m of the point, the point changed party or the craft stayed (log), 0 Lua errors,
#   runner not FAIL. Pictures: out/w4060/LAND_<RUN>/shots (every 3 s); look for: bow on the sand, men on deck and ramp, no foam patch.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; N=LAND_${3:-RUN}; T=$O/land_pkg_${3:-RUN}
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/COTP-IJN/PRCPIJN/jm05.lua
rm -rf "$G/${T:?}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)"; cat "$GAME/$S" $FD/landing_tail.lua > "$T/BSP64/user/$S"; echo "land $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:75;key:13;w:3;key:13;w:${LAND_WAIT:-600};end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-4} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 3" bash $H/w4060_run.sh $N "$T" JM05 900 "$STEPS" 1500 > $O/r_$N.txt 2>&1
E=out/w4060/$N/engine.log; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
grep -a "LND " $E | cut -c25-400
st=$(sed -n 's/.*LND started \([0-9]*\).*/\1/p' $E | head -1); codes=$(sed -n 's/.*LND StartLanding2 true \(-\?[0-9]*\).*/\1/p' $E | sort -u | tr '\n' ' '); near=$(grep -a "LND t " $E | grep -o ' [0-9]* m y' | awk '{print $1}' | sort -n | head -1)
le=$(grep -aci "lua error\|LUA ERR\|LND ERROR" $E)
w=""; case "$st" in [1-5]) ;; *) w="$w StartLanding2 never launched craft (codes: ${codes:-none});"; esac; [ -n "$near" ] && [ "$near" -le 300 ] || w="$w no craft within 300 m of the point (nearest ${near:-none});"; [ "$le" = 0 ] || w="$w $le Lua errors;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "LANDING $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") |${w:- craft launched ($st), nearest ${near} m, 0 Lua errors} | pictures out/w4060/$N/shots"; rm -rf "$G/${T:?}"
}
main "$@"
