#!/bin/bash
# crew_lx.sh - the crew flights ([crew]) on the A40, headless, from the main PC (big is only the ssh jump host). At most 3 of ours at once, nice 19.
#   crew_lx.sh sync                  judge, model readers and the table -> $BASE/judge (after every change of them)
#   crew_lx.sh fly NAME SCN [INI..]  SCN = peace | alarm | sink | cost | costoff | costtrace | plant1 .. plant9; INI = more "section.key=value". Waits, judges on the A40,
#                                    or mission:ID = that mission as it is, the shipped settings (only the trace on)
#                                    fetches VERDICT, logs and the marked pictures (CREW_PICS="clock clock ..", default every 6th) to $OUT/NAME
#   crew_lx.sh fetch NAME            the packed result of a run again (a transfer that broke off)
#   crew_lx.sh rejudge NAME ARGS..   the judge again on a run still on the A40 (CREW_KEEP=1)
#   crew_lx.sh costs NAME..          frame ms and the crew's own ms of kept cost runs, side by side
#   crew_lx.sh pics NAME F..         named pictures of a kept run      crew_lx.sh clean NAME
read -r BIG A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}" && [ -n "$A" ] || { echo "RUN INFRA no out/a40_ssh.txt (jump host, A40 name)"; exit 2; }; A=${A%$'\r'}
BASE=/dev/shm/t2home/bsp_ci/agents/crewfinish; OUT=${CREW_OUT:-D:/BSP_work/crewfinish/runs}; HERE=$(cd "$(dirname "$0")" && pwd); T=$(cd "$HERE/../.." && pwd)
S="ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=20"
R() { tr -d '\r' | $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A 'bash -s'"; }           # script on stdin
P() { $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A '$1'"; }                            # one command, stdin/stdout piped through
bring() { local n=$1 i; for i in 1 2 3; do rm -rf "${OUT:?}/$n"; mkdir -p "$OUT/$n"; timeout 240 $S $BIG "ssh -o BatchMode=yes $A 'cat $BASE/runs/$n/home.tgz'" < /dev/null | tar -C "$OUT/$n" -xzf - && return 0; echo "fetch $i of $n broke off"; done; return 1; }
okname() { case "$1" in ''|*[!A-Za-z0-9_]*) echo "bad run name '$1'"; exit 2;; esac; }
case ${1:?sync|fly|rejudge|pics|clean} in
sync) D=$(mktemp -d) || exit 2; cp "$HERE/crew_judge.py" "$T/mod/fire_team/stations.py" "$D/"; C=$T/../src/x64/clean/own/ships/crew_places_classes.h; [ -f "$C" ] && cp "$C" "$D/"
  # stations.py looks for its helpers two folders up from its own: the same layout there
  mkdir -p "$D/tools/mod/fire_team" "$D/tools/mod/validate" "$D/tools/airgroup"; mv "$D/stations.py" "$D/tools/mod/fire_team/"; cp "$T"/mod/validate/*.py "$D/tools/mod/validate/"; cp "$T"/airgroup/lua_tables.py "$D/tools/airgroup/"
  tar -C "$D" -cf - . | P "mkdir -p $BASE/judge/cache && cd $BASE/judge && tar -xf - && rm -f fire_team && ls"; rm -rf "$D";;
fly) n=${2:?name}; okname "$n"; SC=${3:?scenario}; shift 3; J=${CREW_JOBS:-D:/BSP_work/crewfinish/jobs}/$n; rm -rf "${J:?}"; mkdir -p "$J"
  INI="crew.trace=1 crew.deck=2 crew.log=1"; NEED=; PL=; SPD=2; SH="shot_clock=5"
  case $SC in
  peace) SN=peace; PLAY=150; NEED="--need floor,wall,barrel,gun,uniform,wet,walkers,moving,aboard,classes,cost";;
  alarm) SN=alarm; PLAY=175; SH="shot_clock=3"; INI="$INI crew.stand_down_s=20"; NEED="--need floor,wall,barrel,uniform,inside,walkers,manned,aboard,cost";;
  sink) SN=sink; PLAY=165; SH="shot_clock=4"; NEED="--need floor,wet,capsized,deadmount,cost";;
  cost) SN=cost; PLAY=60; SPD=1; SH="shot_clock=30\ntime_frames=100"; INI="$INI crew.trace=0 crew.ships_full=20";;
  costoff) SN=cost; PLAY=60; SPD=1; SH="shot_clock=30\ntime_frames=100"; INI="crew.enabled=0";;
  costtrace) SN=cost; PLAY=40; SPD=1; SH="shot_clock=10"; INI="$INI crew.ships_full=20"; NEED="--need floor,wall,barrel,uniform,cost";;
  plant[1-9]) k=${SC#plant}; INI="$INI crew.plant=$k"; PL="--planted $k"; case $k in 3|4|7|9) SN=sink; PLAY=165;;   # 9 shows only where figures are deleted and their addresses used again
     5) SN=alarm; PLAY=100;; *) SN=peace; PLAY=60;; esac; SH="shot_clock=10";;
  mission:[A-Z]*) SN=; PLAY=120; SH="shot_clock=20"; INI="crew.trace=1 crew.log=1"; NEED="--need floor,wall,cost";;   # a real mission as the player has it, no script of ours
  *) echo "scenario $SC"; exit 2;; esac
  JD="$NEED $PL"; case $SC in cost|costoff) JD=;; esac
  printf 'MISSION=IJN04; PLAY=%s; SPEED=%s; LIMIT=1500; SHOTS="%s"; TAIL_SCRIPT=scripts/missions/ijn/ijn_4_java.lua; SCENE=universe/scenes/missions/ijn/ijn_4_java.scn; SCN=%s; INI="%s"; JUDGE="%s"\n' "${CREW_PLAY:-$PLAY}" "${CREW_SPEED:-$SPD}" "$SH" "$SN" "$INI $*" "$JD" > "$J/job.env"
  case $SC in mission:*) sed -i "s/^MISSION=IJN04/MISSION=${SC#mission:}/; s/ TAIL_SCRIPT=[^;]*;//; s/ SCENE=[^;]*; SCN=;//" "$J/job.env";; esac
  [ -n "$JD" ] || sed -i 's/; JUDGE=""//' "$J/job.env"
  { echo "CREW_SCN = \"$SN\" ${CREW_LUA:-}"; cat "$T/win4060/flights/crew_tail.lua"; } | tr -d '\r' > "$J/tail.lua"; cp "$T/win4060/flights/crew_scene.py" "$J/"; tr -d '\r' < "$T/win4060/flights/ini_set.py" > "$J/ini_set.py"; tr -d '\r' < "$HERE/crew_run.sh" > "$J/crew_run.sh"
  tar -C "$J" -cf - . | P "rm -rf $BASE/runs/$n && mkdir -p $BASE/runs/$n/job && tar -xf - -C $BASE/runs/$n/job && echo SENT" | grep -q SENT || { echo "RUN INFRA $n upload failed"; exit 2; }
  echo "cd $BASE/runs/$n && (setsid nohup bash job/crew_run.sh $n > runner.txt 2>&1 < /dev/null &); echo started" | R | grep -q started || { echo "RUN INFRA $n not started"; exit 2; }
  end=$(($(date +%s) + ${CREW_WAIT:-3000})); d=
  while [ "$(date +%s)" -lt $end ]; do d=$(echo "for i in \$(seq 100); do [ -f $BASE/runs/$n/done ] && { echo DONE; exit; }; sleep 1; done; echo WAIT" | R 2>/dev/null); [ "$d" = DONE ] && break; [ "$d" = WAIT ] || sleep 5; done
  [ "$d" = DONE ] || { echo "RUN INFRA $n not done in ${CREW_WAIT:-3000} s (still on the A40)"; exit 2; }
  # pictures go home as JPEG (0.3 instead of 3.7 MB); a transfer that stands still is ended and tried again
  echo "cd $BASE/runs/$n; rm -rf pic; mkdir -p pic; CREW_PICS='$CREW_PICS' python3 - <<'P'
import glob, os, re
from PIL import Image
want = os.environ['CREW_PICS'].split(); F = sorted(glob.glob('shots/*.png'), key=lambda f: int(re.search(r'frame_(\\d+)', f)[1]))
for i, f in enumerate(F):
    if (re.search(r'clock(\\d+)', f)[1] in want) if want else (i % 6 == 2 or len(F) < 7): Image.open(f).convert('RGB').save('pic/' + os.path.basename(f)[:-3] + 'jpg', quality=88)
P
tar -czf home.tgz VERDICT.txt remote.txt runner.txt lua.txt run/guest64.log pic 2>/dev/null; ls -la home.tgz" | R > /dev/null
bring "$n"
  [ -n "$CREW_KEEP" ] || echo "rm -rf $BASE/runs/$n" | R; cat "$OUT/$n/remote.txt"; cat "$OUT/$n/VERDICT.txt" 2>/dev/null;;
costs) shift; for n in "$@"; do okname "$n"; done; P "cd $BASE/runs && python3 -B $BASE/judge/crew_judge.py --costs $*";;
fetch) okname "$2"; bring "$2"; ls "$OUT/$2";;
rejudge) n=$2; okname "$n"; shift 2; P "cd $BASE/runs/$n && BSP_FT_ROOTS=/dev/shm/memguard/data_game_data_b2011 BSP_FT_CACHE=$BASE/judge/cache CREW_TABLE=$BASE/judge/crew_places_classes.h nice -n 19 python3 -B $BASE/judge/crew_judge.py . $*";;
pics) n=$2; okname "$n"; shift 2; mkdir -p "$OUT/$n/pic"; P "cd $BASE/runs/$n/shots && tar -cf - $*" | tar -C "$OUT/$n/pic" -xf -;;
clean) okname "$2"; echo "[ -d $BASE/runs/$2 ] && rm -rf $BASE/runs/$2; ls $BASE/runs" | R;;
esac
