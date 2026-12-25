#!/bin/bash
# lx_feat.sh (copy of lxfeat a40_feat.sh, 24.12: own A40 folder lxfin, the frozen release package t3_5c0514240) - feature flights of a train's Linux package on the A40, headless, driven from the main PC (big is only the ssh jump host).
#   a40_feat.sh pkg                    own frozen copy of the lane package (LXF_LANE, default t3lx/pkg), verified -> $BASE/pkg
#   a40_feat.sh fly NAME JOBDIR        one flight, waits, fetches to $OUT/NAME (logs, shots/), prints the RUN line. Several may run at once.
#   a40_feat.sh fetch NAME | clean NAME | sh   (clean: this lane's run folder only; sh: a script on stdin, run on the A40 in $BASE)
# JOBDIR: job.env (shell: MISSION PLAY [LIMIT SPEED TEST_EXTRA="formation=30" NOTEST=1 GAME_ARGS W H]
#   SHOTS="shot_clock=2" | "shot_every=90" | "burst_clock=24\nburst_secs=4\nburst_every=1"
#   INI="section.key=value ..." (bsp_ultra.ini)  RENDER="fog_skirt=0 ..." ([render] of bsp_user.ini = the Windows v.* keys)  ROPT="k=v,k=v" (BSP_RENDER_OPTIONS)
#   TAIL_SCRIPT=scripts/... (+ tail.lua: appended to the game's own script)  STOP_ON="S|REGEX"  ENVX="K=V ..."), save/ (user overlay), input.txt (G64_INPUT)
# $OUT/NAME: engine.log (with the Lua print lines of guest64.log appended, as on Windows), guest64.log, out.txt, shots/, remote.txt; run/ = the logs untouched
# A flight is detached on the A40: a dropped ssh does not end it, the wait goes on. The fetched run is removed from the A40's RAM.
read -r BIG A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}" && [ -n "$A" ] || { echo "RUN INFRA no out/a40_ssh.txt (jump host, A40 name)"; exit 2; }; A=${A%$'\r'}
BASE=/dev/shm/t2home/bsp_ci/agents/ng2vis; OUT=${LXF_OUT:-D:/BSP_work/ng2_visuals/runs/lx}
HERE=$(cd "$(dirname "$0")" && pwd); LANE=${LXF_LANE:-/dev/shm/t2home/bsp_ci/agents/t3lx/release/t3_5c0514240}; FL=$HERE
S="ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=20"
R() { $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A 'bash -s'"; }                       # script on stdin
P() { $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A '$1'"; }                            # one command, stdin/stdout piped through
okname() { case "$1" in ''|*[!A-Za-z0-9_]*) echo "bad run name '$1'"; exit 2;; esac; }
fetch() { local n=$1; rm -rf "${OUT:?}/$n"; mkdir -p "$OUT/$n"
  P "cd $BASE/runs/$n && tar -cf - --exclude=./save --exclude=./state --exclude=./pkg ." | tar -C "$OUT/$n" -xf - || { echo "RUN INFRA $n fetch failed (still on the A40)"; return 2; }
  cp "$OUT/$n"/run/*.log "$OUT/$n/" 2>/dev/null
  # the Linux player writes Lua's print() into guest64.log ("lua: ..."); Windows has it in engine.log ("[lua] ..."), where the judges look: append it there
  grep -a "\] lua: \|[Ll]ua error\|LUA ERR" "$OUT/$n/guest64.log" 2>/dev/null | sed 's/\] lua: /] [lua] /' >> "$OUT/$n/engine.log"
  [ -f "$OUT/$n/done" ]; }
case ${1:?pkg|fly|fetch|clean|sh} in
pkg) R <<EOF
set -e; mkdir -p $BASE/runs; cd $BASE; [ -e pkg ] && { echo "have pkg"; } || { cp -a $LANE pkg.new && mv pkg.new pkg; }
cd pkg; cat BUILD.txt; echo "id \$(sha256sum MANIFEST.tsv | cut -c1-16) from $LANE"; python3 -B check/bsppkg.py verify . | tail -1; ./bsp.sh --selftest | tail -1
EOF
  ;;
fly) n=${2:?name}; JD=${3:?job dir}; okname "$n"; [ -f "$JD/job.env" ] || { echo "no $JD/job.env"; exit 2; }
  tr -d '\r' < "$JD/job.env" > "$JD/job.env.lf" && mv "$JD/job.env.lf" "$JD/job.env"; cp "$FL/../win4060/flights/ini_set.py" "$HERE/lx_run.sh" "$JD/"
  tar -C "$JD" -cf - . | P "rm -rf $BASE/runs/$n && mkdir -p $BASE/runs/$n/job && tar -xf - -C $BASE/runs/$n/job && echo SENT" | grep -q SENT || { echo "RUN INFRA $n upload failed"; exit 2; }
  echo "cd $BASE/runs/$n && (setsid nohup bash job/lx_run.sh $n > runner.txt 2>&1 < /dev/null &); echo started" | R | grep -q started || { echo "RUN INFRA $n not started"; exit 2; }
  end=$(($(date +%s) + ${LXF_WAIT:-7200})); d=
  while [ "$(date +%s)" -lt $end ]; do d=$(echo "for i in \$(seq 50); do [ -f $BASE/runs/$n/done ] && { echo DONE; exit; }; sleep 5; done; echo WAIT" | R 2>/dev/null); [ "$d" = DONE ] && break; [ "$d" = WAIT ] || sleep 10; done
  [ "$d" = DONE ] || { echo "RUN INFRA $n not done in ${LXF_WAIT:-7200} s"; exit 2; }
  fetch "$n" || exit 2; [ -n "$LXF_KEEP" ] || echo "rm -rf $BASE/runs/$n" | R; cat "$OUT/$n/remote.txt";;
fetch) okname "$2"; fetch "$2"; cat "$OUT/$2/remote.txt";;
clean) okname "$2"; echo "[ -d $BASE/runs/$2 ] && rm -rf $BASE/runs/$2; ls $BASE/runs" | R;;
sh) { echo "cd $BASE"; cat; } | R;;
*) echo "pkg|fly|fetch|clean|sh"; exit 2;;
esac
