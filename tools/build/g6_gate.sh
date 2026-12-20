# g6_gate.sh - Lenovo gate of a player.py package (G6: one exe, static renderer). TEST ONLY, on the Lenovo through autotrain's tour.py / battle.py.
#   bash tools/build/g6_gate.sh TRAIN PACKAGE_DIR FREEZE_DIR > OUT 2>&1      e.g.  B18g6 out/package/B10.18 out/player/freeze
# The package is copied as autotrain/obj/trains/TRAIN (a new train name; nothing of an existing train is changed). Stages as lane A's k3_gate.sh:
# plain, Truk, cam BSM03 + IJN12, menu tour, 10 min menu idle (box=0, msaa=1); + LOSE: device loss at frame N (lose_frame=, G6.3 r4_reset).
# Pass = every stage as in K3 ("way out wrong" of the menu tour is the tour script, accepted), 0 K2_DEAD_CALL, no STOP, and LOSE:
# "graphics device is gone" -> "new renderer 1: works", frames counted after it, no "cannot be reset", no bsp_r4_again copy.
set -u
G=$(cd "$(dirname "$0")/../.." && pwd); T=$1; PK=$(cd "$G" && cd "$2" && pwd) && FZ=$(cd "$G" && cd "$3" && pwd) || { echo "G6 STOP: no package $2 or freeze $3 (paths relative to the repository root)"; exit 1; }
[ -f "$PK/BSP64/Battlestations Pacific x64.exe" ] && [ -f "$FZ/boot.exe" ] || { echo "G6 STOP: $PK/BSP64 has no root exe or $FZ no boot.exe"; exit 1; }
 LOSE=${LOSE_FRAME:-3000}; ST=" ${STAGES:-plain lose truk cam menu idle} "   # STAGES="plain lose": a rerun of some stages only
cd "${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/autotrain"; say() { echo "$(date +%T) $*"; }
D=obj/trains/$T
[ -e $D ] && { say "G6 STOP: $D exists already (pick a new train name)"; echo "G6 GATE FINISHED $(date +%T)"; exit 1; }
mkdir -p $D/freeze && cp -r "$PK/BSP64" $D/BSP64 && for n in boot.exe boot.pdb boot.map bsp_guest.exe bsp_r4.dll bink64.dll; do cp "$FZ/$n" $D/freeze/; done
cp "$PK/BSP64/bin/clean/replace.ini" $D/freeze/replace.ini
(cd $D/freeze && sha256sum boot.exe boot.pdb bsp_guest.exe bsp_r4.dll replace.ini > SHA256.txt)
say "package $T: $(md5sum "$D/BSP64/Battlestations Pacific x64.exe" | cut -c1-32) (root exe), bin: $(ls $D/BSP64/bin | tr '\n' ' ')"
# wait until the Lenovo runs no game, probe or tour task (another lane's flight may still be on it even when its script stopped)
idle() { while :; do b=$(timeout 90 python -B -c "import sys; sys.path.insert(0,'autotrain'); import remote; m=remote.machine('Lap'); print(m.ps(\"@(Get-Process | ? { \$_.Name -match '^(bsp|battlestations|boot|replay|probe)' }).Count + @(Get-ScheduledTask -TaskName BSPAUTOTOUR -EA 0 | ? State -eq Running).Count\").strip())" 2>/dev/null); [ "$b" = "0" ] && return; say "Lenovo busy ($b), waiting"; sleep 120; done; }
S='w:4 front until:XUserGetSigninState:90 w:4 key:13 w:7'
M='key:13 w:3 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:30 shot:loaded w:10 key:13 w:5'
P=''; for k in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15; do P="$P w:20 key:13"; done
E='key:27 w:3 shot:esc altf4 w:3 key:37 key:13 w:14'
case "$ST" in *" plain "*) idle; TOUR_ON=Lap python -B autotrain/tour.py $T ${T}_plain --copy "box=0;msaa=1" $S $M shot:in $P shot:late $E > obj/g6g_plain.out 2>&1; say PLAIN $(grep -a "exit code" obj/tour/${T}_plain/probe.txt | tail -1) ;; esac
L=''; for k in 1 2 3 4 5 6; do L="$L w:20 shot:lose$k"; done
case "$ST" in *" lose "*) idle; TOUR_ON=Lap python -B autotrain/tour.py $T ${T}_lose --copy "box=0;msaa=1;lose_frame=$LOSE" $S $M shot:in $L $E > obj/g6g_lose.out 2>&1; say LOSE $(grep -a "exit code" obj/tour/${T}_lose/probe.txt | tail -1) ;; esac
case "$ST" in *" truk "*) idle; BCOPY=1 python -B obj/battle.py $T truk 1 > obj/g6g_truk.out 2>&1; say TRUK $(grep -a "^${T}_" obj/g6g_truk.out | cut -f1-4 | tr '\t' ' ') ;; esac
case "$ST" in *" cam "*) idle; BCOPY=1 python -B obj/battle.py $T cam 2 > obj/g6g_cam.out 2>&1; say CAM $(grep -a "^${T}_c" obj/g6g_cam.out | cut -f1-4 | tr '\t\n' ' ;') ;; esac
case "$ST" in *" menu "*) idle; BCOPY=1 python -B obj/battle.py $T menu 1 > obj/g6g_menu.out 2>&1; say MENU $(grep -a "^${T}_m" obj/g6g_menu.out | cut -f1-4 | tr '\t\n' ' ;') ;; esac
I=''; for k in 1 2 3 4 5 6 7 8 9 10; do I="$I w:60 shot:idle$k"; done
case "$ST" in *" idle "*) idle; TOUR_ON=Lap python -B autotrain/tour.py $T ${T}_idle --copy "box=0;msaa=1" $S $I altf4 w:3 key:37 key:13 w:14 > obj/g6g_idle.out 2>&1; say IDLE $(grep -a "exit code" obj/tour/${T}_idle/probe.txt | tail -1) ;; esac
for d in obj/tour/${T}_*; do
  l=$d/guest64.log; [ -f $l ] || { say "VERDICT $(basename $d): no guest64.log"; continue; }
  k3=$(grep -a "K3: " $l | tail -1 | cut -c1-120); dead=$(grep -ac "K2_DEAD_CALL" $l); stop=$(grep -a "STOP" $l | head -1 | cut -c1-200)
  r=$(grep -a "ring: renderer in this process" $l | head -1 | cut -c1-120)
  say "VERDICT $(basename $d): [$k3] K2_DEAD_CALL=$dead STOP=[${stop}] RENDERER=[$r]"
done
l=obj/tour/${T}_lose/guest64.log
if [ -f $l ]; then
  gone=$(grep -an "graphics device is gone" $l | head -1 | cut -d: -f1); new=$(grep -an "ring: new renderer 1: works" $l | head -1 | cut -d: -f1)
  bad=$(grep -ac "cannot be reset\|bsp_r4_again\|did NOT start" $l); after=$(awk -v n="${new:-999999999}" 'NR>n && /ring: frame [0-9]+/' $l | wc -l)
  say "LOSE VERDICT: gone at line ${gone:-none}, new renderer works at line ${new:-none}, frame lines after it $after, bad lines $bad, pictures $(ls obj/tour/${T}_lose/lose*.jpg obj/tour/${T}_lose/lose*.png 2>/dev/null | wc -l)"
  grep -a "ring: \(the graphics\|stopped\|new renderer\|renderer in this\)" $l | head -6
fi
say G6 DONE
echo "G6 GATE FINISHED $(date +%T)"
