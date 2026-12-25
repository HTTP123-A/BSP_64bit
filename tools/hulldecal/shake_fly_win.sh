#!/bin/bash
# shake_fly_win.sh RUN before|after|plant - one hidden flight of the shake proof on Windows through the shared kit (TRAIN.md rule 15), package of shake_stage_win.sh, W4060_MACHINE
#   (default win4060; win4060_2 = the same packages). The game's own clock and frame times. Result: WORK/runs/<RUN>; judge: shake_judge_win.py.
HERE=$(cd "$(dirname "$0")" && pwd); RUN=${1:?run}; K=${2:?before, after or plant}; WORK=${SHK_WORK:-D:/BSP_work/max_decaljit/win}; RES=${SHK_RES:-3840x2160}
case $K in before*|after*|plant*) ;; *) echo "before, after or plant (+ a number: the variant of shake_stage_win.sh)"; exit 2;; esac
export G=$WORK/winout W4060_MACHINE=${W4060_MACHINE:-win4060} W4060_LOCK_WAIT=${W4060_LOCK_WAIT:-7200} BSP_TESTDLL=${BSP_TESTDLL:-C:/BSP/w/t4/out/testdll/bsp_test.dll} BSP_TAR_TMP=${BSP_TAR_TMP:-/d/BSP_work/tmp}
export W4060_HR_ARGS="-Shots 999999999 -ShotClock ${SHK_SHOT:-20} -Res $RES"; mkdir -p "$G/out" "$WORK/runs" "$WORK/logs"; cp -n C:/BSP/g2d_wt/out/*ssh*.txt "$G/out/" 2>/dev/null
bash "${HD_WINKIT:-D:/BSP_work/kit/tools/win4060}/w4060_run.sh" "$RUN" "$WORK/winpkg/SHK_$K" TRN9 ${SHK_PLAY:-196} "" 1500 > "$WORK/logs/fly_$RUN.txt" 2>&1; rc=$?
[ -d "$G/out/w4060/$RUN" ] && { rm -rf "${WORK:?}/runs/$RUN"; mv "$G/out/w4060/$RUN" "$WORK/runs/$RUN"; }; tail -3 "$WORK/logs/fly_$RUN.txt" | cut -c1-600; exit $rc
