#!/bin/bash
# mslvis_lx.sh - the MSLVIS flights (mslvis_tail.lua: every missile type from its launchers) on the A40, driven from the main PC, headless. big is only the ssh
# jump host. At most 2 at once, nice 19. Nothing is compiled or flown here. After msl_lx.sh of ng2_missiles and a40_feat.sh of train 5.
#   mslvis_lx.sh pkg NAME AGENTPKG    own frozen copy of a package on the A40, verified (pkg_old t5fly/pkg = the code before this branch; pkg_new mslvis_l/pkg)
#   mslvis_lx.sh fly NAME PKG each|eight|twenty|probe [section.key=value ..]     one flight, waits, measures and judges there, fetches to $OUT/NAME
#        LAYER=<dir>    a data layer (an overlay folder: scripts/ particles/ ..) read before the game data, e.g. LAYER=D:/BSP_work/mslvis/layer/overlay
#        ROPT="upscaler=fsr2"   renderer options   MSLVIS_HOUR=0   the hour for the lookouts only: the picture of BSM03 stays day (flown 25.12), and ships then hold their fire   MSLVIS_ONLY=harpoon,kh55   those jobs of each
#        MSLVIS_PLAY=600  seconds of the mission    SHOTS="burst_clock=5\nburst_secs=99999\nburst_every=30"  pictures
#   mslvis_lx.sh judge NAME           the measurement and the judge of a finished run once more, with the files of this folder (the pictures must still be there)
#   mslvis_lx.sh fetch NAME [CLOCK ..]   results once more; with clocks (tenths of a second, as in the picture names) also those whole pictures, as jpg
#   mslvis_lx.sh clean NAME           removes that run on the A40
HERE=$(cd "$(dirname "$0")" && pwd); OUT=${MSLVIS_OUT:-D:/BSP_work/mslvis/runs}; BASE=/dev/shm/t2home/bsp_ci/agents/mslvis
read -r BIG A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}" && [ -n "$A" ] || { echo "RUN INFRA no a40_ssh.txt"; exit 2; }; A=${A%$'\r'}; S="ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=20"
G='[ "$(nproc)" = 112 ] || { echo "NOT THE A40: $(hostname)"; exit 9; }'
R() { { echo "$G"; tr -d '\r'; } | $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A 'bash -s'"; }
P() { $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A '$1'"; }
okname() { case "$1" in ''|*[!A-Za-z0-9_]*) echo "bad name '$1'"; exit 2;; esac; }
bring() { # results of run $1, in pieces of 400 KB (one long transfer over the jump host stopped for good on 25.12)
  local n=$1 w="$OUT/$1.part" z k i t; rm -rf "${w:?}"; mkdir -p "$w"; z=$(echo "stat -c %s $BASE/runs/$n/home.tgz; md5sum < $BASE/runs/$n/home.tgz | cut -c1-32" | R | tr '\n' ' '); set -- $z; [ -n "$2" ] || { echo "RUN INFRA $n no results on the A40"; return 2; }
  for ((k = 0; k * 400000 < $1; k++)); do t="$w/$(printf %04d $k)"; for i in 1 2 3; do echo "tail -c +$((k * 400000 + 1)) $BASE/runs/$n/home.tgz | head -c 400000 | base64" | R 2>/dev/null | base64 -d > "$t" 2>/dev/null
    [ "$(stat -c %s "$t")" = $(( $1 - k * 400000 < 400000 ? $1 - k * 400000 : 400000 )) ] && break; done; done
  [ "$(cat "$w"/* | md5sum | cut -c1-32)" = "$2" ] || { echo "RUN INFRA $n fetch incomplete: mslvis_lx.sh fetch $n"; rm -rf "${w:?}"; return 2; }
  rm -rf "${OUT:?}/$n"; mkdir -p "$OUT/$n"; cat "$w"/* | tar -C "$OUT/$n" -xzf -; rm -rf "${w:?}"
}
packed() { echo "cd $BASE/runs/$1 && tar -czf home.tgz \$(ls -d VERDICT.txt PIX.txt pix.tsv remote.txt runner.txt out.txt d3d9.txt run/guest64.log run/engine.log pic 2>/dev/null) && ls -la home.tgz | cut -c20-60" | R; }
show() { cat "$OUT/$1/remote.txt"; tail -n 60 "$OUT/$1/VERDICT.txt" 2>/dev/null; }
case ${1:?pkg|fly|judge|fetch|clean} in
pkg) okname "$2"; echo "mkdir -p $BASE/runs && cd $BASE || exit 1; df -h /dev/shm | tail -1; export HOME=/dev/shm/t2home; [ -e $2 ] && { echo 'have $2: clean it by name first'; exit 1; }; cp -a ../$3 $2 && cd $2 && python3 -B check/bsppkg.py verify . | tail -1; XDG_DATA_HOME=$BASE/state ./bsp.sh --selftest 2>&1 | tail -1; head -1 BUILD.txt; du -sh ." | R;;
fly) n=$2; okname "$n"; okname "$3"; SC=$4; PK=$3; shift 4; J=$(mktemp -d); case "$SC" in each) T=950;; probe) T=170;; eight|twenty) T=110;; *) echo "each|eight|twenty|probe"; exit 2;; esac
  printf 'SCN=%s; PLAY=%s; PKG=%s; INI="%s"; SHOTS="%s"; ROPT="%s"; LAYER="%s"\n' "$SC" "${MSLVIS_PLAY:-$T}" "$PK" "$*" "${SHOTS:-burst_clock=5\\nburst_secs=99999\\nburst_every=30}" "$ROPT" "$LAYER" > "$J/job.env"; [ -n "$MSLVIS_GAME" ] && echo "GAME=$MSLVIS_GAME" >> "$J/job.env"
  { echo "MSLVIS_SCN = \"$SC\""; [ -n "$MSLVIS_HOUR" ] && echo "MSLVIS_HOUR = $MSLVIS_HOUR"; [ -n "$MSLVIS_ONLY" ] && echo "MSLVIS_ONLY = \"$MSLVIS_ONLY\""; cat "$HERE/mslvis_tail.lua"; } | tr -d '\r' > "$J/tail.lua"
  for f in mslvis_keys.py mslvis_input.txt mslvis_run.sh mslvis_pix.py mslvis_judge.py ../../win4060/flights/ini_set.py; do [ -f "$HERE/$f" ] && tr -d '\r' < "$HERE/$f" > "$J/$(basename "$f")"; done
  [ -z "$LAYER" ] || { [ -d "$LAYER" ] || { echo "no layer $LAYER"; exit 2; }; mkdir -p "$J/save"; cp -r "$LAYER/." "$J/save/"; rm -f "$J/save/OVERLAY_SHA.txt"; }
  tar -C "$J" -czf - . | P "rm -rf $BASE/runs/$n && mkdir -p $BASE/runs/$n/job && tar -xzf - -C $BASE/runs/$n/job && echo SENT" | grep -q SENT || { echo "RUN INFRA $n upload"; exit 2; }; rm -rf "${J:?}"
  echo "cd $BASE/runs/$n && (setsid nohup bash job/mslvis_run.sh $n > runner.txt 2>&1 < /dev/null &); echo started" | R | grep -q started || { echo "RUN INFRA $n not started"; exit 2; }
  end=$(($(date +%s) + ${MSLVIS_WAIT:-3000})); d=
  while [ "$(date +%s)" -lt $end ]; do d=$(echo "for i in \$(seq 45); do [ -f $BASE/runs/$n/done ] && { echo DONE; exit; }; sleep 2; done; echo WAIT" | R 2>/dev/null); [ "$d" = DONE ] && break; [ "$d" = WAIT ] || sleep 5; done
  [ "$d" = DONE ] || { echo "RUN INFRA $n not done in time (still on the A40)"; exit 2; }
  packed "$n"; bring "$n" && show "$n";;
judge) n=$2; okname "$n"; tar -C "$HERE" -cf - mslvis_pix.py mslvis_judge.py | P "tar -xf - -C $BASE/runs/$n/job"
  echo "cd $BASE/runs/$n && rm -rf pic; nice -n 19 python3 -B job/mslvis_pix.py . > PIX.txt 2>&1; echo \"pix exit \$?\" >> PIX.txt; . job/job.env; python3 -B job/mslvis_judge.py . --expect \$SCN > VERDICT.txt 2>&1; echo \"judge exit \$?\" >> VERDICT.txt" | R; packed "$n"; bring "$n" && show "$n";;
fetch) n=$2; okname "$n"; shift 2; [ $# = 0 ] || echo "cd $BASE/runs/$n && mkdir -p pic && python3 - $* <<'P'
import glob, os, sys
from PIL import Image
for c in sys.argv[1:]:
    for f in glob.glob('shots/*_clock%s.png' % c): Image.open(f).convert('RGB').save('pic/full_' + os.path.basename(f)[:-3] + 'jpg', quality=90)
P" | R; packed "$n"; bring "$n" && cat "$OUT/$n/remote.txt";;
clean) okname "$2"; echo "rm -rf $BASE/runs/$2; ls $BASE/runs" | R;;
esac
