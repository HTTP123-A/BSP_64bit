#!/bin/bash
# m7_build.sh - plan M7 on big in x64/ of linux_m1 (through m1_run.sh, M1_EXTRA="d3d9 test"; m7_pack.sh stages tools/linux_pkg to the lane first):
# the REAL package from this lane's build into $L/pkg (pack.py of tools/linux_pkg, verify at the end). nice 10.
#   bin/bsp_native     = bsp_boot_rows of m2_build.sh (renderer + test driver + input script), linked again for Ubuntu 22.04: libstdc++/libgcc
#                        static, glibc235_shim.c (no GLIBC_2.36+ symbol), no rpath (bsp.sh sets LD_LIBRARY_PATH). The lane's own bsp_boot_rows is
#                        linked again as before afterwards.
#   lib/libdxvk_d3d11.so.0, libdxvk_dxgi.so.0  DXVK-native 3.2.1 with the BSP patches (renderer/linux/dxvk_bsp: dxvk_bsp_build.sh), linked again with the shim
#   lib/libbink64.so   linux_p's;  shader_cache/  L4's analysis/shader_cache;  game/  bsp_guest.exe, PATCHES.tsv, clean/replace.ini, bsp_ultra.ini,
#                      analysis/shaders_bin + shaders_sm5 (the renderer's). NO game data: the game folder (models, terrain, ...) stays where it is,
#                      bsp.sh reads it from BSP_GAME_DIR / game_dir= (read only); bsppkg.py verify refuses a package with game data in it.
set -e
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; L4=$HOME/bsp_ci/agents/linux_p_l4; DXVK=/mnt/bspfast/bsp_native/dxvk-native; DB=/mnt/bspfast/bsp_native/build/dxvk
P=$L/pkgsrc
if [ -z "$M7_REPACK" ]; then   # M7_REPACK=1: only pack.py again (tools/linux_pkg changed), from the last pkgsrc
rm -rf $P; mkdir -p $P/bin $P/dxvk $P/game/clean $P/game/analysis o
nice -n 10 gcc -std=c11 -O2 -fPIC -fvisibility=hidden -c clean/linux/boot/glibc235_shim.c -o o/glibc235_shim.o
SHIM="$PWD/o/glibc235_shim.o"
bash clean/linux/boot/m2_build.sh > /dev/null            # the objects (and the lane's usual binary)
rm -f bsp_boot_rows; M2_RPATH= M2_LINK_EXTRA="$SHIM -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf" bash clean/linux/boot/m2_build.sh
cp bsp_boot_rows $P/bin/bsp_native; rm -f bsp_boot_rows; bash clean/linux/boot/m2_build.sh > /dev/null   # the lane's binary as before
RIDL=$(grep -aoE 'BSP_R4_SRC_ID=[0-9a-f]{16}' $P/bin/bsp_native | head -1 | cut -d= -f2); echo "M7 renderer id: ${RIDL:-none, L4 objects}"
bash renderer/linux/dxvk_bsp/dxvk_bsp_build.sh || exit 1   # the package's DXVK: stock 3.2.1 + the RT and NVX patches (both inert without their variables)
DB=$L/dxvk_bsp/build; NJ=/mnt/bspfast/bsp_native/venv/bin/ninja   # NJ only prints the link line (ninja -t commands)
for t in dxgi d3d11; do   # DXVK: ninja's own link line of the library, the shim added, the output into the package source
  c=$(cd $DB && $NJ -t commands src/$t/libdxvk_$t.so.0.30201 | tail -1)
  case "$c" in *"-o src/$t/libdxvk_$t.so.0.30201"*) ;; *) echo "M7 BUILD FAILED: no link line for libdxvk_$t"; exit 1;; esac
  c="${c/-o src\/$t\/libdxvk_$t.so.0.30201/-o $P/dxvk/libdxvk_$t.so.0}"
  (cd $DB && nice -n 10 bash -c "$c $SHIM") || { echo "M7 BUILD FAILED: libdxvk_$t"; exit 1; }
done
cp $L/bsp_guest.exe $L/bsp_ultra.ini $P/game/; cp PATCHES.tsv $P/game/; cp $([ -f $L/replace.ini ] && echo $L || echo $HOME/bsp_ci/agents/linux_p)/replace.ini $P/game/clean/
# L20.2: the renderer's shader folders as the Windows package has them (m7_pack.sh stages them to $L/analysis_win: local.json "shaders" + this tree's
# own shaders over the stock ones + shader_overlays); without that folder L4's older copy (no overlays)
if [ -d $L/analysis_win/shaders_sm5 ]; then cp -r $L/analysis_win/shaders_bin $L/analysis_win/shaders_sm5 $P/game/analysis/; [ -d $L/analysis_win/shader_overlays ] && cp -r $L/analysis_win/shader_overlays $P/game/analysis/
else cp -r $L4/analysis/shaders_bin $L4/analysis/shaders_sm5 $P/game/analysis/; fi
fi
# BUILD.txt (L20.1): the tree and the core / rows bsp_native was linked from (lane_build.sh writes $L/lane_stamp.txt); release.py refuses a mismatch
[ -z "$M7_REPACK" ] && rm -f $P/BUILD.txt && [ -f $L/lane_stamp.txt ] && { cat $L/lane_stamp.txt; echo "renderer_id ${RIDL:-none}"; echo "linked_core_a $(sha256sum $L/core/core.a | cut -c1-16)"; echo "linked_rows_a $(sha256sum $L/rows/rows.a | cut -c1-16)"; } > $P/BUILD.txt
ST=; [ -f $P/BUILD.txt ] && ST=$P/BUILD.txt   # M7_REPACK keeps the BUILD.txt of the last link
# the shader cache: L4's entries + the ones Windows compiled for this tree ($L/shader_cache_tree: a win4060 run with BSP_SHADER_CACHE=dump, m7_pack.sh
# M7_SHADER_DUMP=<fetched analysis/shader_cache>); one index.tsv, a key once
SC=$L/pkgsrc/shader_cache; rm -rf $SC; mkdir -p $SC; cp $L4/analysis/shader_cache/*.dxbc $SC/; [ -d $L/shader_cache_tree ] && cp $L/shader_cache_tree/*.dxbc $SC/ 2>/dev/null
cat $L4/analysis/shader_cache/index.tsv $([ -f $L/shader_cache_tree/index.tsv ] && echo $L/shader_cache_tree/index.tsv) | awk -F'\t' '/^#/ || !seen[$1]++' > $SC/index.tsv
echo "M7 shader cache: $(ls $SC/*.dxbc | wc -l) entries ($(ls $L4/analysis/shader_cache/*.dxbc | wc -l) of L4, $(ls $L/shader_cache_tree/*.dxbc 2>/dev/null | wc -l) of this tree's Windows run)"
rm -rf $L/pkg; python3 -B $L/linux_pkg/pack.py ${ST:+--stamp $ST} --native $P/bin/bsp_native --bink $HOME/bsp_ci/agents/linux_p/libbink64.so --dxvk $P/dxvk \
    --shader-cache $SC --game $P/game --out $L/pkg
echo "M7 package: $L/pkg ($(du -sh $L/pkg | cut -f1)); highest GLIBC of each ELF file:"
for f in $L/pkg/bin/bsp_native $L/pkg/lib/*.so*; do echo "  ${f#$L/pkg/}: $(objdump -T $f | grep -o 'GLIBC_2\.[0-9]*' | sort -V | tail -1), NEEDED $(objdump -p $f | awk '/NEEDED/ {printf "%s ", $2}')"; done
