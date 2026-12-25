#!/bin/bash
# mk_linux.sh STAGE "ID [ID ...]" RUN [MODES="loss win soak"]  - hidden flights of missionkit missions on the Linux test machine pctest.
#   STAGE: a data stage WITH the layers newmis and missionkit whose missions are in newmis files (scripts/missions/newmis/...). Only the newmis
#   files of the stage travel (tools/newmis/fly/pack.py); the mission's script gets the missionkit tail (flight_tail.py, MK_FLIGHT=mode).
#   One flight after the other through tools/newmis/fly/lx_fly.sh; the verdict of that runner is about round-3 missions and is ignored here:
#   MISSIONKIT.sh judges the engine.log that comes back. NM3_PKG / NM3_GAME as in lx_fly.sh (Linux package and game data on pctest).
#   Logs: ${NM3_WORK:-D:/BSP_work/newmis3}/flights/<ID>_<RUN>_<mode>/. Exit 0 = every flight PASS.
# Refuses to run with an lx_fly.sh that still puts files on big (fixed on branch newmis3, helper flight_linux, 24.12: merge that first).
ST=${1:?stage}; IDS=${2:?missiontree ids}; RUN=${3:?run name}; MODES=${4:-loss win soak}
HERE=$(cd "$(dirname "$0")" && pwd); NM=$(cd "$HERE/../../newmis" && pwd); LX=$NM/fly/lx_fly.sh; W=${NM3_WORK:-D:/BSP_work/newmis3}; RC=0
if [ ! -f "$NM/../linuxfly/pctest.py" ] || grep -v '^ *#' "$LX" | grep -q 'scp '; then echo "mk_linux: $LX still writes to big; merge the lx_fly.sh fix (branch newmis3) first"; exit 2; fi
[ -f "$ST/files.tsv" ] || { echo "mk_linux: no stage $ST"; exit 2; }
for id in $IDS; do for md in $MODES; do
  case $md in loss) P=600; S=3;; soak) P=660; S=1;; careful|average|careless) P=2800; S=2;; *) P=2800; S=3;; esac       # play seconds of the mission clock, game speed
  MK_FLIGHT=$md NM3_STAGE=$ST bash "$LX" "$id" "${RUN}_$md" pctest $P $S > "$W/mk_${id}_${RUN}_$md.txt" 2>&1
  E=$W/flights/${id}_${RUN}_$md/engine.log
  [ -f "$E" ] || { echo "MISSIONKIT $id $md FAIL | no engine.log ($(tail -1 "$W/mk_${id}_${RUN}_$md.txt" | cut -c1-200))"; RC=1; continue; }
  JUDGE=$E bash "$HERE/MISSIONKIT.sh" - - "$id" "$md" || RC=1
done; done
exit $RC
