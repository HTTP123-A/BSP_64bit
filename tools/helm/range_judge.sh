#!/bin/bash
# range_judge.sh turns|form|formlua|isles NAME...           verdict of runs that lie on the A40 (judge.py goes there, no log comes to the main PC). VIEW=n: last n lines
# range_judge.sh astern NAME...                  any plan: ships that back out (HELM B) more than two lengths from land = FAIL
# range_judge.sh boats NAME...                   flights of the plan boats: boats.py with the height map of the mission's scene
# range_judge.sh table "BEFORE NAMES" "AFTER NAMES"  the table of range_table.py
HERE=$(cd "$(dirname "$0")" && pwd); AH=${HR_AH:-D:/BSP_work/aihelm/tools/ah.sh}; K=${1:?turns|form|isles|table}; shift
logs() { for n in "$@"; do printf 'runs/%s/run/guest64.log ' "$n"; done; }
{ echo 'D=$(mktemp -d ./hr.XXXXXX)'; for f in judge.py range_table.py $([[ $K = boats || $K = astern ]] && echo boats.py ../missionkit/mklib.py); do echo "cat > \$D/${f##*/} <<'EOF_J'"; tr -d '\r' < "$HERE/$f"; echo EOF_J; done
  for n in $*; do echo "[ -f runs/$n/done ] || echo '  ($n still flies)'; [ -f runs/$n/run/guest64.log ] && grep -ahE 'guest fault|STOP:' runs/$n/run/guest64.log | head -2; grep -a INFRA runs/$n/remote.txt"; done
  if [ "$K" = table ]; then echo "python3 -B \$D/range_table.py --before $(logs $1) --after $(logs $2)"
  elif [[ $K = boats || $K = astern ]]; then echo "KIND=$K"; cat <<'X'
G=/dev/shm/memguard/data_game_data_b2011; pairs() { for n in "$@"; do M=$(sed -n 's/^MISSION=\([^;]*\);.*/\1/p' runs/$n/job/job.env)
  S=$(sed -n "/\"id\"\] = \"$M\"/,/sceneFile/p" $G/scripts/datatables/missiontree.lua | grep -m1 sceneFile | sed 's/.*"\([^"]*\)".*/\1/'); [ "$M" = WW2RPLT ] && [ "$KIND" = astern ] && S=sea || S=$(find $G/universe/scenes -iname "${S##*/}" | head -1); echo "runs/$n/run/guest64.log=$S"; done; }
X
    echo "nice -n 19 python3 -B \$D/boats.py $([ "$K" = astern ] && echo astern) \$G ${UNTIL:+until=$UNTIL} \$(pairs $*) | tail -${VIEW:-400}"
  else echo "python3 -B \$D/judge.py $K $(logs "$@") | tail -${VIEW:-400}"; fi
  echo 'rm -rf "$D"'; } | bash "$AH" sh
