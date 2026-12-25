#!/bin/bash
# fly_tactics.sh PACKAGE_DIR [MACHINE=win4060] [RUN] [MISSION=USNFJ] [PLAY_S=420] - a hidden flight of the fleet tactics (branch aitactics,
#   own/ai/tactics.cpp): threat-aware targets, stand-off then close, fleet merge / split.
#   The test package's bsp_ultra.ini gets the TEST ONLY keys [aitactics] bomber_log=1 (the first 150 s of every bomber squadron) and
#   [fleet] test_actions=MERGE_S:merge,SPLIT_S:split (default 40 / 200 mission seconds: the selected ship's group merges with the nearest
#   friendly group, then the fleet splits, as the keys PgUp / PgDn would; a hidden flight cannot press them).
#   PASS = the module was on, the mission played (MISSION RESULT), no STOP / crash, the merge and the split ran ("TEST merge ... done", the
#   places by class were sent, "TEST split ... done"); the threat switches, stand-off stages and bomber lines are counted (they depend on the
#   battle, not every mission has them). Log: out/w4060/TAC_<RUN>/guest64.log; summary: out/package_test/tac_<RUN>.txt
#   TAC_LAYER=<overlay dir>: laid over the package's user data. TAC_FIJI=1 (USNFJ): phase 2 at 25 s (fiji_ph2_tail.lua) and the bombers of the
#   airfields judged by fiji_strike_judge.py; its line "STRIKE PASS / FAIL" ends the summary and counts in the verdict.
#   TAC_MERGE_S / TAC_SPLIT_S / TAC_NO_TEST=1 (no merge test: a pure AI flight) / W4060_SPEED (default 2)
main() {
G=$(cd "$(dirname "$0")/../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; M=${2:-win4060}; RUN=${3:-RUN}; MIS=${4:-USNFJ}; PLAY=${5:-420}
H=tools/win4060; N=TAC_$RUN; O=out/package_test; T=${TAC_PKG_TMP:-$O}/tac_pkg_$RUN; mkdir -p $O out/w4060
rmT() { case "$T" in /*|?:*) rm -rf "${T:?}";; *) rm -rf "$G/${T:?}";; esac; }
rmT; mkdir -p "$(dirname "$T")"; cp -r "$PK" "$T" || exit 2
INI="$T/BSP64/bin/bsp_ultra.ini"; [ -f "$INI" ] || INI="$T/BSP64/bin/config/game/bsp_ultra.ini"
grep -q '^\[aitactics\]' "$INI" || { echo "no [aitactics] in $INI (package without the module?)"; rmT; exit 2; }
sed -i 's/^bomber_log=0/bomber_log=1/' "$INI"
[ -z "${TAC_LAYER:-}" ] || cp -r "$TAC_LAYER"/. "$T/BSP64/user/" || exit 2
if [ "${TAC_FIJI:-0}" = 1 ]; then
  FS="$T/BSP64/user/scripts/missions/COTP-USN/us_fiji.lua"; [ -f "$FS" ] || { echo "no us_fiji.lua in the package's user data (TAC_LAYER?)"; rmT; exit 2; }
  { echo; cat tools/tactics/fiji_ph2_tail.lua; } >> "$FS"; echo "fiji $(sha256sum < "$FS" | cut -c1-16)" >> "$T/SHA256.txt"
fi
[ "${TAC_NO_TEST:-0}" = 1 ] || sed -i "s/^\[fleet\]\$/[fleet]\ntest_actions=${TAC_MERGE_S:-40}:merge,${TAC_SPLIT_S:-200}:split/" "$INI"
echo "tactics $(sha256sum < "$INI" | cut -c1-16)" >> "$T/SHA256.txt"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:5;key:13;w:3;key:13;until:MISSION RESULT:$((PLAY * 3 + 120));end"
rm -rf "out/w4060/${N:?}"; W4060_SPEED=${W4060_SPEED:-2} W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} bash $H/w4060_run.sh $N "$T" $MIS $PLAY "$STEPS" $((PLAY * 3 + 600)) > $O/r_$N.txt 2>&1
L=out/w4060/$N/guest64.log; V=$(tail -n1 $O/r_$N.txt | cut -c1-200)
S=$O/tac_$RUN.txt; grep -a "aitactics" $L | cut -c1-260 > $S
c() { grep -ac "$1" $S; }
w=""
grep -aq "aitactics: on" $L || w="$w module not on;"
grep -aq "MISSION RESULT" $L || w="$w mission did not play to the end;"
if [ "${TAC_NO_TEST:-0}" != 1 ]; then
  grep -aq "TEST merge at .*: done" $S || w="$w merge test not done;"
  grep -aq "places by class sent" $S || w="$w no places sent;"
  grep -aq "TEST split at .*: done" $S || w="$w split test not done;"
fi
J=""; if [ "${TAC_FIJI:-0}" = 1 ]; then J=$(python -B tools/tactics/fiji_strike_judge.py "$L") || w="$w $J;"; echo "$J" >> $S; fi
case "$V" in *STOP*|*CRASH*|*FAIL*) w="$w runner: $V";; esac
F="threat switches $(c 'turns onto'), back to plan $(c 'back to its plan'), stages hold $(c '> hold against') bombard $(c '> bombard against') close $(c '> close against'), merges $(c 'fleet MERGE'), splits $(c 'fleet SPLIT'), bomber lines $(c 'aitactics: bomber')"
echo "TACTICS $([ -z "$w" ] && echo PASS || echo FAIL) $MIS on $M $(basename "$PK") |${w:- ok} | $F | runner: $V | log $L" | tee -a $S
rmT
}
main "$@"
