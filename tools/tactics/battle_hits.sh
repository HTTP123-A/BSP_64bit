#!/bin/bash
# battle_hits.sh RUN MISSION BIN [INI=""] [REPEAT=1] [FROM=0 TO=0] [PLAY=3000] - one battle flight in this lane with the settings of tools/battle
#   (battle_run.sh: speed 4, fixed=1, 640 x 360) plus battle_hits.lua: who hits whom with torpedoes and who hits his own side. Prints the events; the run
#   stays on the A40. BH_SHOW="regex" shows other lines. BH_JUDGE=1: show a finished run again.
main() {
G=$(cd "$(dirname "$0")/../.." && pwd); AH=${AH:-D:/BSP_work/aihelm_tac/tools/ah.sh}; W=${TT_WORK:-D:/BSP_work/aihelm_tac}; T=$(dirname "$AH")
RUN=${1:?run}; M=${2:?mission}; B=${3:?bin}; INI=$4; R=${5:-1}; FROM=${6:-0}; TO=${7:-0}; PLAY=${8:-3000}; J=$W/jobs/$RUN
case $RUN in *[!A-Za-z0-9_]*) echo "bad run name"; exit 2;; esac
if [ -z "$BH_JUDGE" ]; then rm -rf "${J:?}"; P=$J/save/user_folders/csidl_5/Battlestations-Pacific; mkdir -p "$P"
sed -n "s/^  printf '\(Language.*\)' > .*/\1/p" "$G/tools/battle/battle_run.sh" | head -1 | xargs -0 printf > "$P/options.txt"
[ "$(grep -c . "$P/options.txt")" -gt 10 ] || { echo "options.txt not taken from battle_run.sh"; exit 2; }
{ echo "BT_RUN = $R; BT_PLAY = $PLAY; BT_FROM = $FROM; BT_TO = $TO"; cat "$G/tools/battle/battle.lua"; echo; cat "$G/tools/tactics/battle_hits.lua"; } | tr -d '\r' > "$J/tail.lua"
cat > "$J/job.env" <<E
BIN=$B; MISSION=$M; PLAY=$((PLAY + 400)); SPEED=4; LIMIT=$((PLAY * 5 + 900)); TEST_EXTRA="fixed=1"; W=640; H=360
INI="helm.stat=1 $INI"; TAIL_SCRIPT=scripts/global/smartweapons.lua; STOP_ON="6|lua: BT END"
E
cp "$T/ini_set.py" "$T/ah_run.sh" "$J/"
{ echo "rm -rf runs/$RUN; mkdir -p runs/$RUN/job; base64 -d <<'EOF_J' | tar -C runs/$RUN/job -xzf -"; tar -C "$J" -czf - . | base64; echo EOF_J
  echo "cd runs/$RUN && (setsid nohup bash job/ah_run.sh $RUN > runner.txt 2>&1 < /dev/null &); echo started"; } | bash "$AH" sh | grep -q started || { echo "RUN INFRA $RUN not started"; exit 2; }
fi
for i in $(seq 60); do d=$(echo "for i in \$(seq 50); do [ -f runs/$RUN/done ] && { echo DONE; exit; }; sleep 5; done; echo WAIT" | bash "$AH" sh); [ "$d" = DONE ] && break; [ "$d" = WAIT ] || sleep 10; done
[ "$d" = DONE ] || { echo "RUN INFRA $RUN not done"; exit 2; }
echo "grep -a '^RUN\|INFRA' runs/$RUN/remote.txt | cut -c1-120; grep -aE '${BH_SHOW:-lua: BT (BH|KILL|END|ERROR)|NEWMIS|aitactics: t|STOP:|guest fault|Lua error}' runs/$RUN/run/guest64.log | grep -v COST | sed 's/^\[[^]]*\] //; s/^lua: //' | cut -c1-260" | bash "$AH" sh
}
main "$@"; exit
