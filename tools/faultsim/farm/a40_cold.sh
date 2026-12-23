#!/bin/bash
# a40_cold.sh (faultsim 17.12): list, and with RUN=1 move, the FAULT-SIM lane's own A40 ~/bsp_farm/bspfs run folders that have had no file changed
# for more than 24 h, to the QNAP (big:~/QNAP/Legacy_Stuffs/a40_bsp_farm_<date>/, verified tar, MOVED.txt, MOVES.log) with ~/a40_move.sh.
# Own folders only: gate_<rev> / gatecap_<rev> (the fault-sim gate), fs2xX (judge A/B runs), stale_A/B. Other lanes' folders are never touched.
# DRY by default (lists only). No cron: run by hand at the end of a session (coordinator 17.12).
A40_SSH="${A40_SSH:-$(cat ~/.bsp_a40_alias 2>/dev/null || echo a40)}"; A="ssh -o BatchMode=yes $A40_SSH"; LOG=~/bsp_ci/agents/faultsim/out/a40_cold.log
exec 9> /tmp/a40_cold.lock; flock -n 9 || { echo "another a40_cold.sh runs"; exit 0; }
old=$($A bash -s <<'REMOTE'
cd ~/bsp_farm/bspfs || exit 0
for d in */; do d=${d%/}
  [[ "$d" =~ ^(gate_[0-9a-f]{9}[a-z0-9]*|gatecap_[0-9a-f]{9}|fs2[0-9][A-Z]|stale_[AB])$ ]] || continue
  [ -e "$d/MOVED.txt" ] && continue
  [ -n "$(find "$d" -newermt '-24 hours' -print -quit 2>/dev/null)" ] && continue
  pgrep -f "bspfs/$d([/ ]|\$)" > /dev/null && continue
  echo "$d"
done
REMOTE
)
echo "own fault-sim folders untouched for 24 h: $(echo $old | wc -w)"; echo "$old"
[ "${RUN:-0}" = 1 ] || { echo "(dry: RUN=1 moves them)"; exit 0; }
[ -n "$old" ] || exit 0
echo "$(date '+%F %T') moving: $(echo $old)" >> $LOG
DEST_REL=Legacy_Stuffs/a40_bsp_farm_$(date +%Y%m%d) MOVER="the fault-sim lane (a40_cold.sh)" nice -n 19 bash ~/a40_move.sh $(for d in $old; do echo "bspfs/$d"; done) 2>&1 | tee -a $LOG
