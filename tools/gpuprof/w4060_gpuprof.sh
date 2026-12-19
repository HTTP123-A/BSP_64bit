# gpuprof (18/12, perf lane): GPU time per draw group on win4060, HIDDEN (ssh session 0, no window, no OS input; tools/win4060/w4060_run.sh and its lock).
# Usage: PK=<folder with BSP64> PKV=<same with the msl overlay> [TAG=GP1088] bash tools/gpuprof/w4060_gpuprof.sh  -> out/w4060/<TAG>_gp_<scene>/logs/gpu.csv
#   usn17: USN17 autostart, Iowa full ahead (posted W keys), GPU clock 15-170 s; salvo: TRN9 with the msl overlay, GPU clock 12-155 s. No PNG shots (they stall frames).
HERE=$(cd "$(dirname "$0")" && pwd); TAG=${TAG:-GP1088}; PK=${PK:?package}; PKV=${PKV:-$PK}
PICK="until:profile: screen open:120;w:2;key:13;until:signed in as:30;w:4;key:13;until:MISSION start:180;until:MISSION played 10.0 s:240;w:3"
for sc in ${SCENES:-usn17 salvo}; do
  case $sc in
    usn17) P=$PK; MI=USN17; FROM=15; TO=170; ST="$PICK;key:87;key:87;key:87;key:87;until:MISSION RESULT:400";;
    salvo) P=$PKV; MI=TRN9; FROM=12; TO=155; ST="$PICK;until:MISSION RESULT:400";;
  esac
  N=${TAG}_gp_$sc; CSV="D:\\test\\w4060\\runs\\$N\\BSP64\\logs\\gpu.csv"
  W4060_HR_ARGS="-Shots 1 -ShotClock 0 -D3d9Extra 'gpu_file=$CSV;gpu_clock=$FROM;gpu_until=$TO'" bash $HERE/../win4060/w4060_run.sh $N "$P" $MI 185 "$ST" 900
done
