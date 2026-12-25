#!/bin/bash
# m3_input.sh - plan M3 (linux_m1, on big in x64/ through m1_run.sh, M1_EXTRA="d3d9 test"): one HIDDEN run of bsp_boot_rows (m2_build.sh) driven by an input
# script (G64_INPUT, clean/linux/boot/input_script_linux.cpp: SDL_PushEvent) - no autostart. Renderer off screen in a private Xvfb (xvfb-run -a -n 200), audio off,
# M2_ICD=nvidia (default) or lvp. PNGs: shot_every=SHOT_EVERY frames (default 120 = 2 s) into RUN/shots.
#   m3_input.sh RUN SCRIPT [LIMIT_S]       env: M3_OVERLAY_ADD=<dir> (more overlay files), M3_CHECK=1 (m3_check.py verdict, for m3_scenario.txt), G64_INPUT_PLANT=drop (key events dropped: the check must fail), M3_ARGS (game command line, default skipLogos: NOT skipTitle, the press-start screen loads the profile and with it the control bindings - with skipTitle no unit action answers)
[ -f "$(dirname "$0")/play_guard.sh" ] && { . "$(dirname "$0")/play_guard.sh" || exit 75; }   # 23.12: no hidden run while the owner plays on big (play_guard.sh; a host without the guard: go)
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; L4=$HOME/bsp_ci/agents/linux_p_l4; R=${1:?run}; SCR=$PWD/${2:?script}; S=${3:-300}
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1"
mkdir -p $R/clean && cd $R && cp $([ -f $L/replace.ini ] && echo $L || echo $HOME/bsp_ci/agents/linux_p)/replace.ini clean/replace.ini && cp ../PATCHES.tsv . && rm -rf overlay shots && mkdir -p overlay shots || exit 2
# M3_OVERLAY_ADD=<dir> (B20.11 deployzoom): its files go into the run's overlay as well (e.g. scripts/datatables of a keys_patch.py stage)
[ -n "$M3_OVERLAY_ADD" ] && { cp -r "$M3_OVERLAY_ADD"/. overlay/ || exit 2; }
P5=overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P5/options.txt
printf '[signin]\r\nmode=auto\r\n' > overlay/xlive_stub.ini
SHA=$L4/analysis; [ -s $L/shader_cache_tree/index.tsv ] && { SHA=$L/analysis_win; export BSP_SHADER_CACHE_DIR=${BSP_SHADER_CACHE_DIR:-$L/shader_cache_tree}; }   # lxcache: this tree's shaders (shader_stage.sh); L4's old cache lacks most of them
printf '[d3d9]\nrenderer=2\noffscreen=1\nsync=0\nmsaa=1\nanalysis=%s\noptions=%s\nshot_every=%s\nshot_dir=%s\n' "$SHA" "$OPT" "${SHOT_EVERY:-120}" "$PWD/shots" > d3d9.ini
rm -f ../bsp_r4lib.log; t0=$(date +%s)
env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/${M2_ICD:-nvidia}_icd.json LP_NUM_THREADS=8 G64_D3D9_INI=$PWD/d3d9.ini \
    G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
    G64_ARGS="${M3_ARGS:-skipLogos}" G64_INPUT=$SCR G64_LIMIT=$S nice -n 10 timeout $((S + 90)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" ../bsp_boot_rows > boot.txt 2>&1
echo "exit $? after $(( $(date +%s) - t0 )) s"
grep -aE 'INPUT (script|key|down|up|move|at|click|mark|state|clock|end)|STOP|guest fault|QUIT: code|MISSION' boot.txt | cut -c1-200 | tail -${M3_TAIL:-60}
echo "shots: $(ls shots | wc -l)"
# the M3 verdict (m3_scenario.txt runs): M3_CHECK=1; with G64_INPUT_PLANT=drop the check must fail: CAUGHT / MISSED
if [ -n "$M3_CHECK" ]; then python3 ../clean/linux/boot/m3_check.py boot.txt; rc=$?
  [ -n "$G64_INPUT_PLANT" ] && { [ $rc != 0 ] && echo "M3 PLANT CAUGHT ($G64_INPUT_PLANT: key events dropped, the check fails)" || echo "M3 PLANT MISSED ($G64_INPUT_PLANT)"; }; fi
