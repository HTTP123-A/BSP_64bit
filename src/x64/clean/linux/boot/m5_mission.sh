#!/bin/bash
# m5_mission.sh - linux_m5 (plan M5/M6) on big in x64/ (run through m1_run.sh with LB_NAME=lxm5): one HIDDEN mission run of bsp_boot_rows with the linked test
# driver (G64_TEST): null renderer, SDL offscreen, audio dummy, live.ini sound/window 0; game folder G64_BASE (read only), writes into RUN/overlay.
#   m5_mission.sh RUN MISSION PLAY_S [LIMIT_S] [extra test keys ';' separated, e.g. resume=1] [KEEP=1: keep RUN/overlay (the profile of an earlier run)]
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; R=${1:?run}; M=${2:-IJN11}; P=${3:-300}; S=${4:-900}; X=${5:-}
mkdir -p $R/clean && cd $R && cp $([ -f $L/replace.ini ] && echo $L || echo $HOME/bsp_ci/agents/linux_p)/replace.ini clean/replace.ini && cp ../PATCHES.tsv . || exit 2
[ "${KEEP:-0}" = 1 ] || { rm -rf overlay; mkdir -p overlay; }
P5=overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5
[ -f $P5/options.txt ] || printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P5/options.txt
# signed in from the start ([signin] mode=auto of imports/imp_xlive.cpp). Needed without skipTitle: with the default mode=alter (M5_SIGNIN=alter) nobody
# presses Start, XShowSigninUI is never called and the run waits at the press-start screen until the limit (checked 22/12: 300 s, QUIT 99)
[ -f overlay/xlive_stub.ini ] || printf '[signin]\r\nmode=%s\r\n' "${M5_SIGNIN:-auto}" > overlay/xlive_stub.ini
[ -n "${M5_USER:-}" ] && cp -r "$M5_USER"/. overlay/   # test files at their game-folder paths (what a package's BSP64/user/ holds), e.g. scripts/missions/... with the checkpoint tail
T="mission=$M;play=$P;end=${M5_END:-1}${X:+;$X}"; echo "test keys: $T"
t0=$(date +%s)
env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
    G64_ARGS="${M5_ARGS:-skipLogos skipTitle}" G64_TEST="$T" G64_LIMIT=$S $M5_ENV nice -n 10 timeout $((S + 60)) ../bsp_boot_rows > boot.txt 2>&1; echo "exit $? after $(( $(date +%s) - t0 )) s"
grep -aE 'MISSION|test:|STOP|unhandled|guest fault|QUIT|gstop' boot.txt | cut -c1-260 | tail -${M5_TAIL:-40}
[ "${M5_CHECK:-1}" = 1 ] && python3 ../clean/linux/boot/m5_check.py boot.txt --play $P --frames ${M5_FRAMES:-$(( P * 13 ))}   # plan M5: 300 s -> 3900 frames
