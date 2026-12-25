#!/bin/bash
# msl_lx.sh - the MSLX flights (BSM03 as the Perry) on the A40 from the main PC, headless; big is only the ssh jump host. At most 3 at once, nice 19.
#   msl_lx.sh pkg NAME AGENTPKG       own frozen copy of a lane package on the A40 (e.g. pkg_old t4lx/pkg13e = L20.13e; pkg_new <lane>/pkg), verified
#   msl_lx.sh sync                    the judge -> A40 (after every change)
#   msl_lx.sh fly NAME PKG orders|crew|arm|armh|deck [section.key=value ..]     one flight, waits, judges there, fetches VERDICT, logs and marked pictures to $OUT/NAME
#   msl_lx.sh fetch NAME              the results of a finished run once more (each try 120 s at most)
#   msl_lx.sh clean NAME              removes that run on the A40
HERE=$(cd "$(dirname "$0")" && pwd); OUT=${MSL_OUT:-D:/BSP_work/ng2_missiles/flight/runs}; BASE=${MSL_BASE:-/dev/shm/ng2msl}   # MSL_BASE: the one folder of this job on the A40 (RAM), removed at the end
LAYER=${MSL_LAYER:-D:/BSP_work/ng2_missiles/launcher/layer}   # private data layer of the Perry's arm (arm_data.py + models), never in git; MSL_NO_LAYER=1: without it
read -r BIG A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}" && [ -n "$A" ] || { echo "RUN INFRA no a40_ssh.txt"; exit 2; }; A=${A%$'\r'}; S="ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=20"
R() { tr -d '\r' | $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A 'bash -s'"; }
P() { $S $BIG "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A '$1'"; }
okname() { case "$1" in ''|*[!A-Za-z0-9_]*) echo "bad name '$1'"; exit 2;; esac; }
bring() { # the results of run $1, in pieces of 400 KB: one long transfer over the jump host stopped for good on 25.12
  local w="$OUT/$1.part" z k i; mkdir -p "$w"; z=$(echo "stat -c %s $BASE/runs/$1/home.tgz; md5sum < $BASE/runs/$1/home.tgz | cut -c1-32" | R | tr '\n' ' '); set -- "$1" $z; [ -n "$3" ] || { echo "RUN INFRA $1 no results on the A40"; return 2; }
  for ((k = 0; k * 400000 < $2; k++)); do for i in 1 2 3; do echo "tail -c +$((k * 400000 + 1)) $BASE/runs/$1/home.tgz | head -c 400000 | base64" | timeout -k 3 60 bash "$HERE/a40.sh" | base64 -d > "$w/$(printf %04d $k)" 2>/dev/null
    [ "$(stat -c %s "$w/$(printf %04d $k)")" = $(( $2 - k * 400000 < 400000 ? $2 - k * 400000 : 400000 )) ] && break; done; done
  [ "$(cat "$w"/* | md5sum | cut -c1-32)" = "$3" ] || { echo "RUN INFRA $1 fetch incomplete: msl_lx.sh fetch $1"; rm -rf "${w:?}"; return 2; }
  rm -rf "${OUT:?}/$1"; mkdir -p "$OUT/$1"; cat "$w"/* | tar -C "$OUT/$1" -xzf -; rm -rf "${w:?}"
}
main() {   # one function, called on the last line: bash has read all of it before a flight, so saving this file meanwhile breaks nothing
case ${1:?pkg|sync|fly|fetch|clean} in
pkg) okname "$2"; echo "cd $BASE 2>/dev/null || mkdir -p $BASE && cd $BASE; export HOME=/dev/shm/t2home; rm -rf $2.new; cp -a $3 $2.new && rm -rf $2 && mv $2.new $2; cd $2 && python3 -B check/bsppkg.py verify . | tail -1; ./bsp.sh --selftest 2>&1 | tail -1; head -1 BUILD.txt" | R;;
sync) tar -C "$HERE" -cf - msl_judge.py ground.py | P "mkdir -p $BASE/judge $BASE/runs && tar -xf - -C $BASE/judge && ls $BASE/judge";;
fly) n=$2; okname "$n"; okname "$3"; SC=$4; grep -qE "^	$SC = \{|^MSLX_STEPS\.$SC = \{" "$HERE/msl_tail.lua" || { echo "RUN INFRA $n: msl_tail.lua has no scene '$SC' (the flight would measure nothing)"; exit 2; }; PK=$3; shift 4; J=$(mktemp -d); T=${MSL_T:-315}; SH='shot_clock=5'; [ "$SC" = arm ] && { T=185; SH='shot_clock=1'; }; [ "$SC" = armh ] && { T=235; SH='shot_clock=1'; }; [ "$SC" = deck ] && { T=65; SH='shot_clock=1'; }
  printf 'BASE='"$BASE"'; SCN=%s; PLAY=%s; PKG=%s; INI="%s"; SHOTS="%s"\n' "$SC" "${MSL_PLAY:-$T}" "$PK" "$*" "$SH" > "$J/job.env"; [ -n "$MSL_GAME" ] && echo "GAME=$MSL_GAME" >> "$J/job.env"
  { echo "MSLX_SCN = \"$SC\""; cat "$HERE/msl_tail.lua"; } | tr -d '\r' > "$J/tail.lua"; IS=$HERE/ini_set.py; [ -f "$IS" ] || IS=$HERE/../../win4060/flights/ini_set.py; [ -f "$IS" ] || IS=C:/BSP/w/missiles/tools/win4060/flights/ini_set.py
  for f in "$HERE/msl_scene.py" "$HERE/msl_keys.py" "$HERE/msl_input.txt" "$HERE/msl_input_armh.txt" "$HERE/msl_run.sh" "$IS"; do tr -d '\r' < "$f" > "$J/$(basename "$f")"; done
  mkdir "$J/layer"; [ -n "$MSL_NO_LAYER" ] || { [ -f "$LAYER/arm_data.py" ] || { echo "RUN INFRA no layer $LAYER"; exit 2; }; cp -r "$LAYER/." "$J/layer/"; }; tar -C "$J" -cf - . | P "rm -rf $BASE/runs/$n && mkdir -p $BASE/runs/$n/job && tar -xf - -C $BASE/runs/$n/job && echo SENT" | grep -q SENT || { echo "RUN INFRA $n upload"; exit 2; }; rm -rf "$J"
  echo "cd $BASE/runs/$n && (setsid nohup bash job/msl_run.sh $n $BASE > runner.txt 2>&1 < /dev/null &); echo started" | R | grep -q started || { echo "RUN INFRA $n not started"; exit 2; }
  end=$(($(date +%s) + ${MSL_WAIT:-1500})); d=
  while [ "$(date +%s)" -lt $end ]; do d=$(echo "for i in \$(seq 45); do [ -f $BASE/runs/$n/done ] && { echo DONE; exit; }; sleep 2; done; echo WAIT" | R 2>/dev/null); [ "$d" = DONE ] && break; [ "$d" = WAIT ] || sleep 5; done
  [ "$d" = DONE ] || { echo "RUN INFRA $n not done in time (still on the A40)"; exit 2; }
  echo "cd $BASE/runs/$n; mkdir -p pic; MSL_PICS='$MSL_PICS' python3 - <<'P'
import glob, os, re
from PIL import Image
want = os.environ['MSL_PICS'].split(); F = sorted(glob.glob('shots/*.png'), key=lambda f: int(re.search(r'frame_(\\d+)', f)[1]))
for i, f in enumerate(F):
    c = re.search(r'clock(\\d+)', f)
    if (c and c[1] in want) if want else i % (5 if '$SC' == 'deck' else 6) == (4 if '$SC' == 'deck' else 2): Image.open(f).convert('RGB').save('pic/' + os.path.basename(f)[:-3] + 'jpg', quality=88)
P
tar -czf home.tgz VERDICT.txt remote.txt runner.txt out.txt run/guest64.log run/engine.log pic 2>/dev/null; ls -la home.tgz" | R > /dev/null
  bring "$n"; cat "$OUT/$n/remote.txt" "$OUT/$n/VERDICT.txt";;
fetch) n=$2; okname "$n"; bring "$n" && cat "$OUT/$n/remote.txt" "$OUT/$n/VERDICT.txt";;
clean) okname "$2"; echo "rm -rf $BASE/runs/$2; ls $BASE/runs" | R;;
esac
}
main "$@"; exit $?
