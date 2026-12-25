#!/bin/bash
# m2_boot.sh - on big in x64/ (through m1_run.sh): one hidden boot of bsp_boot_rows WITH the renderer (m2_build.sh) to the main menu; the renderer
# runs off screen (d3d9.ini offscreen=1: no swap chain), on lavapipe (never big's GPU for headless checks); M2_ICD=nvidia: the RTX 3080 (owner 22.12: off screen / hidden runs allowed), PNGs of frames SHOTS in runr/m2shots.
# DXVK-native's SDL2 WSI cannot start under SDL's offscreen driver (segfault in the instance), so SDL runs on x11 inside a private Xvfb (xvfb-run -a -n 200):
# nothing reaches big's desktop. Audio off (dummy, live sound=0). Args: [seconds] [extra env words]. M2_PLANT=1: empty shader cache (the check must fail). M2_RES="1024 768": the game's resolution and the Xvfb screen (the Windows golden is 1024x768)
[ -f "$(dirname "$0")/play_guard.sh" ] && { . "$(dirname "$0")/play_guard.sh" || exit 75; }   # 23.12: no hidden run while the owner plays on big (play_guard.sh; a host without the guard: go)
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; L4=$HOME/bsp_ci/agents/linux_p_l4; S=${1:-90}; shift
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1"   # the Windows golden options (l4_r4.sh)
mkdir -p runr/clean && cd runr && cp $([ -f $L/replace.ini ] && echo $L || echo $L/../linux_p)/replace.ini clean/replace.ini && cp ../PATCHES.tsv . && rm -rf overlay m2shots && mkdir -p overlay m2shots
P=overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution %s\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' "${M2_RES:-1280 720}" > $P/options.txt
SHA=$L4/analysis; [ -s $L/shader_cache_tree/index.tsv ] && { SHA=$L/analysis_win; export BSP_SHADER_CACHE_DIR=${BSP_SHADER_CACHE_DIR:-$L/shader_cache_tree}; }   # lxcache: this tree's shaders (shader_stage.sh); L4's old cache lacks most of them
printf '[d3d9]\nrenderer=2\noffscreen=1\nsync=0\nmsaa=1\nanalysis=%s\noptions=%s\nshots=%s\nshot_dir=%s\n' "$SHA" "$OPT" "${SHOTS:-120,300,600}" "$PWD/m2shots" > m2_d3d9.ini
[ -n "$M2_TRACE" ] && echo "trace=$PWD/m2_menu.rec" >> m2_d3d9.ini   # the renderer records of the run (for a Windows replay.exe golden or a record hash against a Windows boot.exe trace); private, never published
rm -f ../bsp_r4lib.log   # the renderer appends: one run per log
[ -n "$M2_PLANT" ] && { rm -rf empty_cache; mkdir -p empty_cache; export BSP_SHADER_CACHE_DIR=$PWD/empty_cache; }
env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/${M2_ICD:-lvp}_icd.json LP_NUM_THREADS=${LP:-8} G64_D3D9_INI=$PWD/m2_d3d9.ini \
    G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
    G64_ARGS="skipLogos skipTitle" G64_LIMIT=$S "$@" nice -n 10 timeout $((S + 90)) xvfb-run -a -n 200 -s "-screen 0 $(echo ${M2_RES:-1280 720} | tr " " x)x24" ../bsp_boot_rows > m2.txt 2>&1; echo "exit $?"
grep -E 'MARK|STOP|guest fault|QUIT: code|ring: |d3d9: frame|r4|gpu' m2.txt | cut -c1-200 | tail -30; ls -la m2shots
# M2 check: r3_check.py (L4's verdict: shots written, no shader cache miss, no blank shot; with M2_GOLDEN=<folder of Windows shots frame_N.png> the
# picture against the Windows golden). The out file is made from this run's log: SHOT lines from the ring's saved PNGs, misses from bsp_r4lib.log.
R=../bsp_r4lib.log; want=$(echo "${SHOTS:-120,300,600}" | tr ',' '\n' | grep -c .); got=$(grep -c 'm2shots/frame_[0-9]*.png: saved' m2.txt)
{ grep -o '[^ ]*m2shots/frame_[0-9]*\.png: saved' m2.txt | sed 's|\(.*frame_\([0-9]*\)\.png\): saved|SHOT \1 frame \2|'; echo "SUMMARY shots=$got/$want shader_cache_misses=$(grep -c 'SHADER CACHE MISS' $R)"; } > m2_out.txt
cp $R m2_r4lib.log   # the picture verdict (r3_check.py, needs PIL: big has none, no pip) runs on the main PC: m2_check.sh
grep -q 'MARK 584AE0 main menu: top page: done' m2.txt && echo "M2 main menu reached (top page)" || echo "M2 main menu NOT reached"
