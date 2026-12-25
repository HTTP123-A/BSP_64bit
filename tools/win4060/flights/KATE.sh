#!/bin/bash
# KATE.sh PACKAGE_DIR [MACHINE=main] [RUN=KATE_1]  - level bombers bomb level (B20.9 "Kate no longer dives": own row 7EE8F0, attack_ctl_level.h, PilotBomb), JM07 Midway.
#   The test package gets prcpijn_midway.lua = the package's (else the game's) own + kate_tail.lua: six lanes of 3 planes, each at its own US cruiser in open
#   sea: B5N bombs (PilotSetTarget), B5N bombs (PilotBomb), B6N bombs, H6K bombs, D3A bomb (control, dives), B5N torpedo. attack_trace=1 logs task, pitch, height,
#   release of every plane. PASS / FAIL: kate_judge.py. KATE_WAIT = seconds of play after the intro (default 420). JUDGE_ONLY=1: no flight.
#   Package copy: KATE_PKG_ROOT/pkg_<RUN> (default D:/BSP_work/carrier4; hard links on the same disk, changed files are removed first), deleted at the end.
main() {
FD=$(cd "$(dirname "$0")" && pwd); export G=${G:-$(cd "$FD/../../.." && (pwd -W 2>/dev/null || pwd))}; PK=${1:?package dir}; M=${2:-main}; N=${3:-KATE_1}
T=${KATE_PKG_ROOT:-D:/BSP_work/carrier4}/pkg_$N; S=scripts/missions/COTP-IJN/PRCPIJN/prcpijn_midway.lua; mkdir -p "$G/out/w4060"; L=$G/out/w4060/${N}_runner.txt
if [ "$JUDGE_ONLY" != 1 ]; then
  src=$PK/BSP64/user/$S; [ -f "$src" ] || src=${BSP_GAME:-C:/BSP/BSP_Source/out/game}/$S
  rm -rf "${T:?}"; mkdir -p "$T"; { cp -rl "$PK/BSP64" "$PK/SHA256.txt" "$T/" 2>/dev/null || { rm -rf "${T:?}/BSP64" "$T/SHA256.txt"; cp -r "$PK/BSP64" "$PK/SHA256.txt" "$T/"; }; } || { echo "KATE FAIL $N package copy failed"; exit 2; }
  rm -f "$T/BSP64/user/$S" "$T/SHA256.txt"; mkdir -p "$T/BSP64/user/$(dirname $S)"
  { cat "$src"; echo; cat "$FD/kate_tail.lua"; } > "$T/BSP64/user/$S"
  { cat "$PK/SHA256.txt"; echo "kate $(sha256sum < "$T/BSP64/user/$S" | cut -c1-16)"; } > "$T/SHA256.txt"
  STEPS="until:profile: screen open:180;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180;w:75;key:13;w:3;key:13;w:${KATE_WAIT:-420};end"
  rm -rf "$G/out/w4060/${N:?}"
  W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-3600} BSP_TESTDLL=${BSP_TESTDLL:-$G/out/testdll/bsp_test.dll} \
    W4060_HR_ARGS="-Shots 999999999 -ShotClock 2 -TestIni 'attack_trace=1'" bash "$FD/../w4060_run.sh" "$N" "$T" JM07 900 "$STEPS" 1500 > "$L" 2>&1
  rm -rf "${T:?}"
fi
tail -n1 "$L" 2>/dev/null | cut -c1-300
python -B "$FD/kate_judge.py" "$G/out/w4060/$N"
}
main "$@"
