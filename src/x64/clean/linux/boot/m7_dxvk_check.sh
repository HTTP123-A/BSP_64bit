#!/bin/bash
# m7_dxvk_check.sh - the package's patched DXVK (renderer/linux/dxvk_bsp) on big in x64/ (through m1_run.sh), hidden (Xvfb, 3080 off screen, audio dummy):
#   1) no variable set: the menu frame 600 of the patched package = the one of the same package with STOCK DXVK libs (sha256 of the PNG: identical)
#      and no "BSP RT" / VK_NVX line in DXVK's log;
#   2) rt option (BSP_RENDER_OPTIONS=rt=shadows -> bsp.sh sets DXVK_BSP_RT=1): "BSP RT: ray query extensions enabled";
#   3) DLSS option (upscaler=dlss -> DXVK_NATIVE_NVX=1 + dxvk.conf hideNvidiaGpu = False): VK_NVX_binary_import + VK_NVX_image_view_handle enabled.
#   Plants: 2) and 3) with the stock libs: the line must be missing (CAUGHT).
# The stock variant is a copy of the package with the stock libs, its manifest rewritten and the first-start selftest marked done (stock DXVK
# needs GLIBC 2.38: it would not pass the selftest; it only serves as the reference here, never shipped).
[ -f "$(dirname "$0")/play_guard.sh" ] && { . "$(dirname "$0")/play_guard.sh" || exit 75; }   # 23.12: no hidden run while the owner plays on big (play_guard.sh; a host without the guard: go)
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; R=$L/dxvkchk; S=/mnt/bspfast/bsp_native/dxvk-native/lib/x86_64-linux-gnu; rm -rf $R; mkdir -p $R
cp -r $L/pkg $R/patched; cp -r $L/pkg $R/stock; cp -L $S/libdxvk_d3d11.so.0 $S/libdxvk_dxgi.so.0 $R/stock/lib/
python3 -B -c "import sys; sys.path.insert(0, '$R/stock/check'); import bsppkg; bsppkg.write_manifest('$R/stock')"
export BSP_GAME_DIR=${BSP_GAME_DIR:-$HOME/bsp_ci/game_data_b20} BSP_OFFSCREEN=1 SDL_AUDIODRIVER=dummy SDL_VIDEODRIVER=x11 VK_ICD_FILENAMES=/usr/share/vulkan/icd.d/nvidia_icd.json \
       G64_LIVE_window=0 G64_LIVE_sound=0 G64_LIVE_films=0 G64_ARGS="skipLogos skipTitle"
unset DISPLAY WAYLAND_DISPLAY DXVK_BSP_RT DXVK_NATIVE_NVX DXVK_CONFIG_FILE G64_D3D9_INI
go() {   # NAME PKG [env words]: boot to the menu, shot of frame 600
  local n=$1 p=$2; shift 2; mkdir -p $R/$n/state/bsp $R/$n/shots
  [ $p = stock ] && : > $R/$n/state/bsp/selftest_ok_$(sha256sum $R/stock/MANIFEST.tsv | cut -c1-16)
  env XDG_DATA_HOME=$R/$n/state BSP_RUN_DIR=$R/$n/run BSP_SAVE_DIR=$R/$n/save BSP_D3D9_EXTRA="shots=600\nshot_dir=$R/$n/shots" G64_LIMIT=40 "$@" \
      nice -n 10 timeout 160 xvfb-run -a -n 200 -s "-screen 0 1280x720x24" $R/$p/bsp.sh > $R/$n.txt 2>&1; }
go plain patched; go plain_stock stock
go rt patched BSP_RENDER_OPTIONS=rt=shadows; go rt_stock stock BSP_RENDER_OPTIONS=rt=shadows
go nvx patched BSP_RENDER_OPTIONS=upscaler=dlss; go nvx_stock stock BSP_RENDER_OPTIONS=upscaler=dlss
h1=$(sha256sum $R/plain/shots/frame_600.png 2>/dev/null | cut -c1-16); h2=$(sha256sum $R/plain_stock/shots/frame_600.png 2>/dev/null | cut -c1-16)
rt() { grep -c 'BSP RT: ray query extensions enabled' $R/$1.txt; }; nvx() { grep -cE '^info: +VK_NVX_(binary_import|image_view_handle)$' $R/$1.txt; }   # DXVK's "Enabled extensions:" list
echo "frame 600: patched ${h1:-none}, stock ${h2:-none}; plain: BSP RT $(rt plain), VK_NVX $(nvx plain); rt: BSP RT $(rt rt) (stock $(rt rt_stock)); dlss: VK_NVX $(nvx nvx) (stock $(nvx nvx_stock)), dxvk.conf $(cat $R/nvx/run/dxvk.conf 2>/dev/null)"
[ -n "$h1" ] && [ "$h1" = "$h2" ] && [ "$(rt plain)" = 0 ] && [ "$(nvx plain)" = 0 ] && [ "$(rt rt)" -ge 1 ] && [ "$(nvx nvx)" -ge 2 ] && echo "DXVK_BSP PASS" || echo "DXVK_BSP FAIL"
[ "$(rt rt_stock)" = 0 ] && echo "DXVK_BSP PLANT CAUGHT (stock DXVK + rt option: no ray-query line)" || echo "DXVK_BSP PLANT MISSED (rt)"
[ "$(nvx nvx_stock)" = 0 ] && echo "DXVK_BSP PLANT CAUGHT (stock DXVK + dlss option: no VK_NVX extension)" || echo "DXVK_BSP PLANT MISSED (nvx)"
