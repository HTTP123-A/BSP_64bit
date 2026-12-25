#!/bin/bash
# a40_sweep.sh - check (c) of the helm branch: every mission's ships sail on their own for PLAY seconds, many runs at once on the A40 (Wine/DXVK,
# LOGIC ONLY: never judge pictures or fps from here), and the counters of own/ai/helm_law.cpp ([helm] stat=1: HELM STAT / GROUND / BOWDOWN lines)
# are fetched. Two labels (law=0 look=0 = the game as it was, law=1 look=1 = the fix) on the same package and data give the before / after table
# (tools/helm/sweep.py).
#   bash tools/helm/a40_sweep.sh data                         the game data for the runs: /dev/shm/helm/game = links to the A40's copy + the files that
#                                                              differ from the main PC's out\game (tools/a40/sync_check.py), nothing written to /E
#   bash tools/helm/a40_sweep.sh pkg LABEL PKGDIR "k=v;..."  the package (PKGDIR/BSP64) with [helm] keys set in bin\bsp_ultra.ini -> /dev/shm/helm/pkg_LABEL
#   bash tools/helm/a40_sweep.sh run LABEL MISSIONFILE [PLAY] [SLOTS]   runs every mission of the file (one id a line), SLOTS at once (default 12),
#                                                              PLAY game seconds each (default 600, fixed=1: 0.05 s steps as fast as it goes); waits
#   bash tools/helm/a40_sweep.sh fetch LABEL OUTDIR           the HELM / MISSION / STOP lines of every run -> OUTDIR/<mission>.log
#   bash tools/helm/a40_sweep.sh clean                        removes /dev/shm/helm
# Rules of the A40 (shared server): nice 19, everything in /dev/shm (its /E disk is below 40 GB free: nothing new there), a slot needs a GPU
# with 3 GB free; the A40's own flight lock (a40_fly.sh) is not taken: these runs use their own Wine prefixes and Xvfb displays (:300 + slot; never :99, TRAIN.md 9: Moonlight maps the real display to :99).
set -o pipefail
G=${G:-C:/BSP/g2d_wt}; read JUMP A40 < $G/out/a40_ssh.txt || { echo "INFRA: no out/a40_ssh.txt"; exit 2; }
R() { ssh -o BatchMode=yes $JUMP "ssh -o BatchMode=yes $A40 bash -s"; }   # script on stdin
HERE=$(cd "$(dirname "$0")" && pwd); TREE=$(cd "$HERE/../.." && pwd)
CMD=${1:?data|pkg|run|status|fetch|clean}; shift
case $CMD in
data)
  L=$TREE/out/helm_sync; mkdir -p $L; cd $L || exit 2
  [ -f main_manifest.tsv.cache ] || cp $G/out/a40_sync/main_manifest.tsv.cache . 2>/dev/null
  python -B $G/out/lenovo_sync/manifest.py C:/BSP/BSP_Source/out/game main_manifest.tsv | tail -1
  { cat $G/tools/a40/sync_check.py; } | ssh -o BatchMode=yes $JUMP "ssh -o BatchMode=yes $A40 'mkdir -p /dev/shm/helm && cat > /dev/shm/helm/sync_check.py'" || exit 2
  ssh -o BatchMode=yes $JUMP "ssh -o BatchMode=yes $A40 'cat > /dev/shm/helm/main_manifest.tsv'" < main_manifest.tsv || exit 2
  echo 'cd /dev/shm/helm && nice -n19 python3 -I sync_check.py check ~/bsp_farm/bspgame/game main_manifest.tsv changed.txt movies/ && cat changed.txt' | R > changed_all.txt
  head -1 changed_all.txt; tail -n +2 changed_all.txt > changed.txt
  (cd C:/BSP/BSP_Source/out/game && /c/Windows/System32/tar.exe -cf - -T $(cygpath -w $L/changed.txt)) | ssh -o BatchMode=yes $JUMP "ssh -o BatchMode=yes $A40 'cat > /dev/shm/helm/changed.tar'" || exit 2
  R <<'EOF'
set -e; cd /dev/shm/helm; rm -rf game x; mkdir x; tar -xf changed.tar -C x; rm changed.tar
cp -as ~/bsp_farm/bspgame/game game                                   # links to the A40's copy (read only for the game)
nice -n19 python3 -I sync_check.py place game x > /dev/null            # the differing files replace their links (case of the A40's names kept)
rm -rf x; nice -n19 python3 -I sync_check.py check game main_manifest.tsv left.txt movies/ | head -1; echo "DATA ready: $(du -sh --apparent-size game | cut -f1) (links)"
EOF
  ;;
