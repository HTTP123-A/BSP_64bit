#!/bin/bash
# PWPOLISH.sh PACKAGE_DIR STAGE_DIR [MACHINE=win4060] [RUN]  - the pw_polish parts in the game: a MiG-17F takes off and lands (gear mesh, retracts),
#   a Petya is destroyed (bridge -> wreck + debris), a Black Swan next to stock ships (grey). JM05 Port Moresby + tools/win4060/flights/pwpolish_tail.lua.
#   STAGE_DIR = the data stage with layer 31 of pw_polish (D:/BSP_work/pw_polish/stage_final): its overlay is laid over the package's BSP64/user.
#   PASS = a squadron launched, plane seen above 40 m and later back near its field at field height, Petya spawned and dead, 0 Lua / PWP errors,
#   runner not FAIL. LOOK AT the pictures out/w4060/<run>/shots (every 3 s): wheels under the MiG on the runway, none in the climb; the Petya's
#   bridge replaced by the burnt wreck; the Black Swan medium grey. The judge cannot see these.
#   Run folder <PWP_TMP, default D:/BSP_work/pw_polish/flights>/<run>: file OWNED (written by this script) + pkg, the test package. pkg is deleted after the
#   flight (clean_pkg: that exact path, only when it really lies in this run's own folder); PWP_KEEP=1 keeps it.
#   PWP_PLANE=1950..1954 flies another post-war plane in the MiG-17F's place (1951 MiG-15bis, 1952 F-86F, 1954 Sea Fury: gear + flap panels of pw_gear 24.12).
#   PWPOLISH.sh --selftest = the judge on a good log and on planted bad ones, clean_pkg on a good folder and on planted wrong ones.
#   Linux (pctest): PWPOLISH_LX.sh.
judge() {   # engine log, runner verdict, run name [, pictures folder]
local E=$1 V=$2 N=$3 SH=${4:-out/w4060/$3/shots} w="" le top low
grep -a "PWP " "$E" 2>/dev/null | cut -c1-200 | grep -v "PWP plane\|PWP ship" | head -30
le=$(grep -aci "lua error\|LUA ERR\|PWP ERROR" "$E" 2>/dev/null)
grep -a "PWP field t [0-9]* true " "$E" 2>/dev/null | grep -avq "true nil" || w="$w no MiG-17F launched;"
top=$(grep -a "PWP plane t" "$E" 2>/dev/null | sed 's/.* y \(-\{0,1\}[0-9]*\).*/\1/' | sort -n | tail -1); [ "${top:-0}" -ge 40 ] || w="$w plane never above 40 m (${top:-none});"
grep -aq "PWP land t [0-9]* true" "$E" || w="$w no landing order;"
low=$(grep -a "PWP plane t" "$E" 2>/dev/null | awk '{for(i=1;i<=NF;i++){if($i=="t")t=$(i+1);if($i=="y")y=$(i+1);if($i=="field")d=$(i+1)}} NR==1{y0=y} t>=130 && y<y0+30 && d<1500 {print t; exit}'); [ -n "$low" ] || w="$w plane not back on the field;"
grep -aq "PWP spawned .* class 1956" "$E" || w="$w no Petya;"; grep -aq "PWP ship t .* dead true" "$E" || w="$w Petya not destroyed;"
[ "${le:-1}" = 0 ] || w="$w ${le:-?} Lua errors;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "PWPOLISH $([ -z "$w" ] && echo PASS || echo FAIL) |${w:- MiG-17F up to $top m, back at t $low, Petya destroyed, 0 Lua errors: NOW LOOK AT THE PICTURES} | $SH"; [ -z "$w" ]
}
tail_lua() {   # flights folder: the test tail with the plane class of env PWP_PLANE (1950 F9F-5, 1951 MiG-15bis, 1952 F-86F, 1953 MiG-17F = default, 1954 Sea Fury)
case "${PWP_PLANE:-1953}" in 195[0-4]) ;; *) echo "PWP_PLANE=$PWP_PLANE: 1950..1954" >&2; return 1;; esac; printf '\nPWP_PLANE = %s\n' "${PWP_PLANE:-1953}"; cat "$1/pwpolish_tail.lua"; }
clean_pkg() {   # PKG_FOLDER RUN_FOLDER RUN: deletes the test package this run made, nothing else; every doubt = refused (exit 1), the folder stays
local P=$1 R=$2 N=$3 rp rr
no() { echo "clean_pkg REFUSED ($1): $P stays"; return 1; }
case "$N" in PWP_?*) ;; *) no "run name '$N'"; return 1;; esac; case "$N" in *[!A-Za-z0-9_]*) no "run name '$N'"; return 1;; esac
[ "$P" = "$R/pkg" ] && [ "${R##*/}" = "$N" ] || { no "not <run folder>/pkg"; return 1; }
[ -d "$P" ] && [ ! -L "$P" ] && [ ! -L "$R" ] || { no "no such folder, or a link"; return 1; }
rp=$(cd "$P" && pwd -P) && rr=$(cd "$R" && pwd -P) && [ "$rp" = "$rr/pkg" ] || { no "really at $rp"; return 1; }
[ "$(cat "$R/OWNED" 2>/dev/null)" = "$N" ] || { no "no OWNED file of this run"; return 1; }
rm -rf -- "$rr/pkg" && [ ! -e "$rr/pkg" ] && echo "test package deleted: $P" || { no "rm failed"; return 1; }
}
good() { printf '%s\n' "PWP field t 40 true MiG" "PWP spawned PWP Petya class 1956" "PWP plane t 45 y 12.0 field 200 m" "PWP plane t 90 y 400.0 field 5000 m" "PWP land t 110 true nil" "PWP plane t 260 y 14.0 field 300 m" "PWP ship t 190 hp 0 dead true"; }
selftest() {
local L bad=0 p; L=$(mktemp)
good > "$L"; judge "$L" PASS x > /dev/null || { echo "good log FAILED"; bad=1; }
for p in 's/^PWP field.*/PWP field t 40 true nil/' 's/y 400.0/y 20.0/' 's/^PWP land.*//' 's/t 260 y 14.0/t 260 y 300.0/' 's/class 1956/class 25/' 's/dead true/dead false/' '1s/^/PWP ERROR x\n/'; do
  good | sed "$p" > "$L"; if judge "$L" PASS x > /dev/null; then echo "plant MISSED: $p"; bad=1; else echo "plant caught: $p"; fi; done
good > "$L"; if judge "$L" "CRASH x" x > /dev/null; then echo "plant MISSED: runner crash"; bad=1; else echo "plant caught: runner crash"; fi
# clean_pkg: one good folder, six wrong ones that must stay
local D k P R N out; D=$(mktemp -d); mk() { mkdir -p "$1/pkg/BSP64"; echo x > "$1/pkg/BSP64/f"; echo "${1##*/}" > "$1/OWNED"; }
for k in good other_folder wrong_name no_owner owner_of_other link dotdot; do R=$D/$k/PWP_T_1; P=$R/pkg; N=PWP_T_1; mk "$R"
  case $k in other_folder) mk "$D/$k/PWP_T_2"; P=$D/$k/PWP_T_2/pkg;; wrong_name) N=T_1; R=$D/$k/T_1; mk "$R"; P=$R/pkg;; no_owner) rm "$R/OWNED";; owner_of_other) echo PWP_T_2 > "$R/OWNED";;
    link) mv "$R/pkg" "$D/$k/real"; MSYS=winsymlinks:nativestrict ln -s "$D/$k/real" "$R/pkg" 2>/dev/null || { echo "plant skipped: link (this shell makes no links)"; continue; }; P=$R/pkg;; dotdot) mk "$D/$k/PWP_T_2"; P=$R/../PWP_T_2/pkg;; esac
  out=$(clean_pkg "$P" "$R" "$N"); if [ $k = good ]; then [ ! -e "$P" ] && [ -f "$R/OWNED" ] && echo "clean_pkg good folder: $k deleted" || { echo "clean_pkg good FAILED: $out"; bad=1; }
  elif [ -f "$P/BSP64/f" ] && [ "${out#*REFUSED}" != "$out" ]; then echo "plant caught: clean_pkg $k"; else echo "plant MISSED: clean_pkg $k: $out"; bad=1; fi; done
