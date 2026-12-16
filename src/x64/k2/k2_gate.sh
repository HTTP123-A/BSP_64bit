# K2 test build on the Lenovo (step10_fast.md lane A, round 2). For ad7c / Claude 1. TEST ONLY: never install on the owner's PC, never run on the main PC.
# Run from the autotrain worktree:   cd "C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain"; bash ../autotrain_k2/k2/k2_gate.sh > obj/k2d.out 2>&1
# Train name K2D (obj/trains/K2 is an older, unrelated train). Package label B10.11-K2-test. Same stages as K1 (obj/k1.sh), without the LIFTED_HIT DLL.
cd "C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain"; say() { echo "$(date +%T) $*"; }
K2="C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain_k2/k2"; T=obj/trains/K2D
# 1. train folder = K2 freeze + the switches/gate of B10.11 (G17), then the usual pack (make_package, playercheck, twicecheck)
mkdir -p $T && rm -rf $T/freeze && cp -r "$K2/freeze" $T/freeze && cp obj/trains/G17/switches.ini obj/trains/G17/gate.ini $T/
(cd $T/freeze && sha256sum -c SHA256.txt) || { say "K2D STOP: freeze checksums"; exit 1; }
python -B obj/pack.py K2D "B10.11-K2-test" || { say "K2D STOP: pack"; exit 1; }
# 2. gate, ~30 min: plain, Truk, 2 action (camera) battles, menu, 10 min main-menu idle (msaa=1, box=0 as K1)
S='w:4 front until:XUserGetSigninState:90 w:4 key:13 w:7'
M='key:13 w:3 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:5 key:13 w:30 shot:loaded w:10 key:13 w:5'
P=''; for k in 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15; do P="$P w:20 key:13"; done
TOUR_ON=Lap python -B autotrain/tour.py K2D K2D_plain --copy "box=0;msaa=1" $S $M shot:in $P shot:late key:27 w:3 shot:esc altf4 w:3 key:37 key:13 w:14 > obj/k2d_plain.out 2>&1
say PLAIN $(grep -a "exit code" obj/tour/K2D_plain/probe.txt | tail -1)
python -B obj/battle.py K2D truk 1 > obj/k2d_truk.out 2>&1; say TRUK $(grep -a "^K2D_" obj/k2d_truk.out | cut -f1-4 | tr '\t' ' ')
python -B obj/battle.py K2D cam 2 > obj/k2d_cam.out 2>&1; say CAM $(grep -a "^K2D_c" obj/k2d_cam.out | cut -f1-4 | tr '\t\n' ' ;')
python -B obj/battle.py K2D menu 1 > obj/k2d_menu.out 2>&1; say MENU $(grep -a "^K2D_m" obj/k2d_menu.out | cut -f1-4 | tr '\t\n' ' ;')
I=''; for k in 1 2 3 4 5 6 7 8 9 10; do I="$I w:60 shot:idle$k"; done
TOUR_ON=Lap python -B autotrain/tour.py K2D K2D_idle "box=0;msaa=1" $S $I altf4 w:3 key:37 key:13 w:14 > obj/k2d_idle.out 2>&1
say IDLE $(grep -a "exit code" obj/tour/K2D_idle/probe.txt | tail -1)
# 3. verdict: any K2_DEAD_CALL = a deleted function was needed -> add it to the keep list (k2gen.py), or roll back to B10.11 (G17)
for d in obj/tour/K2D_*; do grep -aho "K2_DEAD_CALL [0-9A-F]\{8\}" $d/guest64.log 2>/dev/null | sed "s#\$# $(basename $d)#"; done | sort -u > obj/k2d_dead_calls.txt
say DEAD_CALLS $(wc -l < obj/k2d_dead_calls.txt) "(obj/k2d_dead_calls.txt; 0 = pass)"
say K2D DONE
