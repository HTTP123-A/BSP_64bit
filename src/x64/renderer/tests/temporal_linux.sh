#!/bin/bash
# temporal_linux.sh - taa 22/12: the temporal renderer on big's RTX 3080 (Linux, DXVK-native), hidden: own lane ~/bsp_ci/agents/taa (a copy of
# lxm1's built lane; lxm1 and linux_p_l4 are only read), Xvfb + offscreen renderer, audio off. Run from the repository root on Windows:
#   GEN=<folder with temporal/*.h from fxc> bash src/x64/renderer/tests/temporal_linux.sh [MISSION] [PLAY_S] [OPTS]
# DLSS=1: build with the NVIDIA SDK of big (~/bsp_ci/thirdparty/dlss, outside git; libnvsdk_ngx.a merged into r4core.o) and run on the DXVK
# of this lane (~/bsp_ci/agents/taa/dxvk_nvx: DXVK 3.2.1 + the DXVK_NATIVE_NVX patch, so NGX gets VK_NVX_binary_import / image_view_handle).
# The Linux renderer is L4's port of the host (linux_p_l4/x64/renderer: win_shim, shader cache instead of D3DCompile); this tree's renderer does
# not compile there as it is (WIC, wide paths). So: L4's renderer + THIS branch's diff of bsp_r4host.cpp (patch) + bsp_r4host_temporal.inl +
# temporal/ + the fxc headers -> r4core.o as build_r4linux.sh compiles it -> m2_build.sh links bsp_boot_rows -> two runs of temporal_m5.sh
# (lxm1's m5_gpu.sh + M5_OPT_EXTRA): upscaler=off (baseline) and upscaler=taa OPTS (RUNS="off taa fsr2" for more). Output: src/x64/obj/temporal_linux/run.txt.
R="$(cd "$(dirname "$0")/../../../.." && pwd)"; X="$R/src/x64"; M=${1:-IJN11}; P=${2:-120}; EXTRA=${3:-}
UB="/c/BSP/Battlestation Pacifics/MOD/tools/autotest/ub.sh"
[ -d "$GEN/temporal" ] || { echo "GEN=$GEN has no temporal/ (fxc headers of temporal.hlsl)"; exit 2; }
S="$(mktemp -d)"; U="$S/up"; mkdir -p "$U/temporal" "$U/gent" "$U/fsr2" "$U/genf"
(cd "$R" && git diff --relative=src/x64/renderer "$(git merge-base HEAD ${BASE:-b20rel})" -- src/x64/renderer/src/host_dx11/bsp_r4host.cpp) > "$U/host.diff"
cp "$X/renderer/src/host_dx11/bsp_r4host_temporal.inl" "$U/"; cp "$X"/renderer/src/host_dx11/temporal/* "$U/temporal/"; cp "$GEN"/temporal/*.h "$U/gent/"
cp -r "$X/renderer/src/fsr2/." "$U/fsr2/"; cp "$GEN"/fsr2/*.h "$U/genf/"   # FSR2 2.2.1 core + its passes (fsr2_gen.py)
cp "$X/renderer/tests/temporal_m5.sh" "$U/"
OUT="$X/obj/temporal_linux"; mkdir -p "$OUT"
bash "$UB" big taa "set -e; L4=\$HOME/bsp_ci/agents/linux_p_l4; LX=\$HOME/bsp_ci/agents/lxm1; DXVK=/mnt/bspfast/bsp_native/dxvk-native
[ -e x64/bsp_boot_rows ] || { cp -r \$LX/. . ; echo 'lane copied from lxm1'; }
rm -rf st && mkdir -p st/modules st/clean/linux/native_player st/d3d9 && cd st
cp -r \$L4/x64/renderer renderer && (cd renderer && patch -p1 -s < ../../up/host.diff) && cp ../up/bsp_r4host_temporal.inl renderer/src/host_dx11/ && mkdir -p renderer/src/host_dx11/temporal && cp ../up/temporal/* renderer/src/host_dx11/temporal/ && cp -r ../up/fsr2 renderer/src/fsr2
cp -r \$L4/shared shared && cp -r \$L4/x64/clean/gen_src/modules/ocean modules/ && cp \$L4/x64/d3d9/*.h d3d9/ && cp -r \$L4/gen gen && mkdir -p gen/temporal gen/fsr2 && cp ../up/gent/*.h gen/temporal/ && cp ../up/genf/*.h gen/fsr2/
cp \$L4/x64/clean/linux/native_player/com_ptr.h clean/linux/native_player/
I=\"-Irenderer/src/host_dx11 -Irenderer/linux -include win_shim.h -I\$DXVK/include/dxvk -Irenderer/src -I. -Imodules/ocean/include -Igen\"
DL=\$HOME/bsp_ci/thirdparty/dlss; [ \"${DLSS:-0}\" = 1 ] && I=\"\$I -DBSP_DLSS=1 -I\$DL/include -I/mnt/bspfast/bsp_native/src/dxvk-3.2.1/include/vulkan/include\"
nice -n 10 g++ -std=c++17 -O2 -g1 -fno-strict-aliasing -Wno-format-security -Wno-subobject-linkage -Wno-format-extra-args \$I -DBSP_R4_LIB -c renderer/r4core.cpp -o r4core.o 2> r4core.err || { grep error r4core.err | head -30; exit 3; }
if [ \"${DLSS:-0}\" = 1 ]; then ld -r -o r4core_dl.o r4core.o --whole-archive \$DL/lib/Linux_x86_64/libnvsdk_ngx.a --no-whole-archive && mv r4core_dl.o r4core.o && echo 'r4core.o + libnvsdk_ngx.a (DLSS)'; export LD_LIBRARY_PATH=\$HOME/bsp_ci/agents/taa/dxvk_nvx/inst/lib/x86_64-linux-gnu DXVK_NATIVE_NVX=1 DXVK_CONFIG='dxgi.hideNvidiaGpu = False' BSP_DLSS_PATH=\$DL/lib/Linux_x86_64/rel BSP_DLSS_JSIGN=${JSIGN:-1}; fi
echo 'r4core.o built with the temporal renderer'; cp r4core.o ../r4/r4core.o && cd ../x64 && bash clean/linux/boot/m2_build.sh
export G64_GUEST=\$HOME/bsp_ci/agents/taa/bsp_guest.exe SDL_AUDIODRIVER=dummy; unset WAYLAND_DISPLAY
for U in ${RUNS:-off taa}; do echo \"==== upscaler=\$U\"; LB_NAME=taa M5_OPT_EXTRA=\",upscaler=\$U$EXTRA\" bash ../up/temporal_m5.sh run_\$U $M $P 2>&1 | tail -8; grep -a 'NGX\\|temporal\\|V7: render scale\\|frametime session\\|MSAA' run_\$U/r4lib.log | cut -c1-420 | tail -16; done" "$U" > "$OUT/run.txt" 2>&1; r=$?
cat "$OUT/run.txt"; rm -rf "$S"; exit $r