pkg)
  LABEL=${1:?label}; PK=${2:?package dir}; KEYS=${3:-}
  [ -f "$PK/BSP64/Battlestations Pacific x64.exe" ] || { echo "INFRA: no BSP64 in $PK"; exit 2; }
  T=$TREE/out/helm_pkg_$LABEL; rm -rf $T; mkdir -p $T; cp -r "$PK/BSP64" $T/ || exit 2
  python -B - "$T/BSP64/bin/bsp_ultra.ini" "$KEYS" <<'PY'
import sys
p, keys = sys.argv[1], [k for k in sys.argv[2].split(';') if '=' in k]
lines = open(p, encoding='utf-8', errors='replace').read().replace('\r\n', '\n').split('\n')
out, inside, seen = [], False, set()
for l in lines:
    s = l.strip()
    if s.startswith('['):
        if inside: out += ['%s=%s' % kv for kv in (k.split('=', 1) for k in keys) if kv[0] not in seen]
        inside = s.lower() == '[helm]'
    elif inside and '=' in s and not s.startswith(';'):
        k = s.split('=', 1)[0].strip()
        for kv in keys:
            if kv.split('=', 1)[0] == k: l = kv; seen.add(k)
    out.append(l)
if not any(l.strip().lower() == '[helm]' for l in lines): out += ['[helm]'] + keys
open(p, 'w', encoding='utf-8', newline='\r\n').write('\n'.join(out))
print('helm keys:', [l for l in out if l.split('=', 1)[0] in {k.split('=', 1)[0] for k in keys}])
PY
  bash $TREE/tools/win4060/build_testdll.sh > /dev/null && cp $TREE/out/testdll/bsp_test.dll $T/ || exit 2
  (cd $T && /c/Windows/System32/tar.exe -cf - BSP64 bsp_test.dll) | ssh -o BatchMode=yes $JUMP "ssh -o BatchMode=yes $A40 'rm -rf /dev/shm/helm/pkg_$LABEL && mkdir -p /dev/shm/helm/pkg_$LABEL && tar -xf - -C /dev/shm/helm/pkg_$LABEL && echo SHIPPED $LABEL'" || exit 2
  rm -rf $T
  ;;
