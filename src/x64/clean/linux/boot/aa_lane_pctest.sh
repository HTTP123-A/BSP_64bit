#!/bin/bash
# aa_lane_pctest.sh (lxmsaa 23.12) - this tree's renderer + d3d9/ring.cpp + bsp.sh in the real Linux game without a player.py build, ON pctest: bsp_native
# linked again from the L20.11b lane objects that rt_lane_pctest.sh (branch rtlow) keeps in ~/bsp_ci/agents/rtlow/lane (read only here). d3d9, renderer
# and shared of 80f850e23 (L20.11b) = linuxopts 9bf9012b0, so only the units changed since are built. The menu page (rows.a) stays L20.11b's.
#   in ~/bsp_ci/agents/lxmsaa, with src.tgz (renderer, shared, d3d9, linux_pkg/bsp.sh of this tree) beside it:  bash aa_lane_pctest.sh [NAME]
# Last line: "AA LANE BUILT pkg_NAME renderer <id>" or "AA LANE FAILED <step>". Each unit is built twice at once and must be the same (pctest's g++
# crashes at random under load, found by rtlow).
N=${1:-new}; B=$HOME/bsp_ci/agents/rtlow/lane; L=$(cd "$(dirname "$0")" && pwd); P0=$HOME/bsp_release_test/L20.11b; fail() { echo "AA LANE FAILED $1"; exit 1; }
cd $L && [ -s $B/core/core.a ] && [ -s $B/rows/rows.a ] || fail "no lane objects"
[ $(df --output=avail -BG ~ | tail -1 | tr -dc 0-9) -ge 45 ] || fail "disk: under 45 GB free"
rm -rf src x new_o && mkdir -p src x/x64 new_o && tar -C src -xzmf src.tgz || fail unpack
cp -r src/renderer x/x64/renderer && cp -r $B/l4/shared x/shared && cp -r src/shared/. x/shared/ && cp -r src/d3d9 x/x64/d3d9 && for d in clean runtime imports; do ln -s $B/l4/x64/$d x/x64/$d; done; ln -s $B/l4/gen x/gen; cd x || fail stage
for k in rt_shadow rt_reflect; do [ -s x64/renderer/rt_vk/$k.spv.h ] || cp $B/x/x64/renderer/rt_vk/$k.spv.h x64/renderer/rt_vk/ 2>/dev/null; done
RID=$( (find -L x64/renderer/src x64/renderer/linux x64/renderer/rt_vk gen -type f \( -name '*.cpp' -o -name '*.h' -o -name '*.inl' -o -name '*.hlsl' -o -name '*.hlsli' -o -name '*.comp' \); echo x64/renderer/r4core.cpp) | LC_ALL=C sort | xargs cat | sha256sum | cut -c1-16)
printf 'extern "C" __attribute__((used, visibility("default"))) const char bsp_r4_src_id[] = "BSP_R4_SRC_ID=%s";\n' $RID > r4id.h
DX=$B/dxvk/include/dxvk; RF="-std=c++17 -O2 -g1 -fno-strict-aliasing -w"
RI="-Ix64/renderer/src/host_dx11 -Ix64/renderer/linux -include win_shim.h -I$DX -Ix64/renderer/src -I. -Ix64/clean/gen_src/modules/ocean/include -Igen -I$B/vkh"
cc2() { local o=$1; shift; local k
  for k in 1 2 3 4 5; do nice -n 10 g++ "$@" -o ../new_o/$o.a.o 2> $o.err & local p=$!; nice -n 10 g++ "$@" -o ../new_o/$o.b.o 2> $o.err2; local r2=$?; wait $p; local r1=$?
    [ $r1$r2 = 00 ] && cmp -s ../new_o/$o.a.o ../new_o/$o.b.o && { mv ../new_o/$o.a.o ../new_o/$o.o; rm -f ../new_o/$o.b.o; return 0; }
    grep -qE "internal compiler error|Segmentation" $o.err $o.err2 || [ $r1$r2 = 00 ] || [ $r1 != $r2 ] || return 1; echo "$o: compiler crash or two different results (try $k), again"; done; return 1; }
