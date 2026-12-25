#!/bin/bash
# rt_run.sh - on big (lane ~/bsp_ci/agents/rt_vk, nice 10, hidden: SDL offscreen video, no window, no audio). Run from the lane folder
# after the rt_vk/ sources were copied there (ub.sh / scp). Steps: patched DXVK (dxvk_rt_patch.py; rebuilt only when the patch changed),
# SPIR-V of rt_shade.comp, rt_test, then the checks and the benchmark.
#   bash rt_vk/rt_run.sh [build|checks|bench|shots|all]
# Lines to read: "RT AVAIL", "RT SHADOW CHECK PASS|FAIL", "RT PLANT ... CAUGHT|MISSED", "RT OFF IDENTICAL PASS|FAIL", "RT FALLBACK ... PASS|FAIL", "RT BENCH".
set -u
L=$(cd "$(dirname "$0")/.." && pwd); R=$L/rt_vk; NB=/mnt/bspfast/bsp_native; STOCK=$NB/dxvk-native; MINE=$L/dxvk-native
export PATH=$NB/tools/bin:$NB/venv/bin:$PATH PKG_CONFIG_PATH=$NB/sdl2/lib/pkgconfig
what=${1:-all}
build() {
    if ! cmp -s $R/dxvk_rt_patch.py $L/dxvk_rt_patch.applied; then
        echo "== patched DXVK (patch changed)"
        cp $NB/src/dxvk-3.2.1/src/dxvk/dxvk_device_info.h $NB/src/dxvk-3.2.1/src/dxvk/dxvk_device_info.cpp $L/dxvk-src/src/dxvk/ || return 1
        python3 $R/dxvk_rt_patch.py $L/dxvk-src || return 1
        nice -n 10 ninja -C $L/dxvk-build -j 10 install > $L/build.log 2>&1 || { tail -20 $L/build.log; return 1; }
        cp $R/dxvk_rt_patch.py $L/dxvk_rt_patch.applied
    fi
    cd $R || return 1
    glslangValidator -V --target-env vulkan1.2 -DMODE=1 --vn spv_shadow rt_shade.comp -o rt_shadow.spv.h > glsl.log 2>&1 || { cat glsl.log; return 1; }
    glslangValidator -V --target-env vulkan1.2 -DMODE=2 --vn spv_reflect rt_shade.comp -o rt_reflect.spv.h >> glsl.log 2>&1 || { cat glsl.log; return 1; }
    nice -n 10 g++ -std=c++17 -O2 -g -Wall -Wno-format-security -Wno-unused-function -I. -I$STOCK/include/dxvk -I$NB/sdl2/include rt_test.cpp rt_vk.cpp -o rt_test \
        -L$MINE/lib/x86_64-linux-gnu -ldxvk_d3d11 -ldxvk_dxgi -L$NB/sdl2/lib -lSDL2 -ldl -Wl,-rpath,$NB/sdl2/lib > cc.log 2>&1 || { grep -E "error" cc.log | head -30; return 1; }
    grep -c warning cc.log | sed 's/^/compiler warnings: /'
}
# run with the patched (MINE) or the stock DXVK libraries; RUNPATH is not set for DXVK, LD_LIBRARY_PATH picks it
# DXVK-native 3.2.1 SDL2 WSI needs SDL video with Vulkan: a private Xvfb (xvfb-run -a -n 200, nothing on big's desktop), as m5_gpu.sh
run() { local lib=$1; shift; ( cd $R && env DXVK_LOG_LEVEL=${DXVK_LOG_LEVEL:-warn} DXVK_STATE_CACHE=0 SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json LD_LIBRARY_PATH=$lib/lib/x86_64-linux-gnu nice -n 10 timeout 300 xvfb-run -a -n 200 -s "-screen 0 640x480x24" ./rt_test "$@" ); }
checks() {
    echo "== availability"
    run $MINE probe; run $STOCK probe | sed 's/^RT AVAIL/RT AVAIL (stock DXVK)/'
    echo "== shadow silhouette"
    run $MINE check | grep -E "^RT|log: RT"
    out=$(RT_PLANT=transpose run $MINE check | grep "RT SHADOW CHECK"); echo "$out" | sed 's/^/plant transpose: /'
    case "$out" in *FAIL*) echo "RT PLANT transpose CAUGHT";; *) echo "RT PLANT transpose MISSED";; esac
    echo "== rt=off byte-identical + fallback"
    a=$(run $STOCK hash off | grep "^RT HASH"); b=$(run $MINE hash off | grep "^RT HASH"); c=$(DXVK_BSP_RT=1 run $MINE hash off | grep "^RT HASH")
    d=$(RT_PLANT=noext run $MINE hash shadows 0 | grep -E "^RT HASH|log: RT"); e=$(run $STOCK hash shadows 0 | grep -E "^RT HASH|log: RT")
    f=$(RT_PLANT=lowvram run $MINE hash shadows 0 | grep -E "^RT HASH|log: RT"); s=$(run $MINE hash shadows 0 | grep "^RT HASH")
    printf '%s\n' "stock DXVK, rt=off:            $a" "patched DXVK, rt=off:          $b" "patched + DXVK_BSP_RT=1, off:  $c" "rt=on (shadows):               $s"
    h() { echo "$1" | grep "^RT HASH" | awk '{print $5}'; }
    [ -n "$(h "$a")" ] && [ "$(h "$a")" = "$(h "$b")" ] && [ "$(h "$a")" = "$(h "$c")" ] && [ "$(h "$s")" != "$(h "$a")" ] && echo "RT OFF IDENTICAL PASS" || echo "RT OFF IDENTICAL FAIL"
    for x in "noext plant|$d" "stock DXVK|$e" "lowvram plant|$f"; do n=${x%%|*}; v=${x#*|}; echo "$v" | sed "s/^/  $n: /"
        if echo "$v" | grep -q "RT HASH shadows off" && [ "$(h "$v")" = "$(h "$a")" ] && [ "$(echo "$v" | grep -c 'RT unavailable')" = 1 ]; then echo "RT FALLBACK $n PASS (one log line, rt=off, frame = rt=off)"; else echo "RT FALLBACK $n FAIL"; fi; done
}
bench() {
    for res in "1920 1080" "2560 1440"; do
        run $MINE bench $res off 0 24 | grep "^RT BENCH"
        for m in shadows reflections; do for q in 0 1 2; do run $MINE bench $res $m $q 24 | grep -E "^RT (BENCH|BLAS|TLAS)"; done; done
    done
    for n in 96 384; do run $MINE bench 2560 1440 off 0 $n | grep "^RT BENCH"; run $MINE bench 2560 1440 shadows 1 $n | grep "^RT BENCH"; done
}
shots() { mkdir -p $R/shots; for x in "off 0" "shadows 0" "shadows 2" "reflections 1"; do set -- $x; run $MINE shot $1 $2 shots/$1_q$2.ppm | grep "^RT SHOT"; done
          $NB/venv/bin/python3 -c "
import sys,glob
from PIL import Image
for f in glob.glob('$R/shots/*.ppm'): Image.open(f).save(f[:-4]+'.png')
" 2>&1 | tail -2; ls $R/shots; }
case $what in build) build;; checks) build && checks;; bench) build && bench;; shots) build && shots;; all) build && checks && shots && bench;; esac