case "$D" in /tmp/tmp.*) rm -rf -- "$D";; *) echo "selftest folder left: $D";; esac; rm -f -- "$L"
[ "$(PWP_PLANE=1951 tail_lua "$(dirname "${BASH_SOURCE[0]}")" | grep -c '^PWP_PLANE = 1951$')" = 1 ] && ! PWP_PLANE=25 tail_lua . > /dev/null 2>&1 && echo "plant caught: PWP_PLANE 25" || { echo "tail_lua FAILED"; bad=1; }
echo "PWPOLISH selftest $([ $bad = 0 ] && echo PASS || echo FAIL)"; return $bad
}
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; ST=${2:?stage dir}; M=${3:-win4060}; H=tools/win4060; N=PWP_${4:-RUN}_$(date +%m%d_%H%M%S)
RF=${PWP_TMP:-D:/BSP_work/pw_polish/flights}/$N; T=$RF/pkg; mkdir -p out/package_test out/w4060; S=scripts/missions/COTP-IJN/PRCPIJN/jm05.lua
[ -f "$ST/overlay/$S" ] || { echo "PWPOLISH INFRA: no $ST/overlay/$S"; exit 2; }
tail_lua $H/flights > /dev/null || exit 2; [ -d "$PK/BSP64" ] || { echo "PWPOLISH INFRA: no BSP64 in $PK"; exit 2; }
[ -e "$RF" ] && { echo "PWPOLISH INFRA: $RF exists"; exit 2; }
mkdir -p "$RF" && echo "$N" > "$RF/OWNED" && cp -r "$PK" "$T" && mkdir -p "$T/BSP64/user" && cp -r "$ST/overlay/." "$T/BSP64/user/" || { echo "PWPOLISH INFRA: copy"; clean_pkg "$T" "$RF" "$N"; exit 2; }
cat "$ST/overlay/$S" <(tail_lua $H/flights) > "$T/BSP64/user/$S"; echo "pwp $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)" >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:75;key:13;w:3;key:13;w:${PWP_WAIT:-300};end"
W4060_SPEED=${W4060_SPEED:-2} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 3" bash $H/w4060_run.sh "$N" "$T" JM05 900 "$STEPS" 900 > out/package_test/r_$N.txt 2>&1
judge "out/w4060/$N/engine.log" "$(tail -n1 out/package_test/r_$N.txt | cut -c1-160)" "$N"; RC=$?
[ "${PWP_KEEP:-0}" = 1 ] && echo "test package kept at $T" || clean_pkg "$T" "$RF" "$N"; exit $RC
}
if [ "${BASH_SOURCE[0]}" = "$0" ]; then if [ "$1" = --selftest ]; then selftest; else main "$@"; fi; fi   # sourced by PWPOLISH_LX.sh for judge()
