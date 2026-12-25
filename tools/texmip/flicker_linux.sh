#!/bin/bash
# flicker_linux.sh LUA OUT VARIANT... - on big (Linux, RTX 3080): the flicker scene (flicker_scene.py lua) with the installed Linux release
# (~/bsp_release/current, bsp.sh), hidden (Xvfb 1280x720, SDL audio dummy), one run per renderer variant, burst of every frame 24..28 s.
#   variants (a suffix _N repeats one): base | rt (rt=1) | rtq1 (rt=1,rt_q=1) | rtmix0 | rtbias (rt_bias=40,rt_biasd=150) | noshadow (shadow_off=1) | nothin (thin=0) | nosun (post_sun=0)
#   | mips (texmip.tar beside LUA unpacked into the save overlay: the fixed textures)   -> OUT/<variant>/shots/frame_*.png
#   BSP_PKG (default ~/bsp_release/current; 23.12 the installed L20.11 stops at the menu with a Lua error, use the frozen L20.11b), FLK_MISSION, FLK_PLAY
L=${1:?lua}; O=${2:?out}; shift 2; P=${BSP_PKG:-$HOME/bsp_release/current}; G=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b2011}
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,ocean_v5_region=1,ocean_v5_shore=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1"
for v in "$@"; do
  case ${v%%_*} in base) X=",thin=2,post_sun=1";; rtq1) X=",thin=2,post_sun=1,rt=1,rt_q=1";; rtmix0) X=",thin=2,post_sun=1,rt=1,rt_mix=0";; rtbias) X=",thin=2,post_sun=1,rt=1,rt_bias=40,rt_biasd=150";; rt) X=",thin=2,post_sun=1,rt=1";; noshadow) X=",thin=2,post_sun=1,shadow_off=1";; nothin) X=",thin=0,post_sun=1";; nosun) X=",thin=2";; mips) X=",thin=2,post_sun=1";; mipsrt) X=",thin=2,post_sun=1,rt=1";; *) echo "unknown $v"; continue;; esac
  D=$O/$v; rm -rf $D; mkdir -p $D/shots $D/save/scripts/missions/traininggrounds; cp $L $D/save/scripts/missions/traininggrounds/community_allied.lua; case ${v%%_*} in mips*) tar -xf $(dirname $L)/texmip.tar -C $D/save;; esac
  printf '[d3d9]\nrenderer=2\noffscreen=1\nsync=0\nmsaa=4\nanalysis=%s\noptions=%s\nburst_clock=24\nburst_secs=4\nburst_every=1\nshot_dir=%s\n' "$P/game/analysis" "$OPT$X" "$D/shots" > $D/d3d9.ini
  env BSP_GAME_DIR=$G BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json G64_LIVE_window=0 G64_LIVE_films=0 G64_LIVE_sound=0 \
      XDG_DATA_HOME=$D/state BSP_RUN_DIR=$D/run BSP_SAVE_DIR=$D/save G64_D3D9_INI=$D/d3d9.ini G64_ARGS="skipLogos skipTitle" G64_TEST="mission=${FLK_MISSION:-TRN9};play=${FLK_PLAY:-45};end=1" G64_LIMIT=240 \
      nice -n 10 timeout 400 xvfb-run -a -s "-screen 0 1280x720x24" $P/bsp.sh > $D/run.txt 2>&1
  echo "$v rc $? frames $(ls $D/shots | wc -l) flicker lines $(grep -ac FLICKERSCENE $D/run/guest64.log $D/run.txt 2>/dev/null | tr '\n' ' ')"
done
