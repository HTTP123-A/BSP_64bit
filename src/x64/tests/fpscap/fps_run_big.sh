#!/bin/bash
# fps_run_big.sh RUN MISSION PLAY_S FPS  - fpscap lane on big (~/bsp_ci/agents/fpscap, x64/bsp_boot_rows + bsp_guest.exe hard-linked from lxm5): one hidden
# M5 mission run (null renderer, SDL offscreen, audio dummy) with the xlive limiter at FPS (0 = none). PACE=0: the null device's own 60 Hz pacing
# ([d3d9] frames_per_second) off, else it caps at 60 whatever FPS says. Judge: python3 fps_judge.py RUN/boot.txt
A=$HOME/bsp_ci/agents/fpscap; X=$A/x64; R=$X/${1:?run}; M=${2:-JM05}; P=${3:-100}; F=${4:-60}; S=$((P*3+120))
mkdir -p $R/clean && cd $R && cp $HOME/bsp_ci/agents/linux_p/replace.ini clean/replace.ini && cp $X/PATCHES.tsv . || exit 2
rm -rf overlay; P5=overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5
printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P5/options.txt
printf '[signin]\r\nmode=auto\r\n[limiter]\r\nfps=%s\r\n' "$F" > overlay/xlive_stub.ini
printf "[d3d9]\r\nrenderer=0\r\nframes_per_second=%s\r\n" "${PACE:-60}" > d3d9.ini
T="mission=$M;play=$P;end=1"; t0=$(date +%s)
env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_D3D9_INI=$R/d3d9.ini G64_INI=$A/bsp_ultra.ini G64_BASE=$HOME/bsp_ci/game_data_b20 G64_OVERLAY=$PWD/overlay \
    G64_ARGS="skipLogos skipTitle" G64_TEST="$T" G64_LIMIT=$S nice -n 10 timeout $((S + 60)) $X/bsp_boot_rows > boot.txt 2>&1; echo "$1 fps=$F exit $? after $(( $(date +%s) - t0 )) s"
grep -a 'limiter\|MISSION played\|MISSION RESULT\|MISSION first' boot.txt | cut -c1-230
