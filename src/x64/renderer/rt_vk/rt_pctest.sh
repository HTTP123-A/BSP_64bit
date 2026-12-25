#!/bin/bash
# rt_pctest.sh - RT phase 4: the RT renderer on pctest (RTX 2080 Ti, Ubuntu 22.04, glibc 2.35), hidden (private Xvfb), audio off, nice 10.
#   build  (big, in x64/ of the rt_vk lane, after m2_build.sh): bsp_boot_rows linked again for 22.04 (glibc235_shim.c of linux_m1's m7, libstdc++ /
#          libgcc static, no rpath) + linux_m1's package DXVK (3.2.1 + the BSP RT patch, shim-linked: ~/bsp_ci/agents/lxm1/pkg/lib, copied, read only)
#          + this lane's guest / ini / replace.ini / PATCHES.tsv + L4's shaders and the package's shader cache -> $L/pct, then rsync to pctest
#          ~/bsp_ci/agents/rt_vk/pct (through big: pctest is reached from big only).
#   run NAME MISSION OPTIONS [PLAY_S]  (pctest, in ~/bsp_ci/agents/rt_vk): one m5_gpu.sh-like run, game data $RT_BASE (read only).
#   runs [names]  (pctest): the measurement set below; prints the m5 verdict, VRAM, the RT lines.
#   RT_MCHECK=1: glibc's checking malloc (libc_malloc_debug, glibc.malloc.check=3: no tcache, heap checked on every call, abort at the first bad one)
#   RT_GDB=1: the game under gdb (signals passed through; on SIGABRT / SIGSEGV that kills it: backtraces of every thread into gdb_bt.txt)
L=$HOME/bsp_ci/agents/rt_vk; L4=$HOME/bsp_ci/agents/linux_p_l4
case "$1" in
build)
    set -e; P=$L/pct; rm -rf $P; mkdir -p $P/bin $P/lib $P/game/clean $P/game/analysis o
    DXVK=$L/dxvk-native
    nice -n 10 gcc -std=c11 -O2 -fPIC -fvisibility=hidden -c renderer/rt_vk/glibc235_shim.c -o o/glibc235_shim.o
    rm -f bsp_boot_rows; R4_OWN=1 DXVK=$DXVK M2_RPATH= M2_LINK_EXTRA="$PWD/o/glibc235_shim.o -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf" \
        bash clean/linux/boot/m2_build.sh > pct_build.txt 2>&1 || { tail -5 pct_build.txt; exit 1; }
    cp bsp_boot_rows $P/bin/bsp_native; rm -f bsp_boot_rows; R4_OWN=1 DXVK=$DXVK bash clean/linux/boot/m2_build.sh > /dev/null 2>&1   # the lane's own binary again
    cp $HOME/bsp_ci/agents/lxm1/pkg/lib/* $P/lib/; cp -r $HOME/bsp_ci/agents/lxm1/pkg/shader_cache $P/
    cp $L/bsp_guest.exe $L/bsp_ultra.ini PATCHES.tsv $P/game/; cp $HOME/bsp_ci/agents/linux_p/replace.ini $P/game/clean/
    cp -r $L4/analysis/shaders_bin $L4/analysis/shaders_sm5 $P/game/analysis/
    cp clean/linux/boot/m5_check.py renderer/rt_vk/rt_pctest.sh $P/; sed -i 's/\r$//' $P/rt_pctest.sh
    g=$(objdump -T $P/bin/bsp_native $P/lib/*.so* | grep -o 'GLIBC_2\.[0-9]*' | sort -t. -k2 -n -u | tail -1)
    echo "pct package: $(du -sh $P | cut -f1), newest glibc symbol $g"
    [ "$g" = GLIBC_2.35 ] || [ "$(echo $g | cut -d. -f2)" -lt 35 ] || { echo "PCT BUILD FAILED: needs $g"; exit 1; }
    ssh -o BatchMode=yes pctest 'mkdir -p ~/bsp_ci/agents/rt_vk'
    nice -n 10 rsync -a --delete $P/ pctest:bsp_ci/agents/rt_vk/pct/ && echo "pct package on pctest";;
run)
    n=$2; M=$3; O=$4; PL=${5:-70}; S=300; P=$L/pct; R=$L/run_$n; BASE=${RT_BASE:-$HOME/bsp_ci/game_data_b20}
    [ -d "$BASE/scripts" ] || { echo "no game data at $BASE"; exit 2; }
    OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,msaa=4,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1${O:+,$O}"
    rm -rf $R; mkdir -p $R/clean $R/shots && cd $R && cp $P/game/clean/replace.ini clean/ && cp $P/game/PATCHES.tsv . || exit 2
    P5=overlay/user_folders/csidl_5/Battlestations-Pacific; mkdir -p $P5
    printf 'Language englishauthentic\r\nFullscreen 0\r\nResolution 1280 720\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 0\r\nFirewall 0\r\nHardwareReported 1\r\n' > $P5/options.txt
    printf '[d3d9]\nrenderer=2\noffscreen=1\nsync=0\nmsaa=1\nanalysis=%s\noptions=%s\nshots=3734\nshot_clock=30\nshot_dir=%s\n' "$P/game/analysis" "$OPT" "$PWD/shots" > d3d9.ini
    ( while sleep 2; do nvidia-smi --query-compute-apps=pid,used_memory --format=csv,noheader 2>/dev/null; done ) > vram.txt & vp=$!
    env LD_LIBRARY_PATH=$P/lib BSP_SHADER_CACHE_DIR=$P/shader_cache SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
        G64_HOME=$R/ G64_GUEST=$P/game/bsp_guest.exe G64_D3D9_INI=$PWD/d3d9.ini G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_INI=$P/game/bsp_ultra.ini \
        G64_BASE=$BASE G64_OVERLAY=$PWD/overlay G64_ARGS="skipLogos skipTitle" G64_TEST="mission=$M;play=$PL;end=1" G64_LIMIT=$S \
        ${RT_MCHECK:+LD_PRELOAD=/usr/lib/x86_64-linux-gnu/libc_malloc_debug.so.0 GLIBC_TUNABLES=glibc.malloc.check=3} \
        nice -n 10 timeout $((S + 90)) xvfb-run -a -n 200 -s "-screen 0 1280x720x24" \
        ${RT_GDB:+gdb -q -batch -ex "set pagination off" -ex "handle all nostop noprint pass" -ex "handle SIGABRT stop print nopass" -ex run -ex "info threads" -ex "thread apply all bt 30" --args} $P/bin/bsp_native > boot.txt 2>&1
    echo "exit $?"; kill $vp 2>/dev/null
    grep -aqE "SIGABRT|invalid pointer|corrupted|double free" boot.txt && { echo "ABORT seen:"; grep -aE -m3 "SIGABRT|invalid pointer|corrupted|double free" boot.txt; awk '/^Thread [0-9]+ /,0' boot.txt > gdb_bt.txt; echo "backtraces: $(grep -c '^#' gdb_bt.txt) frames in $PWD/gdb_bt.txt"; }
    python3 $P/m5_check.py boot.txt --play $PL --frames $(( PL * 13 )) | tail -1
    grep -a 'ring: frame .*mission clock' boot.txt | sed -n 's/.* \([0-9.]*\) ms a frame, slowest \([0-9.]*\), \([0-9.]*\) ms of it in the renderer.*/\1 \2 \3/p' \
        | awk '{n++; a+=$1; if ($2>w) w=$2; r+=$3} END {if (n) printf "mean %.2f ms a frame, slowest %.1f ms, renderer %.2f ms a frame (%d ring lines)\n", a/n, w, r/n, n}'
    echo "VRAM max $(grep -oE '[0-9]+ MiB' vram.txt | tr -d ' MiB' | sort -n | tail -1) MiB"
    grep -hE "RT on|RT probe|RT unavailable|unavailable|RT GAME|RT DISTANCE|last 600|RT CPU|RT RACE" bsp_r4lib.log 2>/dev/null | cut -c15-460 | tail -8;;
