#!/bin/bash
# fly_sky.sh - hidden sky flights on the A40, driven from the main PC (big is only the ssh jump host; model: ng2_visuals tools/visuals/lx_feat.sh).
#   fly_sky.sh fly NAME ID [KEY=VALUE ..]   one flight, waits for its end, prints the RUN line; several may run at once (the A40 part lets at most 4 fly)
#        ID: USN16 (Samar; the id LOMP09 does not exist) LOMP07 PRCP08 USN19 USN02 (Java Sea, light step) IJN15. KEYs: see sky_run.sh, e.g. PKGV=pkg_new LAYER=1 LEVEL=Low W=3840 H=2160 PERF=1 ONLY=a+e1 GPU=1
#             RENDER="sky_clouds=0 ..." (what the menu writes)   TAIL=<lua file> (another rig's tail instead of sky_tail.lua, with TAIL_SCRIPT= the script it hangs on)
#   fly_sky.sh start NAME ID [..]           the same without waiting     wait NAME [..]
#   fly_sky.sh push                         sends sky_judge.py, sheet.py, horizon_line.py, storm_judge's folder to $BASE/fly/tools (judging happens on the A40)
#   fly_sky.sh sh                           a script on stdin, run on the A40 in $BASE
#   fly_sky.sh get FILE.. DIR               fetches files / folders (paths below $BASE) into DIR, one tar (C:\BSP\w\disk_queue.ps1 may hold it for a while: it is not dead, do not start it again)
#   fly_sky.sh view FILE LOCAL              one small file (a sheet, a log) to a local file, no unpack. Use it for a look on C: while the PC's disk queue holds D: unpacks
#   fly_sky.sh clean NAME..                 removes run folders of ours
read -r BIG A < "${SKY_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}" && [ -n "$A" ] || { echo "RUN INFRA no a40_ssh.txt (jump host, A40 name)"; exit 2; }; A=${A%$'\r'}
BASE=/dev/shm/t2home/bsp_ci/agents/ng2sky; HERE=$(cd "$(dirname "$0")" && pwd); S="ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=20"
R() { $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A 'bash -s'"; }      # script on stdin
P() { $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A '$1'"; }           # one command, stdin / stdout piped through
okname() { case "$1" in ''|*[!A-Za-z0-9_]*) echo "bad run name '$1'"; exit 2;; esac; }
start() { local n=$1 id=$2 T; okname "$n"; shift 2; T=$(mktemp -d); { echo "ID=$id"; for kv in "$@"; do case "$kv" in TAIL=*) cp "${kv#TAIL=}" $T/tail.lua || exit 2; echo CUSTOM=1;; *=*) printf '%s="%s"\n' "${kv%%=*}" "${kv#*=}";; *) echo "bad key $kv"; exit 2;; esac; done; } > $T/job.env
  sed 's/\r$//' "$HERE/sky_run.sh" > $T/sky_run.sh; cp "$HERE/sky_tail.lua" "$HERE/../win4060/flights/ini_set.py" $T/
  tar -C $T -cf - . | P "rm -rf $BASE/runs/$n && mkdir -p $BASE/runs/$n/job && tar -xf - -C $BASE/runs/$n/job && cd $BASE/runs/$n && (setsid nohup bash job/sky_run.sh $n > runner.txt 2>&1 < /dev/null &); echo SENT" | grep -q SENT || { echo "RUN INFRA $n not started"; exit 2; }; rm -rf "$T"; }
waitrun() { local n=$1 d end=$(($(date +%s) + ${SKY_WAIT:-3000})); while [ "$(date +%s)" -lt $end ]; do d=$(echo "for i in \$(seq 100); do [ -f $BASE/runs/$n/done ] && { cat $BASE/runs/$n/remote.txt; exit; }; sleep 2; done; echo WAIT" | R 2>/dev/null); case "$d" in WAIT) ;; '') sleep 5;; *) echo "$d"; return;; esac; done; echo "RUN INFRA $n not done"; return 2; }
c=${1:?fly|start|wait|push|sh|get|clean}; shift
case $c in
fly) start "$@"; waitrun "$1";;
start) start "$@";;
wait) for n in "$@"; do waitrun "$n"; done;;
push) T=$(mktemp -d); cp "$HERE"/*.py "$HERE/../horizonline/horizon_line.py" "$HERE/../gpuprof/gpu_report.py" $T/; mkdir $T/vis; cp ${SKY_VIS:-C:/BSP/w/ng2_visuals/tools/visuals}/{storm_judge,sun_judge}.py $T/vis/; tar -C $T -cf - . | P "mkdir -p $BASE/fly/tools && tar -xf - -C $BASE/fly/tools && ls $BASE/fly/tools"; rm -rf "$T";;
sh) { echo "cd $BASE"; cat; } | R;;
get) D=${@: -1}; mkdir -p "$D"; P "cd $BASE && tar -chf - ${*:1:$#-1}" | tar -C "$D" -xf -;;
view) P "cat $BASE/$1" > "$2";;
clean) for n in "$@"; do okname $n; echo "rm -rf $BASE/runs/$n"; done | R;;
*) exit 2;;
esac
