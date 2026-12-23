#!/bin/bash
# SPRAY.sh PACKAGE_DIR [MACHINE=win4060] [RUN]  - does the F2 bow spray ([heel] spray=1, Effects[952] SeaSprayBow) fire in a rough sea: IJN23 (ijn_23_def_fiji,
#   WaveHeight 500). The test package gets scripts/missions/ijn/ijn_23_def_fiji.lua = the game's own + tools/win4060/flights/spray_tail.lua (at 30 s up to
#   4 destroyers of the player run 8 km into the waves at full speed, the first becomes the player's unit) and scripts/datatables/autoload/effects.lua =
#   the game's + row 952 (tools/sea/install_spray_fx.py stage). bsp_ultra.ini of the package must have [heel] sea=1, spray=1 (B20.8 default).
#   PASS = at least one "hydro: sea spray N at" line (a spray started), the summary line seen, 0 Lua errors, runner not FAIL. Pictures every 3 s.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; O=out/package_test; mkdir -p $O out/w4060; H=tools/win4060; FD=$H/flights; N=SPRAY_${3:-RUN}; T=$O/spray_pkg_${3:-RUN}
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/ijn/ijn_23_def_fiji.lua; FX=scripts/datatables/autoload/effects.lua
grep -q '^spray=1' "$PK/BSP64/bin/bsp_ultra.ini" && grep -q '^sea=1' "$PK/BSP64/bin/bsp_ultra.ini" || { echo "SPRAY INFRA: the package's bsp_ultra.ini has no sea=1 / spray=1"; exit 2; }
rm -rf "$G/${T:?}" "$O/spray_fx_${3:-RUN}"; cp -r "$PK" "$T" || exit 2; mkdir -p "$T/BSP64/user/$(dirname $S)" "$T/BSP64/user/$(dirname $FX)"
cat "$GAME/$S" $FD/spray_tail.lua > "$T/BSP64/user/$S"
python -B tools/sea/install_spray_fx.py stage "$O/spray_fx_${3:-RUN}" --game "$GAME" >/dev/null || exit 2; cp "$O/spray_fx_${3:-RUN}/$FX" "$T/BSP64/user/$FX"; rm -rf "$O/spray_fx_${3:-RUN}"
echo "spray $(cat "$T/BSP64/user/$S" "$T/BSP64/user/$FX" | sha256sum | cut -c1-16)" >> "$T/SHA256.txt"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-1} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 3" bash $H/w4060_run.sh $N "$T" IJN23 ${SPRAY_PLAY:-300} "" 1300 > $O/r_$N.txt 2>&1
E=out/w4060/$N/engine.log; L=out/w4060/$N/guest64.log; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
grep -a "SPR " $E | cut -c25-300; grep -a "hydro: sea spray\|ocean: sea_match" $L | cut -c1-400
started=$(grep -ac "hydro: sea spray [0-9]* at" $L); summ=$(grep -ac "hydro: sea spray summary" $L); le=$(grep -aci "lua error\|LUA ERR\|SPR ERROR" $E)
w=""; [ "$started" -ge 1 ] || w="$w no spray started;"; [ "$summ" -ge 1 ] || w="$w no summary line;"; [ "$le" = 0 ] || w="$w $le Lua errors;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "SPRAY $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") |${w:- sprays started, summary seen, 0 Lua errors} | pictures out/w4060/$N/shots"; rm -rf "$G/${T:?}"
}
main "$@"