run)
  LABEL=${1:?label}; MF=${2:?mission file}; PLAY=${3:-600}; SLOTS=${4:-12}
  ssh -o BatchMode=yes $JUMP "ssh -o BatchMode=yes $A40 'mkdir -p /dev/shm/helm/res_$LABEL && cat > /dev/shm/helm/res_$LABEL/queue.txt'" < <(tr -d '\r' < $MF | grep .) || exit 2
  { echo "LABEL=$LABEL; PLAY=$PLAY; SLOTS=$SLOTS"; cat <<'EOF2'
H=/dev/shm/helm; Q=$H/res_$LABEL; cd $H || exit 2; [ -d game ] || { echo "INFRA: run 'data' first"; exit 2; }; [ -d pkg_$LABEL/BSP64 ] || { echo "INFRA: no pkg_$LABEL"; exit 2; }
F=$HOME/bsp_farm; export PATH=$F/wine11/wine-11.0-amd64/bin:$PATH WINEDEBUG=-all DXVK_HUD=0 WINEDLLOVERRIDES="d3dcompiler_47=n;d3d11,dxgi,d3d10core=n,b;winemenubuilder.exe=d;mscoree,mshtml="
mkdir -p $H/tools && cp $F/bspgame/tools/probe.exe $H/tools/ || { echo "INFRA: no probe.exe"; exit 2; }   # presses Enter at the profile picker and the title (as a40_fly.sh)
mapfile -t GPUS < <(nvidia-smi --query-gpu=pci.bus_id,memory.free --format=csv,noheader,nounits | tr -d ',' | awk '$2 >= 3000 {print $1}')
[ ${#GPUS[@]} -gt 0 ] || { echo "INFRA: no GPU with 3 GB free"; exit 2; }
slot() {   # one slot: its own copy of the package, Wine prefix and display; takes the next mission of the queue until it is empty
  local k=$1 S=$H/slot$1; rm -rf $S; mkdir -p $S; cp -a $H/pkg_$LABEL/BSP64 $S/BSP64; cp -a $F/bspgame/prefix $S/prefix
  export WINEPREFIX=$S/prefix DISPLAY=:$((300 + k)); mkdir -p $WINEPREFIX/dosdevices; ln -sfn $H $WINEPREFIX/dosdevices/g:; ln -sfn $S $WINEPREFIX/dosdevices/s:
  local bus=${GPUS[$((k % ${#GPUS[@]}))]}; local b4=$(echo $bus | sed 's/^0000//; s/^\(....\):\(..\):\(..\)\.\(.\)$/\1_\2_\3_\4/' | tr 'A-F' 'a-f')
  export DRI_PRIME=pci-$b4 MESA_VK_DEVICE_SELECT_FORCE_DEFAULT_DEVICE=1
  pgrep -f "Xvfb :$((300 + k)) " > /dev/null || { nohup nice -n19 Xvfb :$((300 + k)) -screen 0 1280x720x24 -nolisten tcp > $S/xvfb.log 2>&1 & sleep 2; }
  local P=$S/BSP64; [ -f $P/boot.ini.base ] || cp $P/boot.ini $P/boot.ini.base
  { sed 's/\r$//; s/^game=.*/game=G:\\game/; s/^sound=.*/sound=0/; s/^films=.*/films=0/' $P/boot.ini.base; echo; echo box=0; } | sed 's/$/\r/' > $P/boot.ini
  mkdir -p $P/bin/test; cp $H/pkg_$LABEL/bsp_test.dll $P/bin/test/
  while :; do
    local m; m=$(flock $Q/queue.lock sh -c "head -1 $Q/queue.txt; sed -i 1d $Q/queue.txt")
    [ -n "$m" ] || break
    printf 'enabled=1\r\nmission=%s\r\nplay=%s\r\nend=1\r\nfixed=1\r\n' "$m" "$PLAY" > $P/bin/test/test.ini
    rm -rf $P/logs; mkdir -p $P/logs/boot
    local t0=$(date +%s)
    mkdir -p $S/out; timeout -k 30 $((PLAY * 3 + 600)) nice -n19 wine 'G:\tools\probe.exe' "S:\\BSP64\\Battlestations Pacific x64.exe" "S:\\out" \
      "until:screen open:300" "key:13" "until:signed in as:300" "key:13" "until:MISSION start:900" "until:MISSION RESULT:$((PLAY * 3 + 300))" > $S/wine_$m.txt 2>&1; local rc=$?
    wineserver -k 2>/dev/null; sleep 1
    cp $P/logs/guest64.log $Q/$m.log 2>/dev/null || echo "no guest64.log (rc $rc)" > $Q/$m.log
    echo "$(date +%T) slot $k $m rc $rc $(( $(date +%s) - t0 )) s" >> $Q/done.txt
  done
  rm -rf $S/prefix $S/BSP64; pkill -u $(id -u) -f "Xvfb :$((300 + k)) "
}
for k in $(seq 0 $((SLOTS - 1))); do ( slot $k ) > $Q/slot$k.out 2>&1 & sleep 3; done
echo "$(date +%T) $SLOTS slots started for $LABEL ($(wc -l < $Q/queue.txt) missions, $PLAY s each)"
wait; echo "$(date +%T) $LABEL done: $(wc -l < $Q/done.txt) runs"
EOF2
  } | ssh -o BatchMode=yes $JUMP "ssh -o BatchMode=yes $A40 'cat > /dev/shm/helm/res_$LABEL/run.sh && cd /dev/shm/helm/res_$LABEL && rm -f done.txt && touch done.txt && (setsid nohup bash run.sh > run.out 2>&1 < /dev/null &) && sleep 5 && cat run.out'"
  ;;
status)
  LABEL=${1:?label}
  { echo "Q=/dev/shm/helm/res_$LABEL"; cat <<'EOS'
echo "$(wc -l < $Q/done.txt) done, $(wc -l < $Q/queue.txt) queued"; tail -3 $Q/done.txt; tail -2 $Q/run.out; uptime
EOS
  } | R ;;
fetch)
  LABEL=${1:?label}; OUT=${2:?outdir}; mkdir -p $OUT
  echo "cd /dev/shm/helm/res_$LABEL && for f in *.log; do grep -a 'HELM \|MISSION\|STOP\|guest fault\|helm:' \$f > /dev/shm/helm/f_\$f; done; cd /dev/shm/helm && tar -cf - f_*.log res_$LABEL/done.txt && rm -f f_*.log" | R | tar -xf - -C $OUT || exit 2
  (cd $OUT && for f in f_*.log; do mv "$f" "${f#f_}"; done); echo "fetched $(ls $OUT/*.log | wc -l) logs to $OUT"
  ;;
clean) echo 'pkill -u $(id -u) -f "Xvfb :3[0-9][0-9] " ; rm -rf /dev/shm/helm; echo cleaned' | R ;;
*) echo "data|pkg|run|fetch|clean"; exit 2;;
esac
