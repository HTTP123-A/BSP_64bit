#!/bin/bash
# m2_build.sh - on big in x64/ of linux_m1 (through m1_run.sh with M1_EXTRA="d3d9"): bsp_boot_rows with the DX11 renderer linked in (M2).
# The renderer objects come from L4's built lane (~/bsp_ci/agents/linux_p_l4: r4core.o as BSP_R4_LIB, ocean modules; same sources as linux_m1),
# r4api_linux.cpp is compiled again with the plain r4_ names (d3d9/ring.cpp's weak names), ring.cpp from this tree. DXVK-native from /mnt/bspfast. nice 10.
set -e
L4=$HOME/bsp_ci/agents/linux_p_l4; DXVK=${DXVK:-/mnt/bspfast/bsp_native/dxvk-native}; mkdir -p ../r4
RI="-Ix64/renderer/src/host_dx11 -Ix64/renderer/linux -include win_shim.h -I$DXVK/include/dxvk -Ix64/renderer/src -I. -Ix64/clean/gen_src/modules/ocean/include -Igen"
RP=${M2_RPATH-$DXVK/lib/x86_64-linux-gnu}   # M2_RPATH= (empty): no rpath (the package: bsp.sh sets LD_LIBRARY_PATH); M2_LINK_EXTRA: more link words (m7_build.sh)
H=$PWD   # ocean modules: the rows have them (gen_src ocean); R4_OCEAN="ocean_foam ..." adds what the rows lack
# the facade of this tree: m2_stage.sh put its build closure in ../l4; L4's build_l4.sh builds it there (o/d3d9/*.o, o/test/win_shim_impl.o)
# M2_R4_TREE=1 (ringops): the renderer too is this tree's (R4=1: r4core.o, ocean modules, r4api_linux.o built in ../l4 from the staged sources and
# ../l4/gen = the fxc headers of this tree's Windows build, lane_build.sh LB_RGEN), not L4's older objects
[ -z "$M2_R4_TREE" ] && [ -d ../l4/gen ] && [ ! -L ../l4/gen ] && M2_R4_TREE=1   # a lane given its own fxc headers builds its own renderer
# LB_DLSS=<DLSS SDK folder on big> (1 = ~/bsp_ci/thirdparty/dlss; lane_build.sh / m7_pack.sh pass it): build_l4.sh merges NGX into this tree's
# r4core.o. Only this tree's renderer has temporal/dlss_ngx.inl: L4's older objects or R4_OWN's own r4core.o cannot carry it -> stop, not a silent no-DLSS.
if [ -n "$LB_DLSS" ]; then [ -n "$M2_R4_TREE" ] && [ "$R4_OWN" != 1 ] || { echo "M2 BUILD FAILED: LB_DLSS needs this tree's renderer (l4/gen of lane_build.sh LB_RGEN, not R4_OWN)"; exit 1; }; export LB_DLSS; fi
export DXVK; (cd ../l4 && { [ -d x64/clean/gen_src ] || cp -r $L4/x64/clean/gen_src x64/clean/; } && { [ -e gen ] || ln -s $L4/gen gen; } && R4=${M2_R4_TREE:-} J=${M2_J:-12} bash x64/d3d9/linux/build_l4.sh > build_l4.txt 2>&1) || { echo "M2 FACADE BUILD FAILED"; tail -20 ../l4/build_l4.txt; exit 1; }
[ -n "$M2_FACADE_ONLY" ] && { echo "M2 facade built ($(ls ../l4/o/d3d9/*.o | wc -l) objects)"; exit 0; }   # lane_build.sh: the rows link needs the facade first
D9="$(ls ../l4/o/d3d9/*.o | tr '\n' ' ') ../l4/o/test/win_shim_impl.o"
if [ -n "$M2_R4_TREE" ]; then [ -s ../l4/o/r4/r4core.o ] || { echo "M2 BUILD FAILED: M2_R4_TREE=1 but ../l4/o/r4/r4core.o was not built"; exit 1; }
  rm -rf ../r4 && mkdir -p ../r4 && (cd ../l4 && nice -n 10 g++ -std=c++17 -O2 -g1 -fno-strict-aliasing -w $RI -c x64/renderer/linux/r4api_linux.cpp -o $H/../r4/r4api_linux.o)
  for n in r4core ${R4_OCEAN:-ocean_host ocean_foam} rt_vk; do cp ../l4/o/r4/$n.o ../r4/; done; RID=$(cat ../l4/o/r4/r4id.txt)   # L20.10: + rt_vk.o (build_l4.sh); echo "M2 renderer of this tree: source id $RID"
  # train 2 (24.12): L4's object was built on big (glibc 2.39: __isoc23_strtol ...) and does not even link on a glibc 2.35 host (A40, pctest): the
  # plant died in the link and was never refused by the id check. There: this tree's r4core.o with its source id blanked (an object of another source)
  if [ -n "$M2_PLANT_STALE_R4" ]; then
    if nm -u $L4/o/r4/r4core.o | grep -q __isoc23_ && ! nm -D --defined-only /lib/x86_64-linux-gnu/libc.so.6 2>/dev/null | grep -q __isoc23_strtol; then
      python3 -c "import sys; p, i = sys.argv[1], sys.argv[2].encode(); d = open(p, 'rb').read(); assert b'BSP_R4_SRC_ID=' + i in d; open(p, 'wb').write(d.replace(b'BSP_R4_SRC_ID=' + i, b'BSP_R4_SRC_ID=' + b'0' * len(i)))" ../r4/r4core.o $RID \
        && echo "M2 PLANT: this tree's r4core.o with its source id blanked linked instead (L4's older object needs glibc 2.38+, this host has $(ldd --version | head -1 | awk '{print $NF}'))"
    else cp $L4/o/r4/r4core.o ../r4/r4core.o; echo "M2 PLANT: L4's older r4core.o linked instead"; fi
  fi
