#!/bin/bash
# searchlight_lx_build.sh LANE_BASE PKG_BASE NEW_PKG  - runs on the Linux build host (A40, RAM home), called by SEARCHLIGHT_LINUX.sh build TAG: a TEST package with this branch's night-light files, without a full lane build. LANE_BASE (home-relative, e.g.
#   bsp_ci/agents/t3lx) is only read: its x64 / l4 / r4 objects and rows.a are copied once to ~/bsp_ci/agents/ng2sl/lx, core is linked.
#   ~/bsp_ci/agents/ng2sl/src holds the changed files; compiled again: r4core.o (bsp_r4host_night.inl, night_light.hlsl / _ps.h) and
#   own_fx_night_light.o (night_light.h / .cpp, replaced in the private rows.a). Link = m2_build.sh with m7_build.sh's package words.
#   NEW_PKG = PKG_BASE with the new bin/bsp_native, BUILD.txt and their MANIFEST lines; bsppkg.py verify must pass.
set -e
A=$HOME/bsp_ci/agents; B=$HOME/$1; P0=$HOME/$2; P1=$HOME/$3; L=$A/ng2sl/lx; S=$A/ng2sl/src
[ -f $L/ready ] || { rm -rf $L; mkdir -p $L/rows/o; cp -a $B/x64 $B/l4 $B/r4 $L/; ln -s $B/core $L/core; cp -a $B/rows/rows.a $L/rows/; cp -a $B/rows/o/k3_exe.o $L/rows/o/; : > $L/ready; }
for f in bsp_r4host_night.inl night_light.hlsl night_light_ps.h night_light_packet.h; do cmp -s $S/$f $L/l4/x64/renderer/src/host_dx11/$f || { cp $S/$f $L/l4/x64/renderer/src/host_dx11/$f; echo "changed: $f"; }; done
# the clean unit: the base's own compile line, this branch's two files found first (same folder layout in rows_src)
R=$L/rows_src; [ -d $R ] || { mkdir -p $R; for d in $(cd $B/rows && ls -d */ | grep -v '^o/$'); do cp -a $B/rows/$d $R/; done; cp -a $B/rows/*.mk $B/rows/linux_sources.txt $R/; }
cp $S/night_light.h $S/night_light.cpp $R/clean/own/fx/; cp $S/night_light_packet.h $R/renderer/src/host_dx11/
cd $R; C=$(make -n -B -f rows.mk o/own_fx_night_light.o 2>/dev/null | grep -E 'g\+\+.*own/fx/night_light\.cpp' | tail -1); [ -n "$C" ] || { echo "BUILD FAILED: no compile line for own_fx_night_light.o"; exit 1; }
mkdir -p o; (nice -n 10 bash -c "$C") & cpid=$!
cd $L/x64; nice -n 10 gcc -std=c11 -O2 -fPIC -fvisibility=hidden -c clean/linux/boot/glibc235_shim.c -o o/glibc235_shim.o
wait $cpid || { echo "BUILD FAILED: night_light.cpp"; exit 1; }
(cd $L/rows && cp $R/o/own_fx_night_light.o . && ar r rows.a own_fx_night_light.o && rm own_fx_night_light.o) 2>&1
rm -f bsp_boot_rows; M2_RPATH= M2_LINK_EXTRA="$PWD/o/glibc235_shim.o -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf" bash clean/linux/boot/m2_build.sh
rm -rf "$P1"; mkdir -p $(dirname $P1); cp -a $P0 $P1; cp bsp_boot_rows $P1/bin/bsp_native
RID=$(grep -aoE 'BSP_R4_SRC_ID=[0-9a-f]{16}' bsp_boot_rows | head -1 | cut -d= -f2)
sed -i "s/^renderer_id .*/renderer_id $RID/; s/^linked_rows_a .*/linked_rows_a $(sha256sum $L/rows/rows.a | cut -c1-16)/" $P1/BUILD.txt; echo "test_build ng2_searchlight $4" >> $P1/BUILD.txt
python3 -B - $P1 $B/linux_pkg <<'PY'
# the list of shaders the NEW program asks for (pack.py asks it, as for a release), then the MANIFEST lines of what changed
import hashlib, os, sys
r, tools = sys.argv[1:3]; sys.path.insert(0, tools); import pack
sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()
need, said = pack.ask_program(r); print(said)
if not need: sys.exit('BUILD FAILED: ' + said)
old = r + '/shader_cache/need.tsv'; body = lambda p: [l.rstrip('\r\n') for l in open(p, encoding='utf-8') if not l.startswith('# native ')]
new = body(need); print('shader list: %d lines, %s the base package' % (len(new), 'the same as' if new == body(old) else 'DIFFERS from'))
open(old, 'w', encoding='utf-8', newline='\n').write('# native %s\n' % sha(r + '/bin/bsp_native') + '\n'.join(new) + '\n')
m = r + '/MANIFEST.tsv'; out = []
for l in open(m, encoding='utf-8'):
    c = l.rstrip('\n').split('\t')
    if c[0] in ('bin/bsp_native', 'BUILD.txt', 'shader_cache/need.tsv'): l = '\t'.join((c[0], str(os.path.getsize(r + '/' + c[0])), sha(r + '/' + c[0]))) + '\n'
    out.append(l)
open(m, 'w', encoding='utf-8', newline='').writelines(out)
PY
V=$(python3 -B $P1/check/bsppkg.py verify $P1); echo "$V" | tail -2; echo "$V" | grep -q '^PKG PASS' || { echo "BUILD FAILED: the package does not verify"; exit 1; }
echo "BUILT $3 native $(sha256sum $P1/bin/bsp_native | cut -c1-16) renderer id $RID (base $(sha256sum $P0/bin/bsp_native | cut -c1-16))"
