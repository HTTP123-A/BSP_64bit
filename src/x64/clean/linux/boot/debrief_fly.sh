#!/bin/bash
# debrief_fly.sh PKG OUT NAME MISSION LUA DEST [PLAY_S] - a force-won mission through the debrief back to the menu, hidden (as rel_fly.sh): the
# mission script LUA (a "quick" copy that completes the mission at once, e.g. claude2_pw04/ijn01_quick.lua) goes into the save overlay as
# scripts/missions/DEST; G64_TEST plays PLAY_S (default 120) s, so the game passes the debrief (state 13 -> 5) on its own.
# L20.10: ~40 s after a win, leaving the debrief STOPped ("lua64: ... attempt to index a nil value"), Linux only.
# Summary: "DEBRIEF <NAME> PASS|FAIL states ..., STOP line, exit".
P=${1:?package}; O=${2:?out}; N=${3:?name}; M=${4:?mission}; L=${5:?lua}; D=${6:?dest}; PL=${7:-120}; W=1920; H=1080
G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b2011}; R=$O/$N; rm -rf $R; mkdir -p $R/save/user_folders/csidl_5/Battlestations-Pacific $R/save/scripts/missions/$(dirname $D)
cp $L $R/save/scripts/missions/$D || exit 2
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' $W $H > $R/save/user_folders/csidl_5/Battlestations-Pacific/options.txt
unset G64_GUEST G64_INI G64_BASE G64_OVERLAY G64_D3D9_INI DISPLAY WAYLAND_DISPLAY
env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
  G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 XDG_DATA_HOME=$R/state BSP_RUN_DIR=$R/run BSP_SAVE_DIR=$R/save G64_LIMIT=$((PL + 300)) \
  G64_ARGS="skipLogos skipTitle" G64_TEST="mission=$M;play=$PL;end=1" taskset -c 0-13 nice -n 10 timeout $((PL + 600)) xvfb-run -a -s "-screen 0 ${W}x${H}x24" $P/bsp.sh > $R/boot.txt 2>&1; rc=$?
ST=$(grep -aoE 'game state -?[0-9]+ -> -?[0-9]+' $R/boot.txt | awk '{print $3"->"$5}' | paste -sd' ')
STOP=$(grep -a -m1 -E 'STOP:|guest fault' $R/boot.txt | cut -c1-140)
V=PASS; [ -n "$STOP" ] && V=FAIL; echo "$ST" | grep -q '13->5' || V=FAIL
echo "DEBRIEF $N $V $M states [$ST]; ${STOP:-no STOP}; exit $rc"
