# K3 gate (step10_fast.md lane A, round 3) on the Lenovo: train G26 = B10.17 = B10.16 + K3 batch 1 (packed by k3/pack_g26.py). TEST ONLY, never on the main PC.
#   cd "C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain"; bash ../k2b_wt/k3/k3_gate.sh > obj/k3g.out 2>&1
#   batch 2: K3_TRAIN=G30 K3_PREFIX=k3g2 bash ../k2b_wt/k3/k3_gate.sh > obj/k3g2.out 2>&1
# Stages as K2 (k2/k2_gate.sh): plain, Truk, cam BSM03 + IJN12, menu tour, 10 min menu idle (box=0, msaa=1).
# Every stage copies the package fresh (--copy / BCOPY=1 per flight): another lane's flight between stages cannot leave its package under ours (06:18 G30 idle ran on G20).
# Pass = every stage as in K2, "K3: ... 0 bypass" in every guest64.log, 0 K2_DEAD_CALL, no STOP. "way out wrong" of the menu tour is known (not a fail).
cd "C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain"; say() { echo "$(date +%T) $*"; }
T=${K3_TRAIN:-G26}; O=${K3_PREFIX:-k3g}; [ -d obj/trains/$T/BSP64 ] || { say "K3 STOP: no package obj/trains/$T/BSP64"; echo "K3 GATE FINISHED $(date +%T)"; exit 1; }
(cd obj/trains/$T/freeze && sha256sum -c --quiet SHA256.txt) || { say "K3 STOP: freeze checksums"; echo "K3 GATE FINISHED $(date +%T)"; exit 1; }
say "package $(md5sum obj/trains/$T/BSP64/bin/boot.exe)"
S='w:4 front until:XUserGetSigninState:90 w:4 key:13 w:7'
M='key:13 w:3 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:30 shot:loaded w:10 key:13 w:5'
P=''; for k in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15; do P="$P w:20 key:13"; done
TOUR_ON=Lap python -B autotrain/tour.py $T ${T}_plain --copy "box=0;msaa=1" $S $M shot:in $P shot:late key:27 w:3 shot:esc altf4 w:3 key:37 key:13 w:14 > obj/${O}_plain.out 2>&1
say PLAIN $(grep -a "exit code" obj/tour/${T}_plain/probe.txt | tail -1)
BCOPY=1 python -B obj/battle.py $T again ${T}_t00 > obj/${O}_truk.out 2>&1; say TRUK $(grep -a "^${T}_" obj/${O}_truk.out | cut -f1-4 | tr '\t' ' ')
{ BCOPY=1 python -B obj/battle.py $T again ${T}_c00; BCOPY=1 python -B obj/battle.py $T again ${T}_c01; } > obj/${O}_cam.out 2>&1; say CAM $(grep -a "^${T}_c" obj/${O}_cam.out | cut -f1-4 | tr '\t\n' ' ;')
BCOPY=1 python -B obj/battle.py $T again ${T}_m00 > obj/${O}_menu.out 2>&1; say MENU $(grep -a "^${T}_m" obj/${O}_menu.out | cut -f1-4 | tr '\t\n' ' ;')
I=''; for k in 1 2 3 4 5 6 7 8 9 10; do I="$I w:60 shot:idle$k"; done
TOUR_ON=Lap python -B autotrain/tour.py $T ${T}_idle --copy "box=0;msaa=1" $S $I altf4 w:3 key:37 key:13 w:14 > obj/${O}_idle.out 2>&1
say IDLE $(grep -a "exit code" obj/tour/${T}_idle/probe.txt | tail -1)
# verdict
for d in obj/tour/${T}_*; do
  l=$d/guest64.log; [ -f $l ] || { say "VERDICT $(basename $d): no guest64.log"; continue; }
  k3=$(grep -a "K3: " $l | tail -1 | cut -c1-200); dead=$(grep -ac "K2_DEAD_CALL" $l); stop=$(grep -a "STOP" $l | head -1 | cut -c1-200); byp=$(grep -ac "K3_BYPASS" $l)
  say "VERDICT $(basename $d): [$k3] K3_BYPASS=$byp K2_DEAD_CALL=$dead STOP=[${stop}]"
done
grep -aho "K3_BYPASS [0-9A-F]\{8\}" obj/tour/${T}_*/guest64.log 2>/dev/null | sort | uniq -c > obj/${O}_bypass.txt
for d in obj/tour/${T}_*; do grep -aho "K2_DEAD_CALL [0-9A-F]\{8\}" $d/guest64.log 2>/dev/null | sed "s#\$# $(basename $d)#"; done | sort -u > obj/${O}_dead_calls.txt
say "BYPASS addresses $(wc -l < obj/${O}_bypass.txt) (obj/${O}_bypass.txt), DEAD_CALLS $(wc -l < obj/${O}_dead_calls.txt)"
say K3 DONE
echo "K3 GATE FINISHED $(date +%T)"
