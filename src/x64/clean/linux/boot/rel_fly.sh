#!/bin/bash
# rel_fly.sh - the Linux release flights (tools/release/linux.py "fly L20.x --linux") on big in x64/ of the linux tree (through m1_run.sh):
# a FROZEN package, started only through its bsp.sh, each flight in its own run folder and state (first-start selftest included), hidden: private
# Xvfb, the machine's NVIDIA card off screen (big: RTX 3080, pctest: RTX 2080 Ti; linux.py copies this folder there), SDL audio dummy, live window/films 0. Game data read only (BSP_GAME_DIR). One summary line per flight: "FLY <kind> PASS|FAIL ...".
#   rel_fly.sh PKG OUT KIND...      kinds: data (the game data id), m1 (boot to the main menu), m5 (IJN11 60 s, G64_TEST), m3 (input scenario),
#                                   m4 (IJN11 120 s, sound on without a sound card: live sound=2, limiter)
#                                   look (IJN11 in a window on two test monitors, the mouse moved from outside: it must not reach an edge, leave the window or cost the focus; L20.13d planted)
[ -f "$(dirname "$0")/play_guard.sh" ] && { . "$(dirname "$0")/play_guard.sh" || exit 75; }   # 23.12: no hidden run while the owner plays on big (play_guard.sh; a host without the guard: go)
P=${1:?package}; O=${2:?out}; shift 2; X=$PWD; G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b20}; mkdir -p $O
export BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
go() {   # NAME LIMIT [env words]
  local n=$1 s=$2; shift 2; rm -rf $O/$n; mkdir -p $O/$n
  env XDG_DATA_HOME=$O/$n/state BSP_RUN_DIR=$O/$n/run BSP_SAVE_DIR=$O/$n/save G64_LIVE_sound=0 G64_LIMIT=$s "$@" nice -n 10 timeout $((s + 120)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" $P/bsp.sh > $O/$n.txt 2>&1; }
for k in "$@"; do case $k in
  data) echo "DATA $(cd $G && find . -type f -printf '%P %s %T@\n' | LC_ALL=C sort | sha256sum | cut -c1-16) $(cd $G && find . -type f | wc -l) files";;
  m1) go m1 60 G64_ARGS="skipLogos skipTitle"
      if grep -q 'MARK 584AE0 main menu: top page: done' $O/m1.txt && ! grep -qE 'import without shim|guest fault|STOP:|found problems' $O/m1.txt; then echo "FLY m1 PASS main menu reached, no open import, no fault"
      else echo "FLY m1 FAIL $(grep -m1 -E 'import without shim|guest fault|STOP:|found problems' $O/m1.txt | cut -c1-150 || echo 'main menu not reached')"; fi;;
  m5) go m5 300 G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN11;play=60;end=1"
      # the renderer's share of a frame (ring.cpp's frame lines: "x ms of it in the renderer"), mean of the lines while the mission ran, and the GPU
      R=$(grep -rhoE '[0-9.]+ ms a frame, slowest [0-9.]+, [0-9.]+ ms of it in the renderer.*mission clock [0-9.]+' $O/m5.txt $O/m5 2>/dev/null | awk '$NF > 0 {f += $1; r += $7; n++} END {if (n) printf "frame %.2f ms, renderer %.2f ms (%d lines)", f/n, r/n, n}')
      GPU=$(nvidia-smi --query-gpu=name --format=csv,noheader 2>/dev/null | head -1)
      echo "FLY m5 $(python3 $X/clean/linux/boot/m5_check.py $O/m5.txt --play 60 --frames 780 | tail -1 | sed "s/^M5 //")${R:+; $R}${GPU:+ on $GPU}";;
  m3) go m3 240 G64_ARGS="skipLogos" G64_INPUT=$X/clean/linux/boot/m3_scenario.txt; echo "FLY m3 $(python3 $X/clean/linux/boot/m3_check.py $O/m3.txt | tail -1 | sed "s/^M3 //")";;
  m4) go m4 360 G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN11;play=120;end=1" G64_INPUT=$X/clean/linux/boot/m4_meter.txt G64_LIVE_sound=2
      echo "FLY m4 $(python3 $X/clean/linux/boot/m4_check.py $O/m4.txt | head -1 | sed "s/^M4 //")";;
  look) rm -rf $O/look; mkdir -p $O/look/xr; NP=$X/clean/linux/native_player
      gcc -shared -fPIC -w -o $O/look/xr/libXrandr.so.2 $NP/two_monitors.c || { echo "FLY look FAIL two_monitors.c not built"; continue; }
      echo "FLY look $(env XDG_DATA_HOME=$O/look/state BSP_RUN_DIR=$O/look/run BSP_SAVE_DIR=$O/look/save BSP_OFFSCREEN=0 G64_LIVE_window=1 G64_LIVE_sound=0 G64_LIMIT=400 G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN11;play=300;end=1" LOOK_WAIT=240 LOOK_SECS=30 LOOK_PLANT_SECS=10 \
        nice -n 10 bash $NP/look_check.sh game $P/bsp.sh $O/look/xr $O/look $O/look/run/engine.log $O/look/run/guest64.log | tail -1 | sed "s/^LOOK_CHECK //")";;
  *) echo "FLY $k FAIL unknown flight";;
esac; done
