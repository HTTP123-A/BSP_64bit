#!/bin/bash
# feat_fly.sh NAME JOBDIR [PICS] - one hidden Linux flight of a lx_feat.sh job folder on the A40, judged THERE (TRAIN.md rule 16): the frames stay on the A40
#   ($BASE/runs/NAME); only the logs, the judges' lines (VERDICT.txt) and the marked pictures come back to $OUT/NAME.
#   PICS = mission clocks in s ("10 26 52"): the picture nearest to each clock is fetched. JUDGE = judges to run ("reef wake island", empty: none).
# feat_fly.sh again NAME [PICS]  judge the run that lies on the A40 again and fetch logs + pictures      feat_fly.sh sh  script on stdin, in $BASE on the A40
# Same A40 folder, package and runner (lx_run.sh: slots, GPU choice, self-test) as lx_feat.sh.
read -r BIG A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}" && [ -n "$A" ] || { echo "RUN INFRA no A40 name"; exit 2; }; A=${A%$'\r'}
BASE=/dev/shm/t2home/bsp_ci/agents/ng2vis; OUT=${LXF_OUT:-D:/BSP_work/ng2_visuals/runs/lx}; HERE=$(cd "$(dirname "$0")" && pwd)
P() { ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=20 $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A '$1'"; }
[ "$1" = sh ] && { { echo "cd $BASE"; cat; } | P 'bash -s'; exit; }
AGAIN=; [ "$1" = again ] && { AGAIN=1; shift; }
n=${1:?name}; case "$n" in *[!A-Za-z0-9_]*) echo "bad name $n"; exit 2;; esac
if [ -n "$AGAIN" ]; then PICS=$2; else JD=${2:?job dir}; PICS=$3
  T=$(mktemp -d); cp -r "$JD/." "$T/"; tr -d '\r' < "$JD/job.env" > "$T/job.env"; cp "$HERE/../win4060/flights/ini_set.py" "$HERE/lx_run.sh" "$T/"
  tar -C "$T" -cf - . | P "rm -rf $BASE/runs/$n && mkdir -p $BASE/runs/$n/job && tar -xf - -C $BASE/runs/$n/job && echo SENT" | grep -q SENT || { rm -rf "$T"; echo "RUN INFRA $n upload failed"; exit 2; }; rm -rf "$T"
  echo "cd $BASE/runs/$n && (setsid nohup bash job/lx_run.sh $n > runner.txt 2>&1 < /dev/null &); echo started" | P 'bash -s' | grep -q started || { echo "RUN INFRA $n not started"; exit 2; }
  end=$(($(date +%s) + 5400)); d=; while [ "$(date +%s)" -lt $end ]; do d=$(echo "for i in \$(seq 50); do [ -f $BASE/runs/$n/done ] && { echo DONE; exit; }; sleep 5; done; echo WAIT" | P 'bash -s' 2>/dev/null); [ "$d" = DONE ] && break; [ "$d" = WAIT ] || sleep 10; done
  [ "$d" = DONE ] || { echo "RUN INFRA $n not done"; exit 2; }
fi
tar -C "$HERE" -cf - feat_common.py reef_judge.py wake_judge.py island_judge.py | P "mkdir -p $BASE/judges && tar -xf - -C $BASE/judges" || { echo "RUN INFRA judges not sent"; exit 2; }
P 'bash -s' <<EOF
cd $BASE; : > runs/$n/VERDICT.txt; for j in ${JUDGE-reef wake island}; do nice python3 -B judges/\${j}_judge.py runs/$n 2>&1 | tail -4 | tee -a runs/$n/VERDICT.txt; done
rm -rf runs/$n/marked; mkdir -p runs/$n/marked; for c in $PICS; do ls runs/$n/shots/*.png | awk -v c=\$c '{ t=\$0; sub(/.*clock/, "", t); sub(/[.]png/, "", t); d=t/10-c; if (d<0) d=-d; if (NR==1 || d<b) { b=d; f=\$0 } } END { print f }' | xargs -I{} cp {} runs/$n/marked/; done; head -1 runs/$n/remote.txt
EOF
mkdir -p "$OUT/$n"; P "cd $BASE/runs/$n && tar -czf - VERDICT.txt remote.txt job/job.env run/*.log out.txt marked" | tar -C "$OUT/$n" -xzf - || { echo "RUN INFRA $n fetch failed (still on the A40)"; exit 2; }
