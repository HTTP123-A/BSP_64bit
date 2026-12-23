#!/bin/bash
# m7_jammy.sh - plan M7 on big in x64/ (through m1_run.sh, after m7_build.sh): the package started through bsp.sh inside an Ubuntu 22.04 container
# (glibc 2.35, like pctest: image bsp-jammy-run = ubuntu:22.04 + python3, libsdl2-2.0-0, libvulkan1, mesa-vulkan-drivers; jammy/Dockerfile). No GPU in
# the container: null renderer (G64_RENDERER=0), SDL offscreen, audio dummy, no network, 14 CPUs, game data mounted read only. IJN11 60 s (G64_TEST).
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; X=$PWD; R=$L/pkgjammy; rm -rf $R; mkdir -p $R/state; cp -r $L/pkg $R/pkg || exit 1
docker image inspect bsp-jammy-run > /dev/null 2>&1 || (cd $L/jammy && docker build -q -t bsp-jammy-run .) || exit 1
nice -n 10 timeout 600 docker run --rm --network none --cpus 14 -u $(id -u):$(id -g) -v $R:/r -v $HOME/bsp_ci/game_data_b20:/game:ro bsp-jammy-run bash -c '
  echo "container: $(. /etc/os-release; echo $PRETTY_NAME), glibc $(ldd --version | head -1 | grep -o "[0-9.]*$")"
  export HOME=/r XDG_DATA_HOME=/r/state BSP_GAME_DIR=/game SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_RENDERER=0 G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0
  LD_LIBRARY_PATH=/r/pkg/lib ldd /r/pkg/bin/bsp_native | grep -c "not found" | sed "s/^/ldd not found: /"
  /r/pkg/bsp.sh --selftest | grep -v "^OK"
  BSP_RUN_DIR=/r/ijn11 BSP_SAVE_DIR=/r/ijn11/save G64_ARGS="skipLogos skipTitle" G64_TEST="mission=IJN11;play=60;end=1" G64_LIMIT=300 /r/pkg/bsp.sh > /r/ijn11.txt 2>&1; echo "ijn11: exit $?"'
python3 $X/clean/linux/boot/m5_check.py $R/ijn11.txt --play 60 --frames 780 | tail -1
