#!/bin/bash
# m1_gdb.sh - on big in x64/: bsp_boot_rows under gdb (batch, hidden like m1_boot.sh); GDB_CMDS = file of gdb commands
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; cd runr
env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
    G64_ARGS="skipLogos skipTitle" G64_LIMIT=60 nice -n 10 timeout 300 gdb -batch -x "$1" ../bsp_boot_rows 2>&1 | grep -v "^\[New Thread\|^\[Thread\|libthread_db\|Using host" | tail -${2:-60}