runs)
    shift; want=" ${*:-} "
    for r in "u_off USN05 rt=0,gpu_file=gpu.csv" "u_q0 USN05 rt=1,rt_check=3734" "u_q1 USN05 rt=1,rt_q=1" "i_off IJN11 rt=0" "i_q0 IJN11 rt=1,rt_check=1500" \
             "i_q1 IJN11 rt=1,rt_q=1" "i_plt IJN11 rt=1,rt_check=1500,rt_plant=1" "i_q0w0 IJN11 rt=1,rt_worker=0" "i_q1w0 IJN11 rt=1,rt_q=1,rt_worker=0" \
             "i_race IJN11 rt=1,rt_check=1500,rt_plant=4" "i_chk IJN11 rt=1,rt_check=1500" \
             "i_ef0 IJN11 rt=1,rt_eflush=0" "i_ef2 IJN11 rt=1,rt_eflush=2" "i_ef3 IJN11 rt=1,rt_eflush=3" "i_dyn1 IJN11 rt=1,rt_dyn=1" "i_chkd1 IJN11 rt=1,rt_check=1500,rt_dyn=1"; do
        set -- $r; [ "$want" != "  " ] && [[ "$want" != *" $1 "* ]] && continue
        echo "== $1 $2 $3"; bash $L/pct/rt_pctest.sh run $1 $2 $3
    done;;
*) echo "rt_pctest.sh build | run NAME MISSION OPTIONS [PLAY_S] | runs [names]"; exit 2;;
esac
