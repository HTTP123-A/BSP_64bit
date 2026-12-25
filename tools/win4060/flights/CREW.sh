#!/bin/bash
# CREW.sh PACKAGE_DIR SCN [MACHINE=win4060] - the crew flights ([crew]) on Windows, hidden: the same scenes, tail and judge as tools/linuxfly/crew/crew_lx.sh.
#   SCN = peace | alarm | sink | cost | costoff | plant1 .. plant9.   MACHINE = win4060 | lg | lenovo (cost: the machine's GPU is in hidden_run.txt).
#   PACKAGE_DIR = a package built from a tree with the crewfinish engine (its log must know "crew: ship t="): BSP64\ + SHA256.txt.
# TRAIN rules 15, 16: runs only from D:\BSP_work\kit (bash tools/win4060/flights/CREW.sh ...), so these must be in the kit: tools/win4060/flights/{CREW.sh,
# crew_tail.lua,crew_scene.py}, tools/linuxfly/crew/crew_judge.py (+ src/x64/clean/own/ships/crew_places_classes.h of the package's tree, or CREW_TABLE=<file>).
# The variant of the package is made of hard links (no copy of 10 GB) in CREW_VAR; only the changed files are written. The judge reads this PC's models.
main() {
G=$(cd "$(dirname "$0")/../../.." && pwd); cd "$G" || exit 2; export G; PK=${1:?package dir}; SC=${2:?scenario}; M=${3:-win4060}; FD=tools/win4060/flights
case "$(pwd -W 2>/dev/null || pwd)" in [Dd]:/BSP_work/kit) ;; *) [ "${CREW_DRY:-0}" = 1 ] || { echo "CREW REFUSED: flights run only from D:/BSP_work/kit (TRAIN rule 15)"; exit 2; };; esac
GAME=${BSP_GAME:-C:/BSP/BSP_Source/out/game}; L=scripts/missions/ijn/ijn_4_java.lua; C=universe/scenes/missions/ijn/ijn_4_java.scn
[ -f "$GAME/$L" ] && [ -f "$GAME/$C" ] || { echo "CREW INFRA: no $L / $C in $GAME"; exit 2; }
grep -aq "crew: ship t=" "$PK/BSP64/Battlestations Pacific x64.exe" || { echo "CREW INFRA: this package's program has no crew trace (build it from crewfinish)"; exit 2; }
K="trace=1 deck=2 log=1"; SPD=2; JA=; HR="-Shots 999999999 -ShotClock 5"
case $SC in
peace) SN=peace; PLAY=150; JA="--need floor,wall,barrel,gun,uniform,wet,walkers,moving,aboard,classes,cost";;
alarm) SN=alarm; PLAY=175; K="$K stand_down_s=20"; JA="--need floor,wall,barrel,uniform,inside,walkers,manned,aboard,cost";;
sink) SN=sink; PLAY=165; JA="--need floor,wet,capsized,deadmount,cost";;
cost) SN=cost; PLAY=60; SPD=1; K="trace=0 deck=2 log=1 ships_full=20"; HR="-Shots 999999999 -ShotClock 30 -D3d9Extra 'time_frames=100'";;
costoff) SN=cost; PLAY=60; SPD=1; K="enabled=0"; HR="-Shots 999999999 -ShotClock 30 -D3d9Extra 'time_frames=100'";;
plant[1-9]) k=${SC#plant}; K="$K plant=$k"; JA="--planted $k"; case $k in 3|4|7|9) SN=sink; PLAY=165;; 5) SN=alarm; PLAY=100;; *) SN=peace; PLAY=60;; esac;;
*) echo "CREW: scenario $SC"; exit 2;; esac
N=${CREW_NAME:-CREW_$SC}; T=${CREW_VAR:-D:/BSP_work/crewfinish/winpkg}/$SC; mkdir -p "$(dirname "$T")" || exit 2; rm -rf "${T:?}"
cp -rl "$PK" "$T" 2>/dev/null || { rm -rf "${T:?}"; echo "CREW INFRA: no hard links from $PK to $T (another disk?): set CREW_VAR to a folder on the package's disk"; exit 2; }
new() { mkdir -p "$(dirname "$1")"; rm -f "$1"; cat > "$1"; }                        # never write through a link into the package
old() { find "$T/BSP64/user" -ipath "$T/BSP64/user/$1" -type f 2>/dev/null | head -1; }  # the package's own overlay goes before the installed data
SL=$(old $L); SC0=$(old $C); SL=${SL:-$GAME/$L}; SC0=${SC0:-$GAME/$C}
{ cat "$SL"; echo; echo "CREW_SCN = \"$SN\""; cat $FD/crew_tail.lua; } > "$T.lua" && python -B $FD/crew_scene.py "$SC0" "$T.scn" $SN || exit 2
rm -f "$T/BSP64/user/$L" "$T/BSP64/user/$C"; new "$T/BSP64/user/$L" < "$T.lua"; new "$T/BSP64/user/$C" < "$T.scn"
{ printf '[crew]\r\n'; for kv in $K; do printf '%s\r\n' "$kv"; done; } | new "$T/BSP64/bin/boot/bsp_user.ini"
{ cat "$PK/SHA256.txt"; echo "crew $(cat "$T.lua" "$T.scn" "$T/BSP64/bin/boot/bsp_user.ini" | sha256sum | cut -c1-16)"; } > "$T.sha" && new "$T/SHA256.txt" < "$T.sha"; rm -f "$T.lua" "$T.scn" "$T.sha"
STEPS="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:120;w:$((PLAY / SPD + 60));end"
if [ "${CREW_DRY:-0}" = 1 ]; then echo "CREW DRY: $T ready; mission IJN04 play $PLAY speed $SPD; steps $STEPS"; cat "$T/BSP64/bin/boot/bsp_user.ini"; exit 0; fi
rm -rf "out/w4060/${N:?}"
W4060_SPEED=$SPD W4060_MACHINE=$M W4060_HR_ARGS="$HR" W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-10000} bash tools/win4060/w4060_run.sh "$N" "$T" IJN04 $PLAY "$STEPS" 900 > "$T.txt" 2>&1; tail -n 2 "$T.txt" | cut -c1-220
rm -rf "${T:?}"
case $SC in cost|costoff) python -B tools/linuxfly/crew/crew_judge.py --costs "out/w4060/$N"; exit $?;; esac
python -B tools/linuxfly/crew/crew_judge.py "out/w4060/$N" $JA | tee "out/w4060/$N/CREW_VERDICT.txt"; exit "${PIPESTATUS[0]}"
}
main "$@"
