#!/bin/bash
# native_run.sh [plant] - builds the Linux host (linux_sim.sh; LH_EXTRA=player = every C++ row of the player) and bsp_native on big, then runs
# ./bsp_native serve under Xvfb: SDL2 window + Vulkan on lavapipe (CPU), a real snapshot, NP_FRAMES whole fixed steps; ends with
# NATIVE PASS|FAIL (native_check.py). "plant": the same with NATIVE_PLANT=blank, which the check must catch (NATIVE PLANT CAUGHT);
# "plant posix": SERVE_POSIX=0 (kernel32 back to the oracle's stand-ins, profiled run), also CAUGHT. Also builds and runs the unit tests of
# P1 (posix_k32_test, with its plant) and P2 (input_test under Xvfb, with its plant): lines POSIX_K32 ... and INPUT ...
# NP_PROFILE=1: SERVE_PROFILE=1 (the translated targets of the frame are listed, and the check refuses import stubs among them).
#   GAME=/c/BSP/BSP_Source/out/game LH_CORE=<core.a> bash src/x64/clean/linux/native_player/native_run.sh
# env: LH_NAME (build folder on big, default linux_native), LH_EXTRA (default player; empty = the narrow host), LH_J (12),
#      NP_SNAP (snapshot on big, default ../linuxhost/snaps/snap_B1040_ijn12_60s_atomic.bin.gz), NP_FRAMES (200), NP_VIDEO=sdl|headless
# Rules on big: nice 19 (linux_sim.sh renices), lavapipe limited to 4 threads, no GPU of others (NATIVE_GPU=llvmpipe).
H="$(cd "$(dirname "$0")" && pwd)"
export LH_NAME="${LH_NAME:-linux_native}" LH_EXTRA="${LH_EXTRA-player}" LH_J="${LH_J:-12}"
SNAP="${NP_SNAP:-../linuxhost/snaps/snap_B1040_ijn12_60s_atomic.bin.gz}"; FRAMES="${NP_FRAMES:-200}"
PLANT=""; EXPECT=""; PROF=${NP_PROFILE:-0}
[ "$1" = plant ] && { PLANT="NATIVE_PLANT=blank NATIVE_PPM=plant_first_frame.ppm"; EXPECT="--expect-fail"; }
[ "$1 $2" = "plant posix" ] && { PLANT="SERVE_POSIX=0 NATIVE_PPM=plant_first_frame.ppm"; PROF=1; }
XV="timeout 900 xvfb-run -a -n 200 -s '-screen 0 1280x720x24'"; [ "${NP_VIDEO:-sdl}" = headless ] && XV="NATIVE_VIDEO=headless timeout 900"
bash "$H/../linux_sim.sh" "make -j$LH_J -f clean/linux/native_player/native.mk R=../fn_ora CORE=\"${LH_CORE:-o/core.a}\" bsp_native posix_k32_test input_test libbink64.so > native_make.log 2>&1 || { echo 'NATIVE BUILD FAILED'; grep -E 'error|undefined' native_make.log | sort -u | head -20 | cut -c1-250; }
export LP_NUM_THREADS=4 NATIVE_GPU=\${NATIVE_GPU:-llvmpipe} $PLANT; [ -x ./bsp_native ] && SNAP=$SNAP SERVE_FRAMES=$FRAMES SERVE_PROFILE=$PROF $XV nice -n 19 setarch -R ./bsp_native serve > native_run.txt 2>&1
grep -E '^native:|^serve:|^serve posix|^posix:|^INFRA' native_run.txt | cut -c1-300; grep -A6 '^serve translated targets' native_run.txt; python3 clean/linux/native_player/native_check.py native_run.txt $([ "$PROF" = 1 ] && echo --profile) $EXPECT
[ -z \"$PLANT\" ] && { nice -n 19 ./posix_k32_test | tail -1; POSIX_K32_PLANT=cs_noop nice -n 19 ./posix_k32_test --expect-fail | tail -1; INPUT_DATA=clean/linux/native_player timeout 300 xvfb-run -a -n 200 nice -n 19 ./input_test | tail -1; NATIVE_INPUT_PLANT=key INPUT_DATA=clean/linux/native_player timeout 300 xvfb-run -a -n 200 nice -n 19 ./input_test --expect-fail | tail -1; }"
