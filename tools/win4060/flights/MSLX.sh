#!/bin/bash
# MSLX.sh PACKAGE_DIR orders|crew|arm|deck [MACHINE=win4060] - the missile flights of BSM03 as the Perry on Windows, hidden: the scene, tail and judge of msl_lx.sh.
#   PACKAGE_DIR = BSP64\ + SHA256.txt. Runs only from the kit D:\BSP_work\kit (TRAIN rule 15); its files msl_tail.lua, msl_scene.py, msl_judge.py, ground.py
#   lie in MSLX_FILES (default tools/linuxfly/missiles of the kit version). After tools/win4060/flights/CREW.sh. MSLX_DRY=1: only makes the variant.
#   The keys: 5 (53) anti-ship, 6 (54) SAM, click = fire, at the mission clocks of msl_input.txt; speed 1.
main() {
G=$(cd "$(dirname "$0")/../../.." 2>/dev/null && pwd); [ -n "$MSLX_KIT" ] && G=$MSLX_KIT; cd "$G" || exit 2; export G; PK=${1:?package dir}; SC=${2:?orders|crew|arm|deck}; M=${3:-win4060}; FD=${MSLX_FILES:-tools/linuxfly/missiles}
case "$(pwd -W 2>/dev/null || pwd)" in [Dd]:/BSP_work/kit*) ;; *) [ "${MSLX_DRY:-0}" = 1 ] || { echo "MSLX REFUSED: flights run only from D:/BSP_work/kit (TRAIN rule 15)"; exit 2; };; esac
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; L=scripts/missions/bsm/bsm_03_running_the_palawan_passage.lua; C=universe/scenes/missions/bsm/bsm_03_running_the_palawan_passage.scn
[ -f "$GAME/$L" ] && [ -f "$GAME/$C" ] && [ -f "$PK/SHA256.txt" ] && [ -f "$FD/msl_input.txt" ] || { echo "MSLX INFRA: no mission files, package or $FD/msl_tail.lua"; exit 2; }
case $SC in orders) PLAY=290; HR="-Shots 999999999 -ShotClock 5";; arm) PLAY=135; HR="-Shots 999999999 -ShotClock 1";; crew) PLAY=140; HR="-Shots 999999999 -ShotClock 5";; deck) PLAY=65; HR="-Shots 999999999 -ShotClock 1";; *) echo "MSLX: scenario $SC"; exit 2;; esac
N=${MSLX_NAME:-MSLX_$SC}; T=${MSLX_VAR:-D:/BSP_work/ng2_missiles/flight/winpkg}/$SC; mkdir -p "$(dirname "$T")" || exit 2; rm -rf "${T:?}"
cp -rl "$PK" "$T" 2>/dev/null || { rm -rf "${T:?}"; echo "MSLX INFRA: no hard links from $PK to $T (another disk?): set MSLX_VAR to a folder on the package's disk"; exit 2; }
new() { mkdir -p "$(dirname "$1")"; rm -f "$1"; cat > "$1"; }                        # never write through a link into the package
old() { find "$T/BSP64/user" -ipath "$T/BSP64/user/$1" -type f 2>/dev/null | head -1; }  # the package's own overlay goes before the installed data
SL=$(old $L); SC0=$(old $C); SL=${SL:-$GAME/$L}; SC0=${SC0:-$GAME/$C}
{ cat "$SL"; echo; echo "MSLX_SCN = \"$SC\""; cat "$FD/msl_tail.lua"; } > "$T.lua" && python -B "$FD/msl_scene.py" "$SC0" "$T.scn" || exit 2
rm -f "$T/BSP64/user/$L" "$T/BSP64/user/$C"; new "$T/BSP64/user/$L" < "$T.lua"; new "$T/BSP64/user/$C" < "$T.scn"
{ cat "$PK/SHA256.txt"; echo "mslx $(cat "$T.lua" "$T.scn" | sha256sum | cut -c1-16)"; } > "$T.sha" && new "$T/SHA256.txt" < "$T.sha"; rm -f "$T.lua" "$T.scn" "$T.sha"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120"
if [ $SC = orders ]; then   # the keys and presses of msl_input.txt at its clocks: "MISSION start" is reached at clock 1; the tail's lines are not in guest64.log here, so no until on them
  STEPS="$STEPS;$(tr -d '\r' < "$FD/msl_input.txt" | awk 'BEGIN {c = 1} $1 == "clock" {printf "w:%d;", $2 - c; c = $2} $1 == "w" && $2 < 100 {printf "w:%d;", $2; c += $2} $1 == "key" {printf "key:%d;", 48 + $2} $1 == "click" {printf "click;"}' | sed 's/;$//')"
fi
STEPS="$STEPS;until:MISSION RESULT:400;end"
if [ "${MSLX_DRY:-0}" = 1 ]; then echo "MSLX DRY: $T ready; BSM03 play $PLAY; steps $STEPS"; ls -la "$T/BSP64/user/$(dirname $L)"; rm -rf "${T:?}"; exit 0; fi
rm -rf "out/w4060/${N:?}"
W4060_SPEED=1 W4060_MACHINE=$M W4060_HR_ARGS="$HR" W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} bash tools/win4060/w4060_run.sh "$N" "$T" BSM03 $PLAY "$STEPS" 900 > "$T.txt" 2>&1; tail -n 2 "$T.txt" | cut -c1-220
rm -rf "${T:?}"
python -B "$FD/msl_judge.py" "out/w4060/$N/guest64.log" "out/w4060/$N/engine.log" --game "$GAME" --expect $SC | tee "out/w4060/$N/MSLX_VERDICT.txt"; exit "${PIPESTATUS[0]}"
}
main "$@"
