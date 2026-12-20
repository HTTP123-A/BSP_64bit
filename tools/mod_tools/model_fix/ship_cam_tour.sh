# Ship-model CLOSE-UP tour (script camera, no player switch, no Kill) on the Lenovo (17/12). Usage: RUN=D bash ship_cam_tour.sh
# Train obj/trains/SHIPCAM (copy of SRC, overlay community_allied.lua = make_ship_tour_overlay.py ... cam), TRN9, shots obj/tour/SHIPCAM_<RUN>.
# Each unit is spawned (never selected, never removed) and filmed by a script camera (luaIngameMovie poses); probe steps = cam_tour_steps.py. t = enemy target (A26), p = plane (gear down, then bomb run).
set -e
RUN=${RUN:?A or B}; SRC=${SRC:-B1058v}; AT="C:/BSP/Battlestation Pacifics/MOD/agents/sub/autotrain"; MF="C:/BSP/Battlestation Pacifics/MOD/tools/model_fix"
. C:/BSP/g2d_wt/tools/lenovo/lenovo_lock.sh; lenovo_hold "model-ship_cam_tour:${RUN:-?}"   # 17/12 lane B: the ONE Lenovo lock (C:/BSP/g2d_wt/tools/lenovo/lenovo_lock.py); exit 3 if busy after 1 h
Q="C:/BSP/Battlestation Pacifics/MOD/agents/sub/LENOVO_QUEUE.txt"; S="C:/BSP/Battlestation Pacifics/MOD/agents/sub/g2_status.txt"
case $RUN in D) L=969,978,1012,t992,988,990,991,p113;; E) L=969,978,1012,t992,p113;; F) L=p113;; G) L=992,1012;; H) L=992,969,1012,p113;; I) L=p113;; J) L=p113;; K*) L=p113;; esac; STEP=42; MODE=cam; [ $RUN = E -o $RUN = G -o $RUN = H ] && MODE=cammast; [ $RUN = F ] && MODE=camplane; [ $RUN = J ] && MODE=camfar; case $RUN in KN*) MODE=flylognoair;; K*) MODE=flylog;; esac
cd "$AT"; T=SHIPCAM${TSUF:-}; D=obj/trains/$T
[ -d $D ] || cp -r obj/trains/$SRC $D
mkdir -p $D/BSP64/user/scripts/missions/traininggrounds
python -B "$MF/make_ship_tour_overlay.py" $D/BSP64/user/scripts/missions/traininggrounds/community_allied.lua $STEP $L $MODE
PICK=(w:4 front "until:screen open:90" w:2 key:13 "until:signed in as:30" w:4 key:13 w:7)
mapfile -t ST < <(python -B "$MF/cam_tour_steps.py" $STEP $L $MODE | tr -d "\r")
# 17/12: the shared Lenovo lock (lane B) instead of an outer timeout: the lock wait must not count against the flight. tour.py takes
# the lock itself; holding it here keeps the queue line honest. No hand fetch: it killed/fetched another lane's flight (SHIPCAM_J 15:36).
source C:/BSP/g2d_wt/tools/lenovo/lenovo_lock.sh
lenovo_hold "model:SHIPCAM_$RUN" 3600
bash C:/BSP/g2d_wt/out/lenovo_sync/sync.sh 2>&1 | tail -2          # Lenovo game data = main out\game (the re-keyed Avenger)
echo "RUNNING model-tour agent SHIPCAM_$RUN (TRN9 ship close-up tour, script camera, classes $L, mode $MODE) since $(date +%H:%M)" >> "$Q"
TOUR_ON=Lap python -B autotrain/tour.py $T SHIPCAM_$RUN --copy "mission=TRN9;play=900;end=0" "${PICK[@]}" "until:MISSION start:180" "${ST[@]}" w:2 altf4 w:3 key:37 key:13 w:8 > "$MF/camtour_$RUN.out" 2>&1 || true
d=obj/tour/SHIPCAM_$RUN; sh=$(ls $d/*.jpg 2>/dev/null | wc -l); f=$(grep -ac "guest fault" $d/guest64.log 2>/dev/null || true); sp=$(grep -a "SHIPTOUR" $d/engine.log 2>/dev/null | grep -c spawned || true)
echo "DONE model-tour agent SHIPCAM_$RUN $(date +%H:%M): shots $sh, spawned $sp, guest faults ${f:-?}; Lenovo free" >> "$Q"
echo "  [model tour $(date +%H:%M)] SHIPCAM_$RUN ($L): shots $sh in autotrain obj/tour/SHIPCAM_$RUN, ships spawned $sp, guest faults ${f:-?}" >> "$S"
