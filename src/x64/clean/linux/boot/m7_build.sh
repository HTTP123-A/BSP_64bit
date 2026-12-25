#!/bin/bash
# m7_build.sh - plan M7 on big in x64/ of linux_m1 (through m1_run.sh, M1_EXTRA="d3d9 test"; m7_pack.sh stages tools/linux_pkg to the lane first):
# the REAL package from this lane's build into $L/pkg (pack.py of tools/linux_pkg, verify at the end). nice 10.
#   bin/bsp_native     = bsp_boot_rows of m2_build.sh (renderer + test driver + input script), linked again for Ubuntu 22.04: libstdc++/libgcc
#                        static, glibc235_shim.c (no GLIBC_2.36+ symbol), no rpath (bsp.sh sets LD_LIBRARY_PATH). The lane's own bsp_boot_rows is
#                        linked again as before afterwards.
#   lib/libdxvk_d3d11.so.0, libdxvk_dxgi.so.0  DXVK-native 3.2.1 with the BSP patches (renderer/linux/dxvk_bsp: dxvk_bsp_build.sh), linked again with the shim
#   lib/libbink64.so   linux_p's;  shader_cache/  this tree's (shader_stage.sh);  game/  bsp_guest.exe, PATCHES.tsv, clean/replace.ini, bsp_ultra.ini,
#                      analysis/shaders_bin + shaders_sm5 (the renderer's). NO game data: the game folder (models, terrain, ...) stays where it is,
#                      bsp.sh reads it from BSP_GAME_DIR / game_dir= (read only); bsppkg.py verify refuses a package with game data in it.
#   lib/libnvidia-ngx-dlss.so.<version>  only when bsp_native carries NGX code (LB_DLSS=<SDK folder on big> | 1 = ~/bsp_ci/thirdparty/dlss, given to
#                      m2_build.sh): NVIDIA's DLSS runtime from the SDK's lib/Linux_x86_64/rel, the one SDK file that ships (pack.py --dlss).
set -e
L=$HOME/bsp_ci/agents/${LB_NAME:-lxm1}; L4=$HOME/bsp_ci/agents/linux_p_l4; DXVK=${DXVK:-/mnt/bspfast/bsp_native/dxvk-native}; DB=/mnt/bspfast/bsp_native/build/dxvk
P=$L/pkgsrc
if [ -z "$M7_REPACK" ]; then   # M7_REPACK=1: only pack.py again (tools/linux_pkg changed), from the last pkgsrc
rm -rf $P; mkdir -p $P/bin $P/dxvk $P/game/clean $P/game/analysis o
nice -n 10 gcc -std=c11 -O2 -fPIC -fvisibility=hidden -c clean/linux/boot/glibc235_shim.c -o o/glibc235_shim.o
SHIM="$PWD/o/glibc235_shim.o"
bash clean/linux/boot/m2_build.sh > /dev/null            # the objects (and the lane's usual binary)
rm -f bsp_boot_rows; M2_RPATH= M2_LINK_EXTRA="$SHIM -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf" bash clean/linux/boot/m2_build.sh
cp bsp_boot_rows $P/bin/bsp_native; rm -f bsp_boot_rows; bash clean/linux/boot/m2_build.sh > /dev/null   # the lane's binary as before
RIDL=$(grep -aoE 'BSP_R4_SRC_ID=[0-9a-f]{16}' $P/bin/bsp_native | head -1 | cut -d= -f2); echo "M7 renderer id: ${RIDL:-none, L4 objects}"
if [ -n "$M7_DXVK_LIBS" ]; then   # L20.11b: a build host without the DXVK build (pctest): the shim-linked libraries of an earlier package, same patches
  for t in dxgi d3d11; do cp $M7_DXVK_LIBS/libdxvk_$t.so.0 $P/dxvk/ || { echo "M7 BUILD FAILED: no libdxvk_$t.so.0 in $M7_DXVK_LIBS"; exit 1; }; done
  echo "M7 DXVK from $M7_DXVK_LIBS: $(cd $P/dxvk && sha256sum libdxvk_*.so.0 | cut -c1-16 | tr '\n' ' ')"
else
bash renderer/linux/dxvk_bsp/dxvk_bsp_build.sh || exit 1   # the package's DXVK: stock 3.2.1 + the RT and NVX patches (both inert without their variables)
DB=$L/dxvk_bsp/build; NJ=/mnt/bspfast/bsp_native/venv/bin/ninja   # NJ only prints the link line (ninja -t commands)
fi
[ -n "$M7_DXVK_LIBS" ] || for t in dxgi d3d11; do   # DXVK: ninja's own link line of the library, the shim added, the output into the package source
  c=$(cd $DB && $NJ -t commands src/$t/libdxvk_$t.so.0.30201 | tail -1)
  case "$c" in *"-o src/$t/libdxvk_$t.so.0.30201"*) ;; *) echo "M7 BUILD FAILED: no link line for libdxvk_$t"; exit 1;; esac
  c="${c/-o src\/$t\/libdxvk_$t.so.0.30201/-o $P/dxvk/libdxvk_$t.so.0}"
  (cd $DB && nice -n 10 bash -c "$c $SHIM") || { echo "M7 BUILD FAILED: libdxvk_$t"; exit 1; }
