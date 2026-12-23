#!/bin/bash
# m6_gdb.sh - linux_m5 on big in x64/: one hidden mission run under gdb (batch). m6_gdb.sh RUN MISSION PLAY GDBFILE [extra test keys]
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm5}; R=$1; M=$2; P=$3; G=$PWD/$4; X=${5:-}
mkdir -p $R/clean && cd $R && cp $([ -f $L/replace.ini ] && echo $L || echo $HOME/bsp_ci/agents/linux_p)/replace.ini clean/replace.ini && cp ../PATCHES.tsv . || exit 2
[ "${KEEP:-0}" = 1 ] || { rm -rf overlay; mkdir -p overlay; }; P5=overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5
[ -f $P5/options.txt ] || printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P5/options.txt
[ -n "${M5_USER:-}" ] && cp -r "$M5_USER"/. overlay/
env SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=offscreen G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$L/bsp_ultra.ini G64_BASE=${M1_BASE:-$HOME/bsp_ci/game_data_b20} G64_OVERLAY=$PWD/overlay \
    G64_ARGS="skipLogos skipTitle" G64_TEST="mission=$M;play=$P;end=1${X:+;$X}" G64_LIMIT=${G64_LIMIT:-400} nice -n 10 timeout ${GDB_TIMEOUT:-900} gdb -batch -x "$G" ../bsp_boot_rows > gdb.txt 2>&1
grep -v "^\[New Thread\|^\[Thread\|libthread_db\|Using host" gdb.txt | grep -av "Enter$" > gdb_clean.txt; grep -a "WATCH\|^#\|MISSION game state\|MISSION loaded\|lua: CKPT\|guest fault" gdb_clean.txt | cut -c1-200 | head -${GDB_LINES:-120}