fi
[ -s ../r4/r4api_linux.o ] || (cd $L4 && nice -n 10 g++ -std=c++17 -O2 -g1 -fno-strict-aliasing -w $RI -c x64/renderer/linux/r4api_linux.cpp -o $H/../r4/r4api_linux.o)
for n in r4core ${R4_OCEAN:-ocean_host ocean_foam}; do [ -s ../r4/$n.o ] || cp $L4/o/r4/$n.o ../r4/; done
# rt_vk (RT phase 2): R4_OWN=1 builds r4core.o from THIS tree's renderer (staged in ../l4 by m2_stage.sh) instead of L4's, and links the RT side
# path (renderer/rt_vk/rt_vk.cpp + SPIR-V of rt_shade.comp, staged with M1_EXTRA="... renderer/rt_vk") against the patched DXVK (DXVK=<lane>/dxvk-native)
# R4_SAN=1 (rt_vk phase 5): r4core.o and rt_vk.o with the address sanitizer (link: M2_LINK_EXTRA=-fsanitize=address); run with ASAN_OPTIONS (rt_game_runs.sh asan)
SANF=; [ "$R4_SAN" = 1 ] && SANF="-fsanitize=address -fno-omit-frame-pointer -g"
if [ "$R4_OWN" = 1 ]; then
    (cd ../l4 && nice -n 10 g++ -std=c++17 -O2 -g1 $SANF -fno-strict-aliasing -w $RI -DBSP_R4_LIB -c x64/renderer/r4core.cpp -o $H/../r4/r4core.o) || { echo "M2 R4CORE BUILD FAILED"; exit 1; }
    GV=/mnt/bspfast/bsp_native/tools/bin/glslangValidator; RV=renderer/rt_vk
    $GV -V --target-env vulkan1.2 -DMODE=1 --vn spv_shadow $RV/rt_shade.comp -o $RV/rt_shadow.spv.h > /dev/null && $GV -V --target-env vulkan1.2 -DMODE=2 --vn spv_reflect $RV/rt_shade.comp -o $RV/rt_reflect.spv.h > /dev/null || { echo "M2 SPIR-V FAILED"; exit 1; }
    nice -n 10 g++ -std=c++17 -O2 -g1 $SANF -w -I$RV -I$DXVK/include/dxvk -c $RV/rt_vk.cpp -o ../r4/rt_vk.o || { echo "M2 RT_VK BUILD FAILED"; exit 1; }
    echo "M2 r4core.o built from this tree ($(stat -c %s ../r4/r4core.o) bytes) + rt_vk.o"
fi
RP=${M2_RPATH-$DXVK/lib/x86_64-linux-gnu}   # M2_RPATH= (empty): no rpath; M2_LINK_EXTRA: more link words (rt_vk/rt_pctest.sh: glibc 2.35 build, as linux_m1's m7)
nice -n 10 make -j${M2_J:-14} -f clean/linux/boot/boot.mk CORE=../core/core.a ROWS=../rows "D9_O=$D9" "R4_O=$(ls ../r4/*.o | tr '\n' ' ')" \
    "R4_LIBS=-L$DXVK/lib/x86_64-linux-gnu -ldxvk_d3d11 -ldxvk_dxgi ${RP:+-Wl,-rpath,$RP} $M2_LINK_EXTRA" "TEST_O=o/boot_test_linux.o o/test_autostart.o o/test_formation_test.o o/boot_input_script_linux.o" bsp_boot_rows > m2_make.log 2>&1 \
  || { echo "M2 BUILD FAILED"; grep -E "error:|multiple definition" m2_make.log rows_link.log 2>/dev/null | head -20; head -30 rows_undefined.txt 2>/dev/null; exit 1; }
# L20.2: the program must carry the renderer's source id of this tree (build_l4.sh compiles it into r4core.o); a stale object does not
if [ -n "$M2_R4_TREE" ]; then grep -aq "BSP_R4_SRC_ID=$RID" bsp_boot_rows || { echo "M2 BUILD FAILED: the linked renderer is not this tree's (no BSP_R4_SRC_ID=$RID in bsp_boot_rows: a stale r4core.o)"; rm -f bsp_boot_rows; exit 1; }
  echo "M2 renderer id $RID in the program"; fi
# DLSS: the program carries NGX's own code (strings only libnvsdk_ngx.a has; m7_build.sh / pack.py look for the same) exactly when LB_DLSS asked it
NGX=$(grep -acE 'Loaded NGXCore from global search paths|__NGX_LOG_PATH_OVERRIDE' bsp_boot_rows || true)
if [ -n "$LB_DLSS" ]; then [ "$NGX" -gt 0 ] || { echo "M2 BUILD FAILED: LB_DLSS=$LB_DLSS but no NGX code in bsp_boot_rows (r4core.o without libnvsdk_ngx.a)"; rm -f bsp_boot_rows; exit 1; }
  echo "M2 DLSS: r4core.o + libnvsdk_ngx.a (SDK $(cat ../l4/o/r4/dlss.txt 2>/dev/null || echo unknown))"
elif [ "$NGX" -gt 0 ]; then echo "M2 BUILD FAILED: NGX code in bsp_boot_rows but LB_DLSS is not set (a DLSS r4core.o left over)"; rm -f bsp_boot_rows; exit 1; fi
echo "M2 built bsp_boot_rows with the renderer: $(nm -C bsp_boot_rows | grep -c ' T r4_') r4_ functions"
