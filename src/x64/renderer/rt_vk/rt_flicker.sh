#!/bin/bash
# rt_flicker.sh - builds and runs rt_flicker.cpp (the RT shadow flicker check) on pctest (RTX 2080 Ti), hidden: private Xvfb, no audio, nice 10.
#   main PC (Git Bash):  rt_flicker.sh send [TAG] [REF]   sources of REF (default: the working tree as it is; HEAD, a commit...) to pctest, folder src_TAG
#                        rt_flicker.sh on TAG CMD...      CMD on pctest in src_TAG (build | run | gate | plants | lag | time | all | any rt_flicker words)
#   pctest:              the same script inside src_TAG:  rt_flicker.sh build ; rt_flicker.sh all
# "all" = gate + the four plants (noise, bias under the surface, huge bias, frozen history) + times; last line: RT FLICKER CHECK PASS|FAIL. PASS needs the gate to pass and every plant to be CAUGHT.
# What the host decides (history format, lowest quality with history, rt_alpha / rt_bias / rt_biasd / rt_far defaults) is read from the tree's
# bsp_r4host_rt.inl / bsp_r4host.cpp at build time, so the check follows the renderer; RTF_DEFS="-D..." adds or overrides.
set -u
H="$(cd "$(dirname "$0")" && pwd)"; BASE=bsp_ci/agents/rtlow/harness
JUMP=${RTF_JUMP:-$(grep -m1 win4060 /c/BSP/g2d_wt/out/win4060_ssh.txt 2>/dev/null | cut -d' ' -f1)}
FILES="rt_vk/rt_flicker.cpp rt_vk/rt_flicker.sh rt_vk/rt_vk.cpp rt_vk/rt_vk.h rt_vk/rt_shade.comp rt_vk/rt_test_dxbc.h src/host_dx11/rt_compose_dxbc.h src/host_dx11/bsp_r4host_rt.inl src/host_dx11/bsp_r4host.cpp"
far() { ssh -o BatchMode=yes "$JUMP" "ssh -o BatchMode=yes pctest '$1'"; }
case "${1:-}" in
send) T=${2:-work}; REF=${3:-}; cd "$H/.." || exit 2
    if [ -n "$REF" ]; then   # the renderer of REF, this harness
        D=$(mktemp -d); for f in $FILES; do mkdir -p "$D/$(dirname $f)"; case $f in rt_vk/rt_flicker.*) cp $f "$D/$f";; *) git show "$REF:./$f" > "$D/$f" || exit 2;; esac; done
        tar -C "$D" -czf - .; rm -rf "$D"
    else tar -czf - $FILES; fi | far "mkdir -p $BASE/src_$T && tar -C $BASE/src_$T -xzmf - && sed -i s/\\\\r\$// $BASE/src_$T/rt_vk/rt_flicker.sh" && echo "sent $T (${REF:-working tree})"; exit;;
