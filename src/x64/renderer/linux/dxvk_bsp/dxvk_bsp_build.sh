#!/bin/bash
# dxvk_bsp_build.sh - the Linux build's DXVK (owner/coordinator 22.12; DXVK is zlib-licensed): stock DXVK 3.2.1 source of /mnt/bspfast, copied, with three
# patches applied by script (upstream source untouched otherwise): dxvk_rt_patch.py (ray-query extensions only with DXVK_BSP_RT=1) and
# dxvk_nvx_patch.py (VK_NVX_* kept only with DXVK_NATIVE_NVX=1), dxvk_record_patch.py (RecordCommandsBSP: DLSS records
# into DXVK's command stream). Same meson options as the stock build (release, SDL2 WSI of /mnt/bspfast/sdl2).
# On big, in x64/ of a lane (through m1_run.sh): builds into $L/dxvk_bsp (src, build, inst), again only when the patches or the source changed.
#   prints "DXVK_BSP ok <build dir>" or "DXVK_BSP FAILED ..."
set -e
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; N=/mnt/bspfast/bsp_native; STOCK=$N/src/dxvk-3.2.1; B=$L/dxvk_bsp; H=$PWD/renderer/linux/dxvk_bsp
key=$(cat $H/dxvk_rt_patch.py $H/dxvk_nvx_patch.py $H/dxvk_record_patch.py $H/dxvk_bsp_build.sh | sha256sum | cut -c1-16)
if [ "$(cat $B/stamp 2>/dev/null)" != "$key" ]; then
  rm -rf $B; mkdir -p $B; cp -a $STOCK $B/src
  python3 $H/dxvk_rt_patch.py $B/src > /dev/null && python3 $H/dxvk_nvx_patch.py $B/src > /dev/null && python3 $H/dxvk_record_patch.py $B/src > /dev/null || { echo "DXVK_BSP FAILED: a patch did not apply"; exit 1; }
  PATH=$N/venv/bin:$N/tools/bin:$PATH nice -n 10 meson setup $B/build $B/src --buildtype release -Dnative_sdl2=enabled -Dnative_glfw=disabled -Dnative_wayland=disabled \
      -Dnative_sdl3=disabled --pkg-config-path $N/sdl2/lib/pkgconfig --prefix $B/inst --libdir lib/x86_64-linux-gnu > $B/setup.log 2>&1 || { echo "DXVK_BSP FAILED: meson setup"; tail -5 $B/setup.log; exit 1; }
  PATH=$N/venv/bin:$N/tools/bin:$PATH nice -n 10 ninja -C $B/build -j 12 > $B/build.log 2>&1 || { echo "DXVK_BSP FAILED: ninja"; grep -m5 error $B/build.log; exit 1; }
  echo $key > $B/stamp
fi
grep -q DXVK_NATIVE_NVX $B/src/src/dxvk/dxvk_device_info.cpp && grep -q DXVK_BSP_RT $B/src/src/dxvk/dxvk_device_info.cpp && grep -q recordExternalBSP $B/src/src/dxvk/dxvk_context.cpp || { echo "DXVK_BSP FAILED: patches not in the source"; exit 1; }
echo "DXVK_BSP ok $B/build ($key)"
