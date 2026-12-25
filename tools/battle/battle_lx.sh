#!/bin/bash
# battle_lx.sh - battle flights on the A40, hidden: missions led by the computer on both sides, N repeats, for the before / after table (battle_compare.py)
#   battle_lx.sh fly BIN RUNS MISSION[:PLAY[:SPEED]] ..   e.g.  battle_lx.sh fly watch 3 WW2SAVO:2400     flies and waits; ends by the table of that build
#        a repeat that has its BT END line is not flown again (BT_FRESH=1: all again). A dropped connection or a killed wait does not end the flights.
#   battle_lx.sh set BIN [RUNS]            the six missions of the job (battle_set.txt), RUNS (2) times
#   battle_lx.sh status | table BIN | compare BIN_BEFORE BIN_AFTER [BIN_COUNTER] | causes BIN [MISSION] | log NAME [REGEX] | drop NAME..
#        causes: what hit every ship that was lost and the health of those still afloat (BT CAUSE, BT LEFT of battle.lua; flights from 25.12 06:36 on)
#   BT_TOOLS = folder of ah.sh / ah_run.sh / ini_set.py    BT_TAG = other name in place of BIN    BT_INI = more "section.key=value"    BT_SLOTS = 1..3
# Nothing is copied to the main PC: the logs stay on the A40 (bt/res/bt_<TAG>_<MISSION>_r<N>) and are judged there, only the text comes back.
# fixed=1: every picture is 0.05 s x SPEED of the battle, whatever the load of the shared server (without it a slow picture lets the ships think less often and
# the load would be in the result); the physics step is 0.05 s at any SPEED (the game runs SPEED steps a picture). 640 x 360, no antialiasing. Same SPEED and
# PLAY for before and after. A flight ends 6 s after "BT END" (the clock of a finished mission stands still).
HERE=$(cd "$(dirname "$0")" && pwd); T=${BT_TOOLS:-D:/BSP_work/aihelm/tools}; [ -f "$T/ah.sh" ] || { echo "no $T/ah.sh"; exit 2; }
SH() { tr -d '\r' | bash "$T/ah.sh" sh; }                              # a script on stdin, run on the A40 in the job's folder
JUDGE() { { echo "mkdir -p bt/tool; cat > bt/tool/battle_compare.py <<'EOF_P'"; cat "$HERE/battle_compare.py"; echo EOF_P; echo "nice -n 19 python3 -B -I bt/tool/battle_compare.py $*"; } | SH; }
word() { local w; for w in "$@"; do case "$w" in ''|*[!A-Za-z0-9_]*) echo "bad name '$w'"; exit 2;; esac; done; }
C=${1:?fly|set|status|table|compare|causes|log|drop}; shift
[ "$C" = set ] && { B=${1:?build}; N=${2:-2}; set -- "$B" "$N" $(tr -d '\r' < "$HERE/battle_set.txt" | grep -v '^#' | cut -d' ' -f1); C=fly; }
case $C in
fly) B=${1:?build}; N=${2:?repeats}; shift 2; TAG=${BT_TAG:-$B}; word "$B" "$N" "$TAG"; [ -n "$1" ] || { sed -n 2,15p "$0"; exit 2; }; q=q_$(date +%d%H%M%S)_$$
  { echo "mkdir -p bt/tool bt/res bt/log; [ -x bin_$B/bsp_native ] || { echo 'no build bin_$B'; exit 2; }"
    # mv: a running bash or python keeps the file it has open
    for f in "$HERE/battle.lua" "$HERE/battle_cpu.py" "$HERE/battle_run.sh" "$T/ah_run.sh" "$T/ini_set.py"; do b=$(basename "$f"); echo "cat > bt/tool/$b.$q <<'EOF_F'"; cat "$f"; echo; echo EOF_F; echo "mv bt/tool/$b.$q bt/tool/$b"; done
    echo "cat > bt/log/$q.txt <<'EOF_Q'"
    for r in $(seq "$N"); do for m in "$@"; do IFS=: read -r id play speed <<< "$m"; word "$id"; echo "bt_${TAG}_${id}_r$r $B $id ${play:-3600} ${speed:-4} $r $BT_INI"; done; done; echo EOF_Q
    echo "(BT_SLOTS=${BT_SLOTS:-3} BT_FRESH=$BT_FRESH setsid nohup nice -n 19 bash bt/tool/battle_run.sh bt/log/$q.txt > bt/log/$q.log 2>&1 < /dev/null &); echo STARTED $q"; } | SH | grep -a "STARTED\|no build" || { echo "RUN INFRA not started"; exit 2; }
  [ -n "$BT_NOWAIT" ] && exit 0
  while :; do o=$(echo "for i in \$(seq 20); do grep -q 'QUEUE DONE' bt/log/$q.log && break; sleep 5; done; cat bt/log/$q.log" | SH 2>/dev/null); case "$o" in *"QUEUE DONE"*) break;; esac; sleep 5; done
  echo "$o"; JUDGE table bt/res "$TAG";;
status) echo 'for r in runs/*; do [ -f $r/done ] || echo "$r $(grep -a "MISSION played" $r/run/guest64.log 2>/dev/null | tail -1 | cut -c1-140)"; done; for l in $(ls -t bt/log/*.log | head -3); do echo "$l"; tail -40 $l; done; uptime' | SH;;
table) word "$1"; JUDGE table bt/res "$1";;
compare) word "$@"; JUDGE compare bt/res "$@";;
log) word "$1"; e=${2:-lua: BT|HELM STAT}; echo "grep -haE '$e' bt/res/$1/guest64.log runs/$1/run/guest64.log 2>/dev/null" | SH;;
causes) word "$1"; word "${2:-x}"; echo "for r in bt/res/bt_$1_${2:-*}_r*; do echo \"== \$r\"; grep -ahE 'lua: BT (CAUSE|LEFT|END|ERROR)' \$r/guest64.log | sed 's/.*lua: BT //'; done" | SH;;
drop) word "$@"; for n in "$@"; do echo "rm -rf bt/res/$n"; done | SH;;
*) sed -n 2,15p "$0"; exit 2;;
esac