on) T=$2; shift 2; far "bash $BASE/src_$T/rt_vk/rt_flicker.sh $*"; exit;;
esac
R="$(cd "$H/.." && pwd)"; D=$HOME/$BASE/dep; LIB=${RTF_DXVK:-$HOME/bsp_ci/agents/rt_vk/pct/lib}; cd "$H" || exit 2
build() {
    [ -s rt_shadow.spv.h ] && [ rt_shadow.spv.h -nt rt_shade.comp ] || { $D/glslang.sh -V --target-env vulkan1.2 -DMODE=1 --vn spv_shadow rt_shade.comp -o rt_shadow.spv.h > glsl.log && $D/glslang.sh -V --target-env vulkan1.2 -DMODE=2 --vn spv_reflect rt_shade.comp -o rt_reflect.spv.h >> glsl.log; } || { cat glsl.log; return 1; }
    local I=$R/src/host_dx11/bsp_r4host_rt.inl C=$R/src/host_dx11/bsp_r4host.cpp fmt minq g
    fmt=$(grep -oE 'h\.Format = DXGI_FORMAT_[A-Z0-9_]+' $I | head -1 | awk '{print $3}'); g() { grep -oE "get\(\"$1\", [0-9]+\)" $C | head -1 | grep -oE '[0-9]+\)' | tr -d ')'; }
    grep -E 'g_temporal = g_rtOpt\.temporal' $I | grep -q 'g_q >= 1' && minq=1 || minq=0
    [ -n "$fmt" ] && [ -n "$(g rt_alpha)" ] && [ -n "$(g rt_bias)" ] && [ -n "$(g rt_biasd)" ] && [ -n "$(g rt_far)" ] || { echo "RT FLICKER INFRA: host settings not found in the tree"; return 2; }
    local rel=0; grep -q "relative to this frame's eye" $I && rel=1
    local ray=0; grep -q "f.camRel = true" $I && ray=1
    local DEF=(-DRTF_CB_REL=$rel -DRTF_RAY_REL=$ray -DRTF_HIST_FMT=$fmt -DRTF_TEMPORAL_MINQ=$minq -DRTF_ALPHA_PCT=$(g rt_alpha) -DRTF_FAR=$(g rt_far).f "-DRTF_BIAS=\"$(awk "BEGIN{printf \"%g,%g\", $(g rt_bias)/100, $(g rt_biasd)/100000}")\"" ${RTF_DEFS:-})
    mkdir -p lib; ln -sf $LIB/libdxvk_d3d11.so.0 lib/libdxvk_d3d11.so; ln -sf $LIB/libdxvk_dxgi.so.0 lib/libdxvk_dxgi.so; ln -sf /lib/x86_64-linux-gnu/libSDL2-2.0.so.0 lib/libSDL2.so
    local X="-std=c++17 -O2 -g1 -w -I. -I../src/host_dx11 -I$D/vk -I$D/dxvk-native/include/dxvk -I$D/sdl2/include" a b
    nice -n 10 g++ $X -c rt_vk.cpp -o rt_vk.o 2> cc1.log & a=$!
    nice -n 10 g++ $X "${DEF[@]}" -c rt_flicker.cpp -o rt_flicker.o 2> cc2.log & b=$!
    wait $a && wait $b && nice -n 10 g++ rt_flicker.o rt_vk.o -o rt_flicker -Llib -ldxvk_d3d11 -ldxvk_dxgi -lSDL2 -ldl -Wl,-rpath,$LIB 2> ld.log || { grep -hE "error|undefined" cc1.log cc2.log ld.log | head -20; return 1; }
    echo "RT FLICKER BUILT ${DEF[*]}"
}
x() { env DXVK_LOG_LEVEL=none DXVK_STATE_CACHE=0 SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json LD_LIBRARY_PATH=$LIB nice -n 10 timeout 280 xvfb-run -a -n 200 -s "-screen 0 640x480x24" ./rt_flicker "$@"; }
busy() { echo "GPU before: $(nvidia-smi --query-gpu=name,utilization.gpu,memory.used --format=csv,noheader); other games: $(pgrep -c bsp_native)"; }
times() { busy; for r in "1920 1080" "2560 1440"; do for q in q0 q1 q2; do x time $r $q | grep "^RT TIME"; done; done; }   # (xvfb-run joins stderr into stdout)
plants() { local p; for p in noise bias bigbias frozen; do x gate --plant $p 2>/dev/null | grep "FLICKER GATE" & done; wait; }
case "${1:-all}" in
build) build;; time) shift; [ $# -gt 0 ] && x time "$@" || times;; plants) plants;;
all) [ -x rt_flicker ] || build || exit 2; x gate 2>/dev/null > gate.txt; cat gate.txt; plants > plants.txt; cat plants.txt; times
    grep -q "^FLICKER GATE PASS" gate.txt && [ "$(grep -c "PLANT .* CAUGHT" plants.txt)" = 4 ] && echo "RT FLICKER CHECK PASS" || { echo "RT FLICKER CHECK FAIL"; exit 1; };;
*) x "$@";;
esac
