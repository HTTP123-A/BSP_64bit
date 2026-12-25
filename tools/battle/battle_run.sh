#!/bin/bash
# battle_run.sh QUEUE - the part of battle_lx.sh that runs ON the A40 (sent by it): flies the lines of QUEUE ("NAME BIN MISSION PLAY SPEED REPEAT [INI..]"),
# at most 3 at once whoever started them (slot locks), and keeps of every flight only its logs in bt/res/NAME. Flights themselves: ah_run.sh, as every flight of the job.
A=/dev/shm/t2home/bsp_ci/agents/aihelm; B=$A/bt; T=$B/tool; Q=$1; SL=${BT_SLOTS:-3}; [ "$SL" -le 3 ] || SL=3
one() { local n=$1 bin=$2 m=$3 play=$4 speed=$5 r=$6; shift 6; local O=$A/runs/$n J=$A/runs/$n/job
  grep -aqs "BT END" $B/res/$n/guest64.log && [ -z "$BT_FRESH" ] && { echo "HAVE $n"; return; }
  [ -d $O ] && [ ! -f $O/done ] && { echo "RUN INFRA $n is still flying (runs/$n without done)"; return; }
  rm -rf $O $B/res/$n; mkdir -p $J/save/user_folders/csidl_5/Battlestations-Pacific; cp $T/ini_set.py $J/
  printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 640 360\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $J/save/user_folders/csidl_5/Battlestations-Pacific/options.txt
  cat > $J/job.env <<EOF
BIN=$bin; MISSION=$m; PLAY=$((play + 400)); SPEED=$speed; LIMIT=$((play * 5 + 900)); TEST_EXTRA="fixed=1"; W=640; H=360
SHOTS="time_frames=200"; INI="helm.stat=1 $*"; TAIL_SCRIPT=scripts/global/smartweapons.lua; STOP_ON="6|lua: BT END"
EOF
  { echo "BT_RUN = $r; BT_PLAY = $play"; cat $T/battle.lua; } > $J/tail.lua
  (cd $O && python3 -I $T/battle_cpu.py $O > /dev/null 2>&1 8>&-) & local c=$!
  (cd $O && exec bash $T/ah_run.sh $n > runner.txt 2>&1 8>&-); touch $O/done; wait $c   # done: also when ah_run was ended from outside, else the meter waits on
  mkdir -p $B/res/$n; cp $O/run/guest64.log $O/cpu.tsv $O/load.tsv $O/out.txt $O/remote.txt $B/res/$n/ 2>/dev/null
  sha256sum $T/battle.lua $A/bin_$bin/bsp_native | sed 's# .*/# #' > $B/res/$n/what.txt; echo "build $bin" >> $B/res/$n/what.txt; rm -rf $O
  echo "$(date +%T) $n $(sed -n 's/^RUN [^ ]* \(rc .* s\) |.*/\1/p' $B/res/$n/remote.txt) | $(grep -a 'lua: BT END' $B/res/$n/guest64.log | tail -1 | sed 's/.*lua: //')$(grep -ahoE 'RUN INFRA.*|STOP: .*|guest fault.*' $B/res/$n/remote.txt $B/res/$n/guest64.log | head -1 | cut -c1-200)"; }
# in the order of the queue: the loop takes a slot (descriptor 8), the flight started next inherits the lock and holds it to its end
while read -r -u 7 l; do [ -n "$l" ] || continue; while :; do for k in $(seq $SL); do exec 8> $B/slot$k; flock -n 8 && break 2; exec 8>&-; done; sleep 3; done
  one $l & exec 8>&-; sleep 2; done 7< $Q; wait; echo "QUEUE DONE"
