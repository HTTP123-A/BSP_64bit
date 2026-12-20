# render_replay capture (17/12 lane B): one Lenovo flight per scene records the renderer's input (a .bsptrace: every resource, shader,
# constant, texture upload and draw of N frames) plus the game's own PNG of a frame every SHOTCLK s, for tools/render_replay/replay.py.
# Usage: TR=<train> [SCENES="iowa dd"] [SHOTCLK=2] bash capture.sh   -> D:/render_replay_cap/<TR>_rr_<scene>/
# Scenes: iowa = USN17 (overcast), the player's Iowa: full ahead, camera low on the stern quarter, side, hard turn (keys).
#         dd   = TRN9 (day), a Fletcher spawned by the SHIPTOUR overlay (make_ship_tour_overlay.py ... camwake): full speed, script camera
#                (no HUD) low stern quarter, side, other quarter, hard turn to starboard, astern.
# Needs autotrain/tour.py with BSP_D3D9_EXTRA (record= etc. go to a [d3d9] file the game reads through G64_D3D9_INI).
# One Lenovo user at a time: the common Lenovo lock (lenovo_lock.sh) is held around all flights of this script.
TR=${TR:?train}; SCENES=${SCENES:-iowa dd}; SHOTCLK=${SHOTCLK:-2}
. C:/BSP/g2d_wt/tools/lenovo/lenovo_lock.sh; lenovo_hold "wake-render_replay:${TR:-?}"   # 17/12 lane B: the ONE Lenovo lock (C:/BSP/g2d_wt/tools/lenovo/lenovo_lock.py); exit 3 if busy after 1 h
AT="${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/autotrain"; MF="C:/BSP/Battlestation Pacifics/MOD/tools/model_fix"
Q="${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/LENOVO_QUEUE.txt"; OUT=D:/render_replay_cap
# the game runs in BSP64\bin (paths of [d3d9] are relative to it): absolute paths into the flight's out folder, which tour.py fetches
FAR=${FAR:-D:/BSP_test/autotrain/pkg/out}
cd "$AT"
PICK=(w:4 front "until:screen open:90" w:2 key:13 "until:signed in as:30" w:4 key:13 w:7)
END=(w:2 altf4 w:3 key:37 key:13 w:8)
for sc in $SCENES; do
  N=${TR}_rr_$sc; O=$OUT/$N; mkdir -p $O; T=$TR
  case $sc in
    iowa) MI=USN17; CLOCK=32; FRAMES=1200
          ST=("until:MISSION played 10.0 s:300" w:3 key:87 key:87 key:87 key:87 w:25 move:0:-120 move:110:0 w:2 shot:1_stern_quarter_low w:1 shot:1_stern_quarter_low_b
              move:170:0 w:2 shot:2_side w:1 move:-280:0 key:68:8000 w:1 shot:3_hard_turn w:3 shot:3_hard_turn_b w:20);;
    dd)   MI=TRN9; CLOCK=70; FRAMES=2400; T=RRWAKE; D=obj/trains/$T; rm -rf $D; cp -r obj/trains/$TR $D   # v12b: later + longer, the hard turn (19 s into the movie) inside the recording
          mkdir -p $D/BSP64/user/scripts/missions/traininggrounds
          python -B "$MF/make_ship_tour_overlay.py" $D/BSP64/user/scripts/missions/traininggrounds/community_allied.lua 300 23 camwake
          # movie from 53 s: quarter 55-60, side 62-66, quarter 68-72, turn 74-86 (rudder at 72), astern 88-94
          ST=("until:MISSION played 50.:200" w:5.5 shot:1_quarter_a w:2 shot:1_quarter_b w:5 shot:2_side_a w:2 shot:2_side_b w:5 shot:3_quarter2_a w:2 shot:3_quarter2_b
              w:4 shot:4_turn_a w:4 shot:4_turn_b w:4 shot:4_turn_c w:5 shot:5_astern w:3);;
    *) echo "unknown scene $sc"; continue;;
  esac
  echo "RUNNING laneB render_replay capture $N ($MI, record $FRAMES frames from clock $CLOCK) since $(date +%H:%M)" >> "$Q"
  BSP_D3D9_EXTRA="record=$FAR/$sc.bsptrace;record_clock=$CLOCK;record_frames=$FRAMES;shot_clock=$SHOTCLK;shot_dir=$FAR" TOUR_ON=Lap timeout 1500 \
    python -B autotrain/tour.py $T $N --copy "mission=$MI;play=600;end=0" "${PICK[@]}" "until:MISSION start:240" "${ST[@]}" "${END[@]}" > $O/flight.console 2>&1
  mv obj/tour/$N/* $O/ 2>/dev/null; rmdir obj/tour/$N 2>/dev/null
  echo "DONE laneB render_replay capture $N $(date +%H:%M): trace $(ls -la $O/$sc.bsptrace 2>/dev/null | awk '{print $5}') bytes, game PNGs $(ls $O/frame_*.png 2>/dev/null | wc -l), shots $(ls $O/*.jpg 2>/dev/null | wc -l); Lenovo free" >> "$Q"
done
echo DONE
