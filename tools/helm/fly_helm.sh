#!/bin/bash
# fly_helm.sh PKGDIR [MISSION] [MACHINE] - the in-game checks of the helm branch on Windows, for the train (D:\BSP_work\ops\TRAIN.md): from the train's
# player package five hidden flights (tools/helm/variant.py makes each package: [helm] keys + the Lua harness tools/helm/helmtest.lua in user\scripts),
# flown with tools/win4060/fly_any.sh, then judged (tools/helm/judge.py). MISSION default IJN20 (Fiji: islands near the fleets).
#   turns_base   law=0 look=0            the game as it was (before)          -> judge turns: the numbers of the owner's report
#   turns_fix    law=1 look=1            the fix (after)                      -> judge turns must PASS
#   turns_plant  law=1 look=1 plant=1    weak rudder planted                  -> judge turns must FAIL
#   island_base  law=0 look=0 test=island (plan island: the Lua takes up to 10 ships) -> judge island (before)
#   island_fix   law=1 look=1 test=island                                    -> judge island must PASS
# 24.12 (harness branch work): test=turns makes the ships the Lua harness takes (AddUntouchableUnit) count as the player's in helm_law.cpp, as
# test=island does for the island driver; judge turns answers NO DATA (exit 2) when an ordered point never became a ship's goal (HARNESS line).
# Turns play 780 s (480 ended before the 180-deg turn: 20 s + 45 s straight + up to 300 s for 90 deg + 30 s + the 180).
# MACHINE: fly_any --on value (win4060 | lg | lenovo...; default: the first free one). Results: out/helm_flights/<name>.txt + SUMMARY.txt.
set -o pipefail; HERE=$(cd "$(dirname "$0")" && pwd); TREE=$(cd "$HERE/../.." && pwd); G=${G:-C:/BSP/g2d_wt}
PK=${1:?package dir with BSP64}; M=${2:-IJN20}; ON=${3:+--on $3}; V=${HELM_VARIANTS:-D:/BSP_work/helm}; O=$TREE/out/helm_flights; mkdir -p $O $V
fly() {   # name keys plan play judge want
  local n=$1 keys=$2 plan=$3 play=$4 kind=$5 want=$6
  python -B $HERE/variant.py "$PK" "$V/$n" "$keys;stat=1;trace=1" "$plan" > $O/$n.txt || { echo "$n INFRA variant" | tee -a $O/SUMMARY.txt; return; }
  bash $G/tools/win4060/fly_any.sh $ON helm_$n "$V/$n" "$M" "$play" "" $((play + 900)) >> $O/$n.txt 2>&1
  local log=$G/out/w4060/helm_$n/guest64.log eng=$G/out/w4060/helm_$n/engine.log
  [ -f "$log" ] || { echo "$n INFRA no guest64.log" | tee -a $O/SUMMARY.txt; return; }
  # train 1: the Lua harness prints its HT TURN / HELM ISLAND lines into engine.log ('[lua] ...'), the C++ watch into guest64.log: judge both
  cat "$log" $([ -f "$eng" ] && echo "$eng") > $O/$n.log; python -B $HERE/judge.py $kind $O/$n.log >> $O/$n.txt; local rc=$?
  local verdict=$([ $rc = 0 ] && echo PASS || ([ $rc = 1 ] && echo FAIL || echo NODATA))
  echo "$n: judge $kind $verdict (want $want) $(grep -a 'HELM STAT' $log | tail -1 | cut -c1-160)" | tee -a $O/SUMMARY.txt
}
: > $O/SUMMARY.txt
fly turns_base  "law=0;look=0;test=turns"         turns 780 turns any
fly turns_fix   "law=1;look=1;test=turns"         turns 780 turns PASS
fly turns_plant "law=1;look=1;plant=1;test=turns" turns 780 turns FAIL
fly island_base "law=0;look=0;test=island" island 600 island any
fly island_fix  "law=1;look=1;test=island" island 600 island PASS
cat $O/SUMMARY.txt
