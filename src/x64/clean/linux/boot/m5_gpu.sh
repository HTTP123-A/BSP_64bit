#!/bin/bash
# m5_gpu.sh - plan M5 with the renderer (linux_m1, on big in x64/ through m1_run.sh with M1_EXTRA="d3d9 test"): one mission run of bsp_boot_rows built by
# m2_build.sh, the linked test driver (G64_TEST) plays it; the DX11 renderer runs OFF SCREEN (d3d9.ini offscreen=1, no swap chain) in a private Xvfb
# (xvfb-run -a -n 200: nothing reaches big's desktop), audio off. M2_ICD=nvidia (default here): big's RTX 3080; lvp: lavapipe.
#   m5_gpu.sh RUN MISSION PLAY_S [LIMIT_S]     env: SHOT_CLOCK (s of mission time between PNGs, default 30), SHOTS (frame numbers)
# Result: RUN/boot.txt, RUN/shots/frame_N_clockT.png (T = mission clock x10), m5_check.py verdict + frame time lines of the ring and the driver.
[ -f "$(dirname "$0")/play_guard.sh" ] && { . "$(dirname "$0")/play_guard.sh" || exit 75; }   # 23.12: no hidden run while the owner plays on big (play_guard.sh; a host without the guard: go)
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; L4=$HOME/bsp_ci/agents/linux_p_l4; R=${1:?run}; M=${2:-IJN11}; P=${3:-300}; S=${4:-900}
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1${M5_OPT_EXTRA:+,$M5_OPT_EXTRA}"   # the Windows golden options (m2_boot.sh); M5_OPT_EXTRA (rt_vk): more renderer options
mkdir -p $R/clean && cd $R && cp $([ -f $L/replace.ini ] && echo $L || echo $HOME/bsp_ci/agents/linux_p)/replace.ini clean/replace.ini && cp ../PATCHES.tsv . && rm -rf overlay shots && mkdir -p overlay shots || exit 2
P5=overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P5/options.txt
SHA=$L4/analysis; [ -s $L/shader_cache_tree/index.tsv ] && { SHA=$L/analysis_win; export BSP_SHADER_CACHE_DIR=${BSP_SHADER_CACHE_DIR:-$L/shader_cache_tree}; }   # lxcache: this tree's shaders (shader_stage.sh); L4's old cache lacks most of them
printf '[d3d9]\nrenderer=2\noffscreen=1\nsync=0\nmsaa=1\nanalysis=%s\noptions=%s\nshots=%s\nshot_clock=%s\nshot_dir=%s\n' "$SHA" "$OPT" "${SHOTS:-}" "${SHOT_CLOCK:-30}" "$PWD/shots" > d3d9.ini
rm -f ../bsp_r4lib.log
[ -n "$M5_GPU_PLANT" ] && { rm -rf empty_cache; mkdir -p empty_cache; export BSP_SHADER_CACHE_DIR=$PWD/empty_cache; }   # plant: no shader cache (as m2_boot.sh M2_PLANT): the GPU check must fail
t0=$(date +%s)
env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/${M2_ICD:-nvidia}_icd.json LP_NUM_THREADS=8 G64_D3D9_INI=$PWD/d3d9.ini \
    G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
    G64_ARGS="${M5_ARGS:-skipLogos skipTitle}" G64_TEST="mission=$M;play=$P;end=1" G64_LIMIT=$S nice -n 10 timeout $((S + 90)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" ../bsp_boot_rows > boot.txt 2>&1
echo "exit $? after $(( $(date +%s) - t0 )) s"; cp ../bsp_r4lib.log r4lib.log 2>/dev/null
grep -aE 'MISSION (start|loaded|RESULT|played)|STOP|guest fault|QUIT: code|SHADER CACHE MISS' boot.txt | cut -c1-240 | tail -40
grep -a 'ring: frame .*mission clock' boot.txt | awk 'NR%5==0' | cut -c1-240 | tail -14
echo "shots: $(ls shots | wc -l) ($(ls shots | tr '\n' ' ' | cut -c1-300))"; echo "shader cache misses: $(grep -c 'SHADER CACHE MISS' r4lib.log 2>/dev/null)"
python3 ../clean/linux/boot/m5_check.py boot.txt --play $P --frames ${M5_FRAMES:-$(( P * 13 ))}; mc=$?
# GPU check: the mission check passes, a PNG every SHOT_CLOCK s of mission time (P / SHOT_CLOCK: clock 0 .. P - SHOT_CLOCK), no shader cache miss, no blank PNG (< 100 KB)
ns=$(ls shots/*_clock*.png 2>/dev/null | wc -l); want=$(( P / ${SHOT_CLOCK:-30} )); miss=$(grep -c 'SHADER CACHE MISS' r4lib.log 2>/dev/null); blank=$(find shots -name '*.png' -size -100k | wc -l)
fr=$(grep -a 'ring: frame .*mission clock' boot.txt | sed -n 's/.* \([0-9.]*\) ms a frame, slowest \([0-9.]*\), \([0-9.]*\) ms of it in the renderer.*/\1 \2 \3/p' | awk '{n++; a+=$1; if ($2>w) w=$2; r+=$3} END {if (n) printf "mean %.2f ms a frame, slowest %.1f ms, renderer %.2f ms a frame (%d ring lines)", a/n, w, r/n, n}')
if [ $mc = 0 ] && [ $ns -ge $want ] && [ "${miss:-0}" = 0 ] && [ $blank = 0 ]; then echo "M5 GPU PASS: $ns shots, 0 shader cache misses, $fr"; else echo "M5 GPU FAIL: mission check $mc, shots $ns/$want, shader cache misses ${miss:-?}, blank $blank; $fr"; fi