cc2 r4core $RF $RI -DBSP_R4_LIB -include $PWD/r4id.h -c x64/renderer/r4core.cpp & a=$!
# flags of d3d9/linux/build_l4.sh
cc2 ring -std=c++20 -O2 -g1 -fno-strict-aliasing -fpermissive -w -DNOMINMAX -include x64/d3d9/linux/d3d9_posix.h -include x64/clean/own/exe/addresses.h -Ix64/renderer/linux -I$DX -Ix64/clean -Ix64/clean/gen_src/modules/render_core -Ishared -Ix64 -c x64/d3d9/ring.cpp & b=$!
cc2 win_shim_impl -std=c++20 -O2 -g1 -fno-strict-aliasing -fpermissive -w -DNOMINMAX -include x64/d3d9/linux/d3d9_posix.h -include x64/clean/own/exe/addresses.h -Ix64/renderer/linux -I$DX -Ix64/clean -Ishared -Ix64 -c x64/renderer/linux/win_shim_impl.cpp & s=$!   # linuxopts: namedEvent
wait $a || { grep -h error r4core.err | head -12; fail "compile r4core"; }; wait $b || { grep -h error ring.err | head -12; fail "compile ring"; }; wait $s || { grep -h error win_shim_impl.err | head -12; fail "compile win_shim_impl"; }
cd $B/x64 && OBJ=$(grep -m1 -o ' o/bootm_main_linux_rows.o .* o/boot_kobj.o ' m2_make.log | sed "s,\.\./r4/r4core\.o,$L/new_o/r4core.o,g; s,\.\./l4/o/d3d9/ring\.o,$L/new_o/ring.o,g; s,[^ ]*/win_shim_impl\.o,$L/new_o/win_shim_impl.o,g"); [ -n "$OBJ" ] || fail "link line"
grep -q "$L/new_o/ring.o" <<< "$OBJ" && grep -q "$L/new_o/r4core.o" <<< "$OBJ" || fail "link line has no ring.o / r4core.o: $(tr ' ' '\n' <<< "$OBJ" | grep -E 'ring|r4core')"
SHIM=o/glibc235_shim.o; [ -s $SHIM ] || SHIM=$B/new_o/shim_rt.o; [ -s $SHIM ] || fail "glibc shim"
nice -n 10 g++ -no-pie -pthread -Wl,-Ttext-segment=0x70000000 -Wl,--section-start=.kuser_page=0x7FFE0000 -o $L/bsp_native.new $OBJ -Wl,--whole-archive ../rows/rows.a -Wl,--no-whole-archive ../rows/o/k3_exe.o -Wl,--start-group ../core/core.a -Wl,--end-group \
  $P0/lib/libdxvk_d3d11.so.0 $P0/lib/libdxvk_dxgi.so.0 $SHIM -L$B/gcc13 -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf -Wl,--allow-shlib-undefined -ldl -lpthread 2> $L/link.err \
  || { grep -o "undefined reference to [^']*'[^']*'\|multiple definition.*" $L/link.err | sort | uniq -c | sort -rn | head -20; tail -3 $L/link.err; fail link; }
cd $L; grep -aq "BSP_R4_SRC_ID=$RID" bsp_native.new || fail "the program does not carry the renderer $RID"
Q=pkg_$N; rm -rf $Q; cp -a $P0 $Q || fail "package copy"; mv bsp_native.new $Q/bin/bsp_native; cp src/linux_pkg/bsp.sh $Q/bsp.sh; chmod 755 $Q/bin/bsp_native $Q/bsp.sh; sed -i "s/^renderer_id .*/renderer_id $RID/; s/^renderer .*/renderer lxmsaa_lane/" $Q/BUILD.txt
python3 - $Q <<'P' || fail manifest
import hashlib, os, sys
q = sys.argv[1]; f = q + '/MANIFEST.tsv'; out = []; done = 0
for l in open(f, encoding='utf-8', newline=''):
    c = l.rstrip('\r\n').split('\t')
    if c[0] in ('bin/bsp_native', 'BUILD.txt', 'bsp.sh'): p = q + '/' + c[0]; l = '\t'.join([c[0], str(os.path.getsize(p)), hashlib.sha256(open(p, 'rb').read()).hexdigest()] + c[3:]) + '\n'; done += 1
    out.append(l)
open(f, 'w', encoding='utf-8', newline='').write(''.join(out)); sys.exit(done != 3)
P
echo "AA LANE BUILT $Q renderer $RID"
