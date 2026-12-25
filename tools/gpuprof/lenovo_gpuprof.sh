# gpuprof (18/12, perf lane): GPU time per draw group on the Lenovo, visible window, the common Lenovo lock (tour.py takes it per flight).
# Usage: TR=<train> [TRV=<train with the msl overlay>] [SCENES="usn17 salvo"] bash tools/gpuprof/lenovo_gpuprof.sh  -> D:/BSP_work/gpuprof/<TR>_<scene>/
#   usn17 = the lane B fps flight (wake.sh: the player's Iowa full ahead, camera moves) without screen grabs, ~3 min;
#   salvo = TRN9 Burke with the msl overlay, the Lua missile salvo (gate stage salvo) without screen grabs, ~3 min.
# The renderer writes gpu.csv (frame,pass,gpu_ms,draws,frame_ms,present_ms) between mission clock GPU_FROM and GPU_TO ([d3d9] gpu_file/gpu_clock/gpu_until).
TR=${TR:?train}; TRV=${TRV:-${TR}v}; SCENES=${SCENES:-usn17 salvo}
AT="${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/autotrain"; OUT=${OUT:-D:/BSP_work/gpuprof}; FAR=D:/BSP_test/autotrain/pkg/out
Q="${BSP_OPS_ROOT:-$([ -d C:/BSP/ops/agents ] && echo C:/BSP/ops || echo 'C:/BSP/Battlestation Pacifics/MOD')}/agents/sub/LENOVO_QUEUE.txt"; cd "$AT"
PICK=(w:4 front "until:screen open:90" w:2 key:13 "until:signed in as:30" w:4 key:13 w:7)
END=(w:2 altf4 w:3 key:37 key:13 w:8)
for sc in $SCENES; do
  case $sc in
    usn17) T=$TR; MI=USN17; FROM=15; TO=170
           ST=("until:MISSION played 10.0 s:300" w:3 key:87 key:87 key:87 key:87 w:25 move:0:150 w:2 move:300:0 w:2 move:-300:-150 wheel:-10 w:3 wheel:+10 w:130);;
    salvo) T=$TRV; MI=TRN9; FROM=12; TO=155; ST=("until:MISSION played 10.0 s:240" w:150);;
    *) echo "unknown scene $sc"; continue;;
  esac
  N=${TR}_gp_$sc; O=$OUT/$N; mkdir -p $O
  echo "RUNNING perf gpuprof $N ($MI, GPU clock $FROM-$TO s) since $(date +%H:%M)" >> "$Q"
  BSP_D3D9_EXTRA="gpu_file=$FAR/gpu.csv;gpu_clock=$FROM;gpu_until=$TO" TOUR_ON=Lap timeout 1500 \
    python -B autotrain/tour.py $T $N --copy "mission=$MI;play=900;end=0" "${PICK[@]}" "until:MISSION start:240" "${ST[@]}" "${END[@]}" > $O/flight.console 2>&1
  cp -r obj/tour/$N/. $O/ 2>/dev/null
  echo "DONE perf gpuprof $N $(date +%H:%M): csv $(wc -l < $O/gpu.csv 2>/dev/null) lines; Lenovo free" >> "$Q"
done
echo DONE
