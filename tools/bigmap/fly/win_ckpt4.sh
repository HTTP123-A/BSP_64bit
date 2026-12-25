#!/bin/bash
# win_ckpt4.sh ID RUN [SPEED=3] [LAST=number of checkpoints]  - opens every saved point of a mission on ONE Windows test machine, each in a NEW game process ("close the game, start it again, continue").
#   Start 0 begins the mission and is closed when checkpoint 1 is saved; start n (1..LAST) continues from checkpoint n (resume=1) on the player's folder that start n-1 left, and is closed when
#   checkpoint n+1 is saved; the last one plays PLAY_B s. A mission keeps only its last checkpoint, so one long flight leaves only the last one to open.
#   env: ON=win4060|main|lg|lenovo (needed), PKG, STAGE, OVER, DIFF, BIGMAP_WORK as in win_fly.sh; PLAY=3000 (longest play of one start, s of mission clock), PLAY_B=600 (the last start),
#        START=n (go on at start n of an earlier run of this name, when a machine failed), DRY=1 (only start 0's test package)
#   Mode ckpt = help: targets left over after a while are removed by force, so this proves loading and going on, not that the mission can be won.
#   FAIL(Rn) names pace_judge.py's rules: R8 = the load itself; others (R13 = a course) may speak of the start before, which had itself been loaded.
#   Result: $BIGMAP_WORK/flight/<ID>_<RUN>_s0 .. _sLAST ; in s1.. run/ = the start before, run2/ = the start on the saved point, judge.txt. Last line: CKPT4 .. PASS|FAIL. Exit 0 PASS, 1 FAIL, 2 INFRA, 3 busy.
main() {
ID=${1:?mission id}; RUN=${2:?run name}; SPEED=${3:-3}; HERE=$(cd "$(dirname "$0")" && (pwd -W 2>/dev/null || pwd)); export BIGMAP_WORK=${BIGMAP_WORK:-D:/BSP_work/formation}; F=$BIGMAP_WORK/flight/${ID}_${RUN}_s
[ -n "$ON" ] || { echo "INFRA ON=<machine> is needed: the player's folder is fetched from it"; exit 2; }
LAST=${4:-$(python -B -c "import json,sys;d=json.load(open(sys.argv[1]));print(max(map(int,d['checkpoints'])))" "$HERE/../okin_pace.json")}; bad=0; sum=""
for ((n = ${START:-0}; n <= LAST; n++)); do
  P=${PLAY:-3000}; C=$((n + 1)); [ $n -lt "$LAST" ] || { P=${PLAY_B:-600}; C=0; }; FR=""; [ $n = 0 ] || FR=$F$((n - 1))/profile
  echo "== start $n: $([ $n = 0 ] && echo "new mission" || echo "from checkpoint $n"), $([ $C = 0 ] && echo "plays $P s" || echo "to checkpoint $C")"
  LEG=1 FROM=$FR CKPT=$C NOJUDGE=1 bash "$HERE/win_fly.sh" "$ID" "${RUN}_s$n" ckpt "$P" "$SPEED"; rc=$?
  [ -z "$DRY" ] || exit $rc
  [ $rc = 0 ] || { echo "CKPT4 $ID $RUN INFRA at start $n (exit $rc); again with START=$n"; exit $rc; }
  [ $n != 0 ] || continue
  pair "$F$((n - 1))" "$F$n" || { echo "CKPT4 $ID $RUN INFRA: logs of start $((n - 1)) or $n are missing"; exit 2; }
  python -B "$HERE/../pace_judge.py" "$F$n" --mode ckpt > "$F$n/judge.txt"; r=$?; tail -n 1 "$F$n/judge.txt"
  L=$(grep -o 'after the load: checkpoint [0-9]* loaded stage [0-9]*' "$F$n/judge.txt" | head -1); case "$L" in *"checkpoint $n loaded"*) ;; *) r=1; echo "start $n loaded '${L:-nothing}', want checkpoint $n";; esac
  [ $r = 0 ] || bad=1; sum="$sum $n:$([ $r = 0 ] && echo PASS || echo "FAIL($(tail -n 1 "$F$n/judge.txt" | grep -o 'R[0-9][0-9]* ' | sort -u | tr -d '\n '))")"
done
echo "CKPT4 $ID $RUN $([ $bad = 0 ] && echo PASS || echo FAIL) | checkpoints$sum"; exit $bad
}
pair() {   # PREVIOUS THIS: this start's logs -> run2/, the logs of the start before -> run/
  local a=$1/run; [ ! -d "$1/run2" ] || a=$1/run2; [ -f "$a/engine.log" ] && [ -f "$2/run/engine.log" ] || return 1
  [ -d "$2/run2" ] || { mv "$2/run" "$2/run2" && mkdir "$2/run"; } && cp "$a"/*.log "$2/run/"
}
[ "${1:-}" = --source ] || main "$@"
