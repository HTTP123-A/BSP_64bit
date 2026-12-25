#!/bin/bash
# tactics_fly.sh RUN "CASES" [BIN=base] [INI="section.key=value ..."] [PLAY=300] - one hidden A40 flight of the planted tactics cases
#   (tactics_tail.lua on WW2DMST), judged ON the A40 by tactics_judge.py: only the verdict comes back, nothing is copied to the main PC (its disk
#   queue, TRAIN rule 16). ah_run.sh holds a flight back until the lane has a free slot. The run stays on the A40: "ah.sh fetch RUN" waits for its turn in the queue, "ah.sh clean RUN" removes it.
#   TT_MISSION=IJN18 with CASES "MISSION": an ordinary mission, no planted case. TT_SPEED=2: the game clock faster. TT_JUDGE=1: judge the run again, no flight. AH = the job's flight tool.
main() {                                                                     # a function: an edit of this file does not reach a run that waits
G=$(cd "$(dirname "$0")/../.." && pwd); AH=${AH:-D:/BSP_work/aihelm_tac/tools/ah.sh}; W=${TT_WORK:-D:/BSP_work/aihelm_tac}; T=$(dirname "$AH")
RUN=${1:?run}; CASES=${2:?cases}; B=${3:-base}; INI=$4; PLAY=${5:-300}; J=$W/jobs/$RUN
case $RUN in *[!A-Za-z0-9_]*) echo "bad run name"; exit 2;; esac
if [ -z "$TT_JUDGE" ]; then rm -rf "${J:?}"; mkdir -p "$J"
{ echo "TT_CASES = \"$CASES\""; cat "$G/tools/tactics/tactics_tail.lua"; } > "$J/tail.lua"
cat > "$J/job.env" <<E
MISSION=${TT_MISSION:-WW2DMST}; PLAY=$PLAY; SPEED=${TT_SPEED:-1}; LIMIT=$((PLAY * 4 + 600)); INI="$INI"; BIN=$B; TAIL_SCRIPT=scripts/missions/newmis/ww2_denmark_strait.lua
E
[ -z "$TT_MISSION" ] || { rm -f "$J/tail.lua"; sed -i "s/ TAIL_SCRIPT=.*//" "$J/job.env"; }
cp "$T/ini_set.py" "$T/ah_run.sh" "$J/"
{ echo "rm -rf runs/$RUN; mkdir -p runs/$RUN/job; base64 -d <<'EOF_J' | tar -C runs/$RUN/job -xzf -"; tar -C "$J" -czf - . | base64; echo EOF_J
  echo "cd runs/$RUN && (setsid nohup bash job/ah_run.sh $RUN > runner.txt 2>&1 < /dev/null &); echo started"; } | bash "$AH" sh | grep -q started || { echo "RUN INFRA $RUN not started"; exit 2; }
fi
for i in $(seq 60); do d=$(echo "for i in \$(seq 50); do [ -f runs/$RUN/done ] && { echo DONE; exit; }; sleep 5; done; echo WAIT" | bash "$AH" sh); [ "$d" = DONE ] && break; [ "$d" = WAIT ] || sleep 10; done
[ "$d" = DONE ] || { echo "RUN INFRA $RUN not done"; exit 2; }
{ echo "cat > runs/$RUN/judge.py <<'EOF_J'"; tr -d '\r' < "$G/tools/tactics/tactics_judge.py"; echo EOF_J
  echo "grep -a '^RUN\|STOP:\|guest fault' runs/$RUN/remote.txt | cut -c1-200; python3 -B runs/$RUN/judge.py runs/$RUN/run/guest64.log '$CASES'"; } | bash "$AH" sh
}
main "$@"; exit
