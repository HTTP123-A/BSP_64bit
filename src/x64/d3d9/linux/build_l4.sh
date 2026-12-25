#!/bin/bash
# build_l4.sh (linux_p L4) - on big, in the staged folder (x64/, shared/ as under src/): the d3d9 facade for Linux (lib o/d3d9/*.o), the facade test
# d3d9_replay (null renderer) and r4null. env: DXVK=<dxvk-native prefix>, J (jobs, at most 14), FORCE=1 rebuild all. nice 10.
set -e
DXVK="${DXVK:-/mnt/bspfast/bsp_native/dxvk-native}"; J="${J:-12}"; [ "$J" -gt 14 ] && J=14
I="-include x64/d3d9/linux/d3d9_posix.h -include x64/clean/own/exe/addresses.h -Ix64/renderer/linux -I$DXVK/include/dxvk -Ix64/clean -Ix64/clean/gen_src/modules/render_core -Ishared -Ix64"   # -Ix64: d3d9/*.cpp include "clean/gen_src/..." since b20rel e5c2289e8 (MSVC finds it through the x64 include folder)
F="-std=c++20 -O2 -g1 -fno-strict-aliasing -fpermissive -w -DNOMINMAX"
mkdir -p o/d3d9 o/test
H=$(ls -t x64/d3d9/*.h x64/runtime/*.h | head -1)   # the newest header of the facade: with an old object beside a new one (24.12, a field more in Obj) the game crashed in the first seconds
c() { local o="$2" F="${CF:-$F}" I="${CI:-$I}"; [ -z "$FORCE" ] && [ "$o" -nt "$1" ] && [ "$o" -nt x64/d3d9/linux/d3d9_posix.h ] && [ "$o" -nt x64/renderer/linux/win_shim.h ] && { [ "${o#o/d3d9/}" = "$o" ] || [ "$o" -nt "$H" ]; } && return 0; nice -n 10 g++ $F $I $3 -c "$1" -o "$o" 2> "$o.err" || { echo "FAILED $1"; head -c 6000 "$o.err"; return 1; }; }
pids=(); fail=0
for f in x64/d3d9/*.cpp; do c "$f" "o/d3d9/$(basename "${f%.cpp}").o" & pids+=($!); [ ${#pids[@]} -ge $J ] && { wait "${pids[0]}" || fail=1; pids=("${pids[@]:1}"); }; done
c x64/renderer/linux/win_shim_impl.cpp o/test/win_shim_impl.o & pids+=($!)
c x64/tests/d3d9/linux/rt_stub.cpp o/test/rt_stub.o & pids+=($!)
c x64/tests/d3d9/linux/d3d9_replay.cpp o/test/d3d9_replay.o & pids+=($!)
for p in "${pids[@]}"; do wait "$p" || fail=1; done; [ $fail = 0 ] || { echo "L4 BUILD FAILED"; exit 1; }
nice -n 10 g++ -o d3d9_replay o/test/d3d9_replay.o o/test/rt_stub.o o/test/win_shim_impl.o o/d3d9/*.o -lpthread -ldl 2> link.err || { echo "L4 LINK FAILED"; grep -o "undefined reference to [^']*'[^']*'" link.err | sort | uniq -c | sort -rn | head -60; exit 1; }
c x64/tests/d3d9/pic_dump.cpp o/test/pic_dump.o && nice -n 10 g++ -o pic_dump o/test/pic_dump.o -ldl || { echo "L4 PIC_DUMP FAILED"; exit 1; }   # needs png.h / jpeglib.h (the libraries are loaded at run time)
[ r4null -nt x64/clean/linux/r4null.cpp ] || nice -n 10 g++ -std=c++17 -O2 -Ishared -o r4null x64/clean/linux/r4null.cpp
echo "L4 built d3d9_replay r4null pic_dump"
# R4=1: the same test with the DX11 renderer linked in (renderer/linux/r4api_linux.cpp, bsp_r4host.cpp as BSP_R4_LIB, ocean modules) -> d3d9_replay_r4.
# Needs gen/ (fxc headers of a Windows renderer build, obj/renderer/gen) and VK= Vulkan-Headers include folder (DXVK's submodule) when the system has none
# LB_DLSS=<NVIDIA DLSS SDK folder on this machine, outside git> (1 = ~/bsp_ci/thirdparty/dlss): r4core.o with -DBSP_DLSS=1 (temporal/dlss_ngx.inl,
# NGX Vulkan through DXVK's interop) and libnvsdk_ngx.a merged into it (ld -r, as renderer/tests/temporal_linux.sh DLSS=1), so every link that
# takes r4core.o (d3d9_replay_r4, m2_build.sh) gets NGX without a new link word. The SDK version (the runtime's file name) goes into the source id.
if [ "$R4" = 1 ]; then
  DL=; DLV=; if [ -n "$LB_DLSS" ]; then DL="${LB_DLSS/#\~/$HOME}"; [ "$DL" = 1 ] && DL=$HOME/bsp_ci/thirdparty/dlss
    DLV=$(ls "$DL"/lib/Linux_x86_64/rel/libnvidia-ngx-dlss.so.* 2>/dev/null | head -1 | sed 's/.*libnvidia-ngx-dlss\.so\.//')
    [ -f "$DL/include/nvsdk_ngx_vk.h" ] && [ -f "$DL/lib/Linux_x86_64/libnvsdk_ngx.a" ] && [ -n "$DLV" ] || { echo "L4 DLSS FAILED: LB_DLSS=$LB_DLSS has no include/nvsdk_ngx_vk.h, lib/Linux_x86_64/libnvsdk_ngx.a and rel/libnvidia-ngx-dlss.so.*"; exit 1; }
    VKH=${VK:-/mnt/bspfast/bsp_native/src/dxvk-3.2.1/include/vulkan/include}; [ -f "$VKH/vulkan/vulkan.h" ] || { echo "L4 DLSS FAILED: no Vulkan headers in $VKH (VK=)"; exit 1; }; fi
  RI="-Ix64/renderer/src/host_dx11 -Ix64/renderer/linux -include win_shim.h -I$DXVK/include/dxvk -Ix64/renderer/src -I. -Ix64/clean/gen_src/modules/ocean/include -Igen ${VK:+-I$VK}"
  RF="-std=c++17 -O2 -g1 -fno-strict-aliasing -w"; mkdir -p o/r4; pids=()
  # L20.2: the renderer's source id = sha256 of every file it is built from (host_dx11 + the rest of renderer/src, r4core.cpp, renderer/linux, the
  # fxc headers gen/), compiled INTO r4core.o as the string "BSP_R4_SRC_ID=<id>" (o/r4/r4id.h). m2_build.sh / m7_build.sh look for it in the
  # linked program: an r4core.o from other sources (a stale or borrowed object) does not carry it and the build stops.
  # A DLSS build adds "BSP_DLSS <sdk version>" to the hashed text: a plain r4core.o and an NGX one never share an id (m2_build.sh's check).
  RID=$( { (find x64/renderer/src x64/renderer/linux gen -type f \( -name '*.cpp' -o -name '*.h' -o -name '*.inl' -o -name '*.hlsl' -o -name '*.hlsli' \) 2>/dev/null; echo x64/renderer/r4core.cpp; ls x64/runtime/async_log.h x64/d3d9/frame_counts.h) | LC_ALL=C sort | xargs cat; [ -n "$DLV" ] && echo "BSP_DLSS $DLV"; } | sha256sum | cut -c1-16)
  [ "$(cat o/r4/r4id.txt 2>/dev/null)" = "$RID" ] || { rm -f o/r4/r4core.o o/r4dl/r4core_plain.o; echo "$RID" > o/r4/r4id.txt; printf 'extern "C" __attribute__((used, visibility("default"))) const char bsp_r4_src_id[] = "BSP_R4_SRC_ID=%s";\n' "$RID" > o/r4/r4id.h; }
  if [ -n "$DLV" ]; then   # the compiled object lives outside o/r4 (the d3d9_replay_r4 link takes o/r4/*.o); o/r4/r4core.o = it + libnvsdk_ngx.a
    mkdir -p o/r4dl; CF="$RF" CI="$RI -DBSP_DLSS=1 -I$DL/include -I$VKH" c x64/renderer/r4core.cpp o/r4dl/r4core_plain.o "-DBSP_R4_LIB -include $PWD/o/r4/r4id.h" & pids+=($!)
  else CF="$RF" CI="$RI" c x64/renderer/r4core.cpp o/r4/r4core.o "-DBSP_R4_LIB -include $PWD/o/r4/r4id.h" & pids+=($!); fi
  for n in scalar sse2 foam host; do CF="$RF" CI="$RI" c x64/clean/gen_src/modules/ocean/src/ocean_$n.cpp o/r4/ocean_$n.o & pids+=($!); done
  CF="$RF" CI="$RI" c x64/clean/gen_src/modules/ocean/src/ocean_avx2.cpp o/r4/ocean_avx2.o "-mavx2 -mno-fma -ffp-contract=off" & pids+=($!)
  CF="$RF" CI="$RI" c x64/renderer/linux/r4api_linux.cpp o/r4/r4api_linux.o "-DR4_PREFIX=r4x_" & pids+=($!)
  # L20.10: the tree's renderer calls rtvk::* (bsp_r4host_rt.inl, RT sun shadows; Windows links rt_dxr.cpp, the D3D12 DXR backend): the real Linux side is
  # rt_vk.cpp + the SPIR-V of rt_shade.comp (as m2_build.sh R4_OWN=1); without RT support at run time rtvk::init says "unavailable" and rt stays off
  RV=x64/renderer/rt_vk; GV=${GV:-/mnt/bspfast/bsp_native/tools/bin/glslangValidator}
  { [ -s $RV/rt_shadow.spv.h ] && [ $RV/rt_shadow.spv.h -nt $RV/rt_shade.comp ]; } || { $GV -V --target-env vulkan1.2 -DMODE=1 --vn spv_shadow $RV/rt_shade.comp -o $RV/rt_shadow.spv.h > /dev/null && $GV -V --target-env vulkan1.2 -DMODE=2 --vn spv_reflect $RV/rt_shade.comp -o $RV/rt_reflect.spv.h > /dev/null; } || { echo "L4 RT SPIR-V FAILED"; exit 1; }
  CF="$RF" CI="-I$RV -I$DXVK/include/dxvk" c $RV/rt_vk.cpp o/r4/rt_vk.o & pids+=($!)
  c x64/tests/d3d9/linux/d3d9_replay.cpp o/test/d3d9_replay_r4.o "-DL4_WITH_R4" & pids+=($!)
  for p in "${pids[@]}"; do wait "$p" || fail=1; done; [ $fail = 0 ] || { echo "L4 R4 BUILD FAILED"; exit 1; }
  if [ -n "$DLV" ]; then [ o/r4/r4core.o -nt o/r4dl/r4core_plain.o ] || { rm -f o/r4/r4core.o; ld -r -o o/r4/r4core.o o/r4dl/r4core_plain.o --whole-archive "$DL/lib/Linux_x86_64/libnvsdk_ngx.a" --no-whole-archive || { echo "L4 DLSS FAILED: ld -r with libnvsdk_ngx.a"; exit 1; }; }
    echo "$DLV" > o/r4/dlss.txt; echo "L4 DLSS: r4core.o + libnvsdk_ngx.a (SDK $DLV)"; else rm -f o/r4/dlss.txt; fi
  nice -n 10 g++ -o d3d9_replay_r4 o/test/d3d9_replay_r4.o o/test/rt_stub.o o/test/win_shim_impl.o o/d3d9/*.o o/r4/*.o -L$DXVK/lib/x86_64-linux-gnu -ldxvk_d3d11 -ldxvk_dxgi -ldl -lpthread \
      -Wl,-rpath,"$DXVK/lib/x86_64-linux-gnu" 2> link_r4.err || { echo "L4 R4 LINK FAILED"; grep -o "undefined reference to [^']*'[^']*'" link_r4.err | sort | uniq -c | sort -rn | head -40; exit 1; }
  echo "L4 built d3d9_replay_r4"
fi