done
cp $L/bsp_guest.exe $L/bsp_ultra.ini $P/game/; cp PATCHES.tsv $P/game/; cp $([ -f $L/replace.ini ] && echo $L || echo $HOME/bsp_ci/agents/linux_p)/replace.ini $P/game/clean/
fi
# the renderer's shader texts as the Windows package has them (shader_stage.sh -> $L/analysis_win), no .cso: on Linux the shader cache alone answers
[ -d $L/analysis_win/shaders_sm5 ] && [ -s $L/shader_cache_tree/index.tsv ] || { echo "M7 BUILD FAILED: no shaders of this tree in the lane (shader_stage.sh, m7_pack.sh)"; exit 1; }
rm -rf $P/game/analysis; mkdir -p $P/game/analysis; cp -r $L/analysis_win/shaders_bin $L/analysis_win/shaders_sm5 $P/game/analysis/; [ -d $L/analysis_win/shader_overlays ] && cp -r $L/analysis_win/shader_overlays $P/game/analysis/
rm -rf $P/game/analysis/shaders_sm5/cso*
# DLSS: a bsp_native with NGX's own code (the strings m2_build.sh checks) ships NVIDIA's runtime in lib/ under its versioned name (NGX looks for it
# there, bsp.sh BSP_DLSS_PATH; Windows: nvngx_dlss.dll beside the exe). Code without a runtime: pack.py refuses (no package), shown by the plant below.
DLRT=; if grep -aqE 'Loaded NGXCore from global search paths|__NGX_LOG_PATH_OVERRIDE' $P/bin/bsp_native; then
  DL="${LB_DLSS/#\~/$HOME}"; [ "$DL" = 1 ] && DL=$HOME/bsp_ci/thirdparty/dlss
  [ -n "$DL" ] && DLRT=$(ls $DL/lib/Linux_x86_64/rel/libnvidia-ngx-dlss.so.* 2>/dev/null | head -1)
  echo "M7 DLSS: bsp_native has NGX code; runtime ${DLRT:-NOT FOUND (LB_DLSS=$LB_DLSS): pack.py refuses the package}"
else echo "M7 DLSS: none (bsp_native has no NGX code)"; fi
# a DLSS package needs our DXVK with dxvk_record_patch.py. dxvk_bsp_build.sh makes it; M7_DXVK_LIBS takes the libraries of an earlier package: with one from before
# 24.12 NGX submits on its own and new drivers (595.84 and later: pctest) lose the device (Xid 109)
[ -z "$DLRT" ] || grep -aq ID3D11VkExtContextBSP $P/dxvk/libdxvk_d3d11.so.0 || { echo "M7 BUILD FAILED: DLSS, but libdxvk_d3d11.so.0 lacks dxvk_record_patch.py${M7_DXVK_LIBS:+ (M7_DXVK_LIBS=$M7_DXVK_LIBS is an older DXVK)}"; exit 1; }
# BUILD.txt (L20.1): the tree and the core / rows bsp_native was linked from (lane_build.sh writes $L/lane_stamp.txt); release.py refuses a mismatch
[ -z "$M7_REPACK" ] && rm -f $P/BUILD.txt && [ -f $L/lane_stamp.txt ] && { cat $L/lane_stamp.txt; echo "renderer_id ${RIDL:-none}"; echo "linked_core_a $(sha256sum $L/core/core.a | cut -c1-16)"; echo "linked_rows_a $(sha256sum $L/rows/rows.a | cut -c1-16)"; echo "dlss_runtime $([ -n "$DLRT" ] && basename $DLRT || echo none)"; } > $P/BUILD.txt
ST=; [ -f $P/BUILD.txt ] && ST=$P/BUILD.txt   # M7_REPACK keeps the BUILD.txt of the last link
# the shader cache: this tree's, made on Windows. pack.py asks the packed program for every shader it can want and refuses a cache that lacks one,
# has a damaged one or one of an older source; only what the program asks for is packed.
SC=$L/shader_cache_tree; echo "M7 shader cache: $(ls $SC | grep -c dxbc) entries of this tree"
PK="--native $P/bin/bsp_native --bink $HOME/bsp_ci/agents/linux_p/libbink64.so --dxvk $P/dxvk --shader-cache $SC --game $P/game"
if [ -n "$DLRT" ]; then   # plant: the same pack without the runtime must be refused before it copies anything
  rm -rf $L/pkg_plant; PL=$(python3 -B $L/linux_pkg/pack.py $PK --out $L/pkg_plant 2>&1 || true); rm -rf $L/pkg_plant   # (set -e: the refusal is the expected end)
  case "$PL" in *"no package"*) echo "M7 DLSS PLANT CAUGHT (NGX code, no --dlss: pack.py refused)";; *) echo "M7 BUILD FAILED: DLSS PLANT MISSED: $(echo "$PL" | tail -1)"; exit 1;; esac; fi
rm -rf $L/pkg; python3 -B $L/linux_pkg/pack.py ${ST:+--stamp $ST} $PK ${DLRT:+--dlss $DLRT} --out $L/pkg || { rm -rf $L/pkg; echo "M7 BUILD FAILED: pack.py (above)"; exit 1; }
echo "M7 package: $L/pkg ($(du -sh $L/pkg | cut -f1)); highest GLIBC of each ELF file:"
for f in $L/pkg/bin/bsp_native $L/pkg/lib/*.so*; do echo "  ${f#$L/pkg/}: $(objdump -T $f | grep -o 'GLIBC_2\.[0-9]*' | sort -V | tail -1), NEEDED $(objdump -p $f | awk '/NEEDED/ {printf "%s ", $2}')"; done
