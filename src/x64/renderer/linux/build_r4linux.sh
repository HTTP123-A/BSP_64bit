#!/bin/bash
# build_r4linux.sh - R3: the DX11 host (renderer/src/host_dx11, in-process lib) + replay_linux on Linux against DXVK-native. Run in a staged
# folder that holds renderer/, shared/ (src32 src/shared), modules/ocean/, d3d9/*.h, gen/ (obj/renderer/gen of a Windows build: the fxc
# headers), clean/linux/native_player/com_ptr.h.  env: DXVK=<dxvk-native prefix> (include/dxvk, lib/x86_64-linux-gnu), J (jobs, 8)
set -e
DXVK="${DXVK:-/mnt/bspfast/bsp_native/dxvk-native}"; J="${J:-8}"; mkdir -p o
I="-Irenderer/src/host_dx11 -Irenderer/linux -include win_shim.h -I$DXVK/include/dxvk -Irenderer/src -I. -Imodules/ocean/include -Igen"
F="-std=c++17 -O2 -g1 -fno-strict-aliasing -Wno-format-security -Wno-subobject-linkage -Wno-format-extra-args"
c() { local o=o/$(basename "${1%.*}").o; [ "$o" -nt "$1" ] && [ -z "$FORCE" ] && return 0; nice -n 10 g++ $F $2 -c "$1" -o "$o" || exit 1; }
c renderer/r4core.cpp "$I -DBSP_R4_LIB" &
for n in scalar sse2 foam host; do c modules/ocean/src/ocean_$n.cpp "$I" & done
c modules/ocean/src/ocean_avx2.cpp "$I -mavx2 -mno-fma -ffp-contract=off" &
c renderer/linux/win_shim_impl.cpp "$I" &
c renderer/linux/replay_linux.cpp "$I" &
wait
nice -n 10 g++ -o replay_linux o/*.o -L$DXVK/lib/x86_64-linux-gnu -ldxvk_d3d11 -ldxvk_dxgi -ldl -lpthread -Wl,-rpath,'$ORIGIN/dxvk'
echo "built replay_linux"
