#!/bin/bash
# m7_run.sh - plan M7 on big in x64/ (m7_pack.sh): the package of m7_build.sh ($L/pkg) copied to a CLEAN folder ($L/pkgrun: new package copy, new
# HOME-like state folder), verify + selftest, then the game started ONLY through bsp.sh, hidden: private Xvfb (xvfb-run -a -n 200), SDL audio dummy, live
# sound/window/films 0, renderer off screen on the RTX 3080 (BSP_OFFSCREEN=1). Game data: ~/bsp_ci/game_data_b20 read only (BSP_GAME_DIR).
#   1) IJN11 60 s through the linked test driver (G64_TEST)   -> m5_check.py
#   2) the M3 input scenario (G64_INPUT m3_scenario.txt)       -> m3_check.py
# M7_PLANT=1: the clean copy's lib/libdxvk_dxgi.so.0 removed: bsp.sh must stop at its first-start selftest (CAUGHT).
[ -f "$(dirname "$0")/play_guard.sh" ] && { . "$(dirname "$0")/play_guard.sh" || exit 75; }   # 23.12: no hidden run while the owner plays on big (play_guard.sh; a host without the guard: go)
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; X=$PWD; R=$L/pkgrun; rm -rf $R; mkdir -p $R/state
cp -r $L/pkg $R/pkg || exit 1
export XDG_DATA_HOME=$R/state BSP_GAME_DIR=$HOME/bsp_ci/game_data_b20 BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 \
       VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0
unset G64_GUEST DISPLAY WAYLAND_DISPLAY
python3 -B $R/pkg/check/bsppkg.py verify $R/pkg | tail -2
$R/pkg/bsp.sh --selftest | grep -v '^OK' ; echo "selftest exit ${PIPESTATUS[0]}"
go() {   # NAME LIMIT [env words]: one hidden start through bsp.sh, own run + save folder
  local n=$1 s=$2; shift 2
  env BSP_RUN_DIR=$R/$n BSP_SAVE_DIR=$R/$n/save G64_LIMIT=$s "$@" nice -n 10 timeout $((s + 90)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" $R/pkg/bsp.sh > $R/$n.txt 2>&1
  echo "$n: exit $?"; }
[ -n "$M7_SKIP_IJN" ] || go ijn11 300 G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN11;play=60;end=1"
[ -n "$M7_SKIP_IJN" ] || python3 $X/clean/linux/boot/m5_check.py $R/ijn11/../ijn11.txt --play 60 --frames 780 | tail -1
go m3 240 G64_ARGS="skipLogos" G64_INPUT=$X/clean/linux/boot/m3_scenario.txt
python3 $X/clean/linux/boot/m3_check.py $R/m3.txt | tail -1
grep -a "settings:\|shader cache: mode read:\|functions on, " $R/ijn11.txt | cut -c19-160 | head -4
if [ -n "$M7_PLANT" ]; then
  rm -rf $R/state/bsp; rm $R/pkg/lib/libdxvk_dxgi.so.0
  go plant 60 G64_ARGS="skipLogos skipTitle"
  grep -q "found problems" $R/plant.txt && ! grep -q "functions on" $R/plant.txt && echo "M7 PLANT CAUGHT (libdxvk_dxgi.so.0 removed: bsp.sh stopped at its selftest: $(grep -m1 'libdxvk_dxgi' $R/plant.txt | cut -c1-120))" || echo "M7 PLANT MISSED"
fi
