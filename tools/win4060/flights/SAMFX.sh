#!/bin/bash
# SAMFX.sh PACKAGE_DIR DATA_OVERLAY [MACHINE=lg] [RUN=RUN]  - what a missile does to the plane it hits (owner 23.12: "a SAM hit only flashes a yellow
#   fireball, then the SAM, the plane and the fireball are gone"). TRN9 (Community Ships - Allied): the range's circling enemy fighters, plus a Burke
#   and a Ticonderoga of the player's side (tools/win4060/flights/samfx_tail.lua); their automatic Standard launches hit the fighters.
#   PACKAGE_DIR: a game package with BSP64 (e.g. out/package/B20.11); DATA_OVERLAY: the release's data overlay (D:\BSP_work\b2011\data_B2011\overlay),
#   copied into the package's BSP64\user. SAMFX_LUA=<file>: this smartweapons.lua instead of the overlay's (a fix before its data freeze).
#   The runner's state (ssh files, locks' waiters, test dll, results) is this tree's (SAMFX_G overrides; no out/*_ssh.txt here: C:/BSP/g2d_wt); the tail comes from this tree.
#   The package is made under SAMFX_O (default D:/BSP_work/samfx). Hidden, never on the main PC; clock x2; a picture every second of mission clock.
#   Every plane death is one "SFX DEAD" line: VANISH (a script Kill took it out of the world at once: no wreck, no debris), BROKE (it blew apart:
#   the game's own explosion, debris), FELL (life gone, it fell burning / spinning, then hit the sea).
#   PASS = >= SAMFX_MIN (10) planes taken by a missile (SFX IMPACT / KILL / FAIL by the missile code), 0 VANISH, 0 Lua errors, runner not FAIL.
#   FAIL lists the VANISH count (the bug). Lines and pictures: out/w4060/SAMFX_<RUN>/ (engine.log "SFX " lines).
main() {
TREE=$(cd "$(dirname "$0")/../../.." && pwd); G=${SAMFX_G:-$TREE}
# 24.12 (train 2: SAMFX.sh flew from g2d_wt's state whatever tree it came from): default = the tree of this script (the train tree); a tree without the
# runner's ssh files (out/*_ssh.txt, not in git) falls back to C:/BSP/g2d_wt, said in one line. SAMFX_G=DIR as before.
ls "$G"/out/*_ssh.txt >/dev/null 2>&1 || { echo "SAMFX: $G has no out/*_ssh.txt (runner state): using C:/BSP/g2d_wt"; G=C:/BSP/g2d_wt; }; cd "$G" || exit 2; export G; PK=${1:?package dir}; DATA=${2:?data overlay}; M=${3:-lg}; RUN=${4:-RUN}
H=$TREE/tools/win4060; FD=$H/flights; N=SAMFX_$RUN; O=${SAMFX_O:-D:/BSP_work/samfx}; T=$O/pkg_$RUN; mkdir -p "$O" out/w4060
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; S=scripts/missions/traininggrounds/community_allied.lua; SW=scripts/global/smartweapons.lua
rm -rf "${T:?}"; cp -r "$PK" "$T" || exit 2; cp -r "$DATA/." "$T/BSP64/user/" || exit 2
mkdir -p "$T/BSP64/user/$(dirname $S)"; cat "$GAME/$S" $FD/samfx_tail.lua > "$T/BSP64/user/$S" || exit 2
SV="$T/BSP64/user/user_folders/csidl_5/Battlestations-Pacific/save"; UNL=${SAMFX_SAVE:-C:/BSP/BSP_Source/tools/save/out/all_unlocked/save/0}   # a release package carries no profile: "0 profiles", the flight stalls at PRESS ENTER
[ -f "$SV/0/player" ] || { mkdir -p "$SV/0" && cp -r "$UNL/." "$SV/0/" || exit 2; }
[ -n "${SAMFX_LUA:-}" ] && { cp "$SAMFX_LUA" "$T/BSP64/user/$SW" || exit 2; }
{ echo "samfx tail $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)"; echo "samfx sw $(sha256sum < "$T/BSP64/user/$SW" | cut -c1-16)"; echo "samfx data $(cd "$DATA" && find . -type f | sort | head -c 1000000 | sha256sum | cut -c1-16)"; } >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180;until:MISSION played 10.0 s:240;w:${SAMFX_WAIT:-170};end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-2} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} W4060_HR_ARGS="-Shots 999999999 -ShotClock 1" bash $H/w4060_run.sh $N "$T" TRN9 600 "$STEPS" 1200 > $O/r_$N.txt 2>&1
D=out/w4060/$N; V=$(tail -n1 $O/r_$N.txt | cut -c1-160)
grep -ah "SFX \(start\|spawn\|SAM ship\|SUM\|DEAD\|KILL\|FAIL\|IMPACT\|ERROR\|GONE\|DEADFLAG\)" $D/engine.log 2>/dev/null | cut -c25-300 | head -150
msl=$(grep -ah "SFX \(KILL\|FAIL\) .* by .*luaStandardImpact\|SFX \(KILL\|FAIL\) .* by .*luaAamStep\|SFX \(KILL\|FAIL\) .* by .*luaMslDownPlane" $D/engine.log 2>/dev/null | wc -l)
van=$(grep -ah "SFX DEAD .* VANISH" $D/engine.log 2>/dev/null | wc -l); brk=$(grep -ah "SFX DEAD .* BROKE" $D/engine.log 2>/dev/null | wc -l); fel=$(grep -ah "SFX DEAD .* FELL" $D/engine.log 2>/dev/null | wc -l)
le=$(grep -aci "lua error\|LUA ERR\|SFX ERROR" $D/engine.log 2>/dev/null)
w=""; [ "$msl" -ge "${SAMFX_MIN:-10}" ] || w="$w $msl missile kills (want >= ${SAMFX_MIN:-10});"; [ "$van" = 0 ] || w="$w $van planes VANISHED (no wreck);"; [ "${le:-0}" = 0 ] || w="$w $le Lua errors;"
case "$V" in *PASS*) ;; *"mission start=1 loaded=1"*) case "$V" in *INFRA*|*STOP*|*CRASH*|*"FAIL ["*": "[!K]*) w="$w runner: $V";; esac;; *) w="$w runner: $V";; esac
echo "SAMFX $([ -z "$w" ] && echo PASS || echo FAIL) $(basename "$PK") [$M] | missile kills $msl, deaths: vanish $van broke $brk fell $fel |$w | pictures $D/shots"; rm -rf "${T:?}"
}
main "$@"
