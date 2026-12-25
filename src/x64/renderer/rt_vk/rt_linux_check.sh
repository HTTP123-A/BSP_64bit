#!/bin/bash
# rt_linux_check.sh - the Linux side of a change in rt_vk/ or bsp_r4host_rt.inl, on pctest (RTX 2080 Ti), without a game build.
#   main PC (Git Bash):  bash rt_linux_check.sh            sends this worktree's renderer sources, then runs "make" there
#   pctest:              make  = SPIR-V of rt_shade.comp (MODE 1, 2), rt_vk.cpp + rt_test.cpp built, r4core.cpp (host with bsp_r4host_rt.inl)
#                        compiled; rt_test on the GPU, hidden (private Xvfb from :200, no audio): probe, check, paths, plants, offpixels
# Uses the headers and glslang of ~/bsp_ci/agents/rtlow (read only) and the patched DXVK of ~/bsp_ci/agents/rt_vk/pct. RLC_NORUN=1: build only.
# Last line: "RT LINUX CHECK PASS|FAIL <what>".
W=bsp_ci/agents/rtwin; S="ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=30"
if [ "$1" != make ]; then
  R="$(cd "$(dirname "$0")/../../../.." && pwd)"; read J _ < "${G:-C:/BSP/g2d_wt}/out/a40_ssh.txt" || { echo "INFRA: no a40_ssh.txt (jump host)"; exit 2; }
  tar -C "$R/src" -cz --exclude=tests --exclude=replay --exclude='*.lib' --exclude='*.dll' --exclude='*.spv.h' x64/renderer shared | $S $J "$S pctest 'mkdir -p ~/$W && cd ~/$W && rm -rf src && mkdir src && tar -C src -xzmf - && sed -i s/\\\\r\$// src/x64/renderer/rt_vk/*.sh'" || { echo "RT LINUX CHECK FAIL sync"; exit 1; }
  $S $J "$S pctest 'RLC_NORUN=$RLC_NORUN bash ~/$W/src/x64/renderer/rt_vk/rt_linux_check.sh make'"; exit
fi
cd ~/$W || exit 2; RL=$HOME/bsp_ci/agents/rtlow; D=$RL/harness/dep; L=$RL/lane; LIB=$HOME/bsp_ci/agents/rt_vk/pct/lib; bad=
rm -rf x && mkdir -p x/x64 lib && cp -r src/x64/renderer x/x64/renderer && cp -r $L/l4/shared x/shared && cp -r src/shared/. x/shared/ && ln -s $L/l4/gen x/gen && for d in clean d3d9 runtime imports; do ln -s $L/l4/x64/$d x/x64/$d; done; cd x
RV=x64/renderer/rt_vk
for m in "1 shadow" "2 reflect"; do set -- $m; $D/glslang.sh -V --target-env vulkan1.2 -DMODE=$1 --vn spv_$2 $RV/rt_shade.comp -o $RV/rt_$2.spv.h > ../glsl$1.log 2>&1 || { bad="$bad glsl$1"; head -8 ../glsl$1.log; }; done
[ -z "$bad" ] && echo "SPIR-V: both modes ok"
ln -sf $LIB/libdxvk_d3d11.so.0 ../lib/libdxvk_d3d11.so; ln -sf $LIB/libdxvk_dxgi.so.0 ../lib/libdxvk_dxgi.so; ln -sf /lib/x86_64-linux-gnu/libSDL2-2.0.so.0 ../lib/libSDL2.so
# g++ crashes at random on pctest under load (rt_lane_pctest.sh): an internal compiler error is tried again, up to 4 times
cc() { local o=$1 k; shift; for k in 1 2 3 4; do nice -n 10 g++ -std=c++17 -w "$@" 2> ../$o.log && { echo "$o: ok"; return 0; }; grep -q "internal compiler error\|Segmentation" ../$o.log || break; done; grep -E "error" ../$o.log | head -12; return 1; }
I="-I$RV -I$D/vk -I$D/dxvk-native/include/dxvk -I$D/sdl2/include"
cc rt_test -O2 -g1 $I $RV/rt_test.cpp $RV/rt_vk.cpp -o ../rt_test -L../lib -ldxvk_d3d11 -ldxvk_dxgi -lSDL2 -ldl -Wl,-rpath,$LIB & a=$!
cc host_r4core -fsyntax-only -fno-strict-aliasing -Ix64/renderer/src/host_dx11 -Ix64/renderer/linux -include win_shim.h -I$L/dxvk/include/dxvk -Ix64/renderer/src -I. -Ix64/clean/gen_src/modules/ocean/include -Igen -I$L/vkh -DBSP_R4_LIB x64/renderer/r4core.cpp & b=$!
wait $a || bad="$bad rt_test"; wait $b || bad="$bad host"; cd ..
if [ -z "$bad" ] && [ -z "$RLC_NORUN" ]; then
  echo "GPU: $(nvidia-smi --query-gpu=name,utilization.gpu,memory.used --format=csv,noheader); games running: $(pgrep -c bsp_native)"
  t() { env DXVK_LOG_LEVEL=none DXVK_STATE_CACHE=0 SDL_VIDEODRIVER=x11 SDL_AUDIODRIVER=dummy VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json LD_LIBRARY_PATH=$LIB nice -n 10 timeout 280 xvfb-run -a -n 200 -s "-screen 0 640x480x24" ./rt_test "$@" 2>&1; }
  for c in "probe|^RT AVAIL yes" "check|^RT SHADOW CHECK PASS" "paths|^RT PATHS PASS" "plants|^RT PLANTS PASS" "offpixels|^RT OFF AFTER RT PASS"; do
    t ${c%%|*} > out_${c%%|*}.txt; grep -E "^ *(plant[a-z: ]*)?RT (AVAIL|SHADOW|PATH|PLANT|OFF)|INFRA" out_${c%%|*}.txt; grep -qE "${c#*|}" out_${c%%|*}.txt || bad="$bad ${c%%|*}"; done
fi
[ -z "$bad" ] && echo "RT LINUX CHECK PASS${RLC_NORUN:+ (build only)}" || { echo "RT LINUX CHECK FAIL$bad"; exit 1; }
