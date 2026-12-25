#!/bin/bash
# rt_fly_win.sh - ray traced shadows in the real game on Windows: hidden USN05 flights (ships + island trees) on win4060 (RTX 4060), then the judge.
#   bash rt_fly_win.sh PACKAGE_DIR TAG [RUNS=3] [MACHINE=win4060]      (Git Bash, main PC; every flight takes the machine's lock itself)
# RUNS times rt=0 and rt=1,rt_q=1 at 1920x1080 and 2560x1440, in turn, plus one flight each with rt_plant=2 (probe says no DXR) and rt_plant=5
# (D3D12 device lost after 60 traces, atlas switched off by rt_mix=0 rt_far=0): both must end in raster shadows with one log line.
# Results: $G/out/w4060/RTW_TAG_*; last line "RT WINDOWS FLIGHTS PASS|FAIL" (rt_fly_judge.py), picture sheet RTW_TAG_sheet.png (look at it).
main() {
PK=${1:?package dir}; TAG=${2:?tag}; RUNS=${3:-3}; M=${4:-win4060}; G=${G:-C:/BSP/g2d_wt}; H=${RTW_TOOLS:-C:/BSP/w/wf/tools/win4060}; HERE=$(cd "$(dirname "$0")" && pwd -W)
BASE="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1"
one() {   # NAME RES OPTIONS; probe= makes hidden_run.ps1 bring bin/bsp_r4lib.log back (analysis/)
  W4060_MACHINE=$M W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-7000} W4060_HR_ARGS="-Res $2 -D3d9Extra 'time_frames=200;probe=640,360@104;options=$BASE,$3'" \
    bash $H/w4060_run.sh RTW_${TAG}_$1 "$PK" USN05 108 "" 1300 2>&1 | tail -n 1 | cut -c1-200; }
for r in $(seq $RUNS); do for res in 1920x1080 2560x1440; do one ${res#*x}_off_$r $res rt=0; one ${res#*x}_on_$r $res rt=1,rt_q=1; done; done
one 1080_noext_1 1920x1080 rt=1,rt_q=1,rt_plant=2; one 1080_lost_1 1920x1080 rt=1,rt_q=1,rt_mix=0,rt_far=0,rt_plant=5
python -B "$HERE/rt_fly_judge.py" "$G/out/w4060" $TAG $RUNS
}
main "$@"
