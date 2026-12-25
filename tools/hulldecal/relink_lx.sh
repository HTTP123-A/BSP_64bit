#!/bin/bash
# relink_lx.sh LANE [COMMIT] [PKG] - Linux check of a hull decal change before a train: bsp_native of the train lane LANE (A40, e.g. t5lx; only read)
# relinked with the decal files, in an own copy of the lane. Files: this worktree's (no COMMIT, or "."), or those of COMMIT merged onto the commit the lane
# was built from (git merge-tree, its lane_stamp.txt; a conflict stops), so that two programs (before / after) stand on the same base.
# The changed units alone are compiled (make / build_l4.sh by time stamps and the renderer's source id), the link words are m7_build.sh's (glibc 2.35 shim,
# static libstdc++). Then <agents>/HD_AG/PKG (default pkg_fix) = a package of it by the lane's pack.py (all its checks).
# HD_AG = the job's folder on the A40 (default decaljit): <HD_AG>/lane = the lane copy, made once (rm it to take a newer lane). WORK = where the fxc header goes.
set -e
LANE=${1:?lane}; COMMIT=${2:-.}; PKG=${3:-pkg_fix}; AG=${HD_AG:-decaljit}
H="$(cd "$(dirname "$0")/../.." && pwd)"; W=${WORK:-/d/BSP_work/max_decaljit/lx}; ST=$W/st_$PKG; rm -rf "${ST:?}"; mkdir -p $ST; R=src/x64/renderer/src/host_dx11; O=src/x64/clean/own
case "$LANE$PKG$AG" in *[!A-Za-z0-9_]*) echo "bad name"; exit 2;; esac
read -r J A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}" && A=${A%$'\r'} && [ -n "$A" ] || { echo "no a40_ssh.txt (jump host and A40 name, not in git)"; exit 2; }
far() { ssh -o BatchMode=yes -o ServerAliveInterval=20 $J "ssh -o BatchMode=yes -o ServerAliveInterval=20 $A '$1'"; }
# 1 the own copy of the lane: only of a finished one (pkg and stamp name the same tree, nothing in it changes while it is copied)
far "AG=$AG LANE=$LANE bash -s" <<'R'
set -e; cd /dev/shm/t2home/bsp_ci/agents; mkdir -p $AG; L=$AG/lane; [ -d $L ] && { echo "lane copy: $(head -1 $L/lane_stamp.txt)"; exit 0; }
state() { cat $LANE/lane_stamp.txt; find $LANE/x64 $LANE/rows $LANE/l4 $LANE/r4 $LANE/core $LANE/pkgsrc -type f -newer $LANE/lane_stamp.txt -path '*[.]cpp' | head -3; stat -c %Y $LANE/x64 $LANE/rows/rows.a $LANE/r4/r4core.o; }
head -1 $LANE/lane_stamp.txt; T=$(awk '/^tree/ {print $2}' $LANE/lane_stamp.txt); grep -q "$T" $LANE/pkgsrc/BUILD.txt || { echo "STOP: the lane is not finished (pkgsrc is of $(head -1 $LANE/pkgsrc/BUILD.txt), stamp $T)"; exit 3; }
S=$(state); rm -rf $L.tmp; mkdir $L.tmp; for d in x64 l4 rows core r4 pkgsrc linux_pkg shader_cache_tree lane_stamp.txt; do cp -a $LANE/$d $L.tmp/ & done; wait
[ "$S" = "$(state)" ] || { rm -rf $L.tmp; echo "STOP: the lane changed while it was copied"; exit 3; }; mv $L.tmp $L; echo "lane copied $(du -sm $L | cut -f1) MB"
R
BASE=$(far "awk \"/^tree/ {print \\\$2}\" /dev/shm/t2home/bsp_ci/agents/$AG/lane/lane_stamp.txt"); [ ${#BASE} = 40 ] || { echo "no base commit in the lane copy ($BASE)"; exit 2; }
# 2 the files
FILES="$R/hull_decal_packet.h $R/hull_decal_shake.h $R/hull_decal_parts.h $R/hull_decal_vs.h $R/thin_aa.inl $R/bsp_r4host_hulldecal.inl $R/hull_decal_ps.hlsl $R/bsp_r4host.cpp $O/fx/hull_decals.cpp $O/fx/hull_decals.h $O/ships/hits.cpp $O/shared/exe_fields.h"
if [ "$COMMIT" = . ]; then git -C "$H" merge-base --is-ancestor $BASE HEAD || { echo "STOP: this tree does not contain the lane's commit ${BASE:0:9}: name a COMMIT (it is merged onto the lane's)"; exit 3; }
  for f in $FILES; do cp "$H/$f" $ST/; done; FROM="worktree $(git -C "$H" rev-parse --short=9 HEAD)$(git -C "$H" diff --quiet HEAD || echo +changes)"
else TR=$(git -C "$H" merge-tree --write-tree $BASE "$COMMIT" | head -1) || { echo "STOP: $COMMIT does not merge onto ${BASE:0:9}"; exit 3; }
  for f in $FILES; do git -C "$H" show "$TR:$f" > $ST/${f##*/}; done; FROM="$(git -C "$H" rev-parse --short=9 "$COMMIT") on ${BASE:0:9}"; fi
FXC=$(ls -d /c/Program\ Files\ \(x86\)/Windows\ Kits/10/bin/*/x64/fxc.exe | tail -1)
"$FXC" -nologo -T ps_5_0 -O3 -E PS_HullDecal -Vn g_psHullDecal -Fh "$(cygpath -w $ST/hull_decal_ps.h)" "$(cygpath -w $ST/hull_decal_ps.hlsl)" > /dev/null
"$FXC" -nologo -T ps_5_0 -O3 -E PS_HullDecalParts -Vn g_psHullDecalParts -Fh "$(cygpath -w $ST/hull_decal_parts_ps.h)" "$(cygpath -w $ST/hull_decal_ps.hlsl)" > /dev/null
sed -i 's/\r$//' $ST/*; echo "files: $FROM"; (cd $ST && sha256sum * | cut -c1-12,65-)
tar -C $ST -czf - . | far "rm -rf /dev/shm/t2home/bsp_ci/agents/$AG/st_$PKG && mkdir -p /dev/shm/t2home/bsp_ci/agents/$AG/st_$PKG && tar -xzmf - -C /dev/shm/t2home/bsp_ci/agents/$AG/st_$PKG"
# 3 compile, link, pack
far "AG=$AG PKG=$PKG FROM=\"$FROM\" bash -s" <<'R'
set -e
export HOME=/dev/shm/t2home DXVK=/dev/shm/t2home/bsp_native/dxvk-pkg CPATH=/dev/shm/t2home/bsp_native/inc_extra GV=/dev/shm/t2home/bsp_native/tools/bin/glslangValidator
renice -n 19 $$ > /dev/null; A=$HOME/bsp_ci/agents; L=$A/$AG/lane; ST=$A/$AG/st_$PKG
exec 8> $A/$AG/relink.lock; flock 8           # one relink at a time in this lane copy
put() { cmp -s $1 $2 || cp $1 $2; }       # only what differs gets a new time stamp
D=renderer/src/host_dx11
for f in hull_decal_packet.h hull_decal_shake.h hull_decal_parts.h hull_decal_vs.h thin_aa.inl bsp_r4host_hulldecal.inl hull_decal_ps.hlsl bsp_r4host.cpp; do put $ST/$f $L/l4/x64/$D/$f; done
put $ST/hull_decal_ps.h $L/l4/gen/hulldecal/hull_decal_ps.h; put $ST/hull_decal_parts_ps.h $L/l4/gen/hulldecal/hull_decal_parts_ps.h; put $ST/hull_decal_packet.h $L/rows/$D/hull_decal_packet.h; for f in fx/hull_decals.cpp fx/hull_decals.h ships/hits.cpp shared/exe_fields.h; do put $ST/${f##*/} $L/rows/clean/own/$f; done
cd $L/rows; t=$SECONDS; make -n -f rows.mk rows.a > plan.txt 2>&1 || true; echo "rows to compile: $(grep -c -- '-MMD' plan.txt || true)"
make -j20 -f rows.mk rows.a > rows_make2.log 2>&1 || { tail -20 rows_make2.log; exit 1; }; ! grep '^FAIL ' rows_make2.log || exit 1; echo "rows.a $((SECONDS - t)) s"
cd $L/x64; t=$SECONDS; rm -f bsp_boot_rows; nice -n 10 gcc -std=c11 -O2 -fPIC -fvisibility=hidden -c clean/linux/boot/glibc235_shim.c -o o/glibc235_shim.o
M2_RPATH= M2_LINK_EXTRA="$PWD/o/glibc235_shim.o -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf" bash clean/linux/boot/m2_build.sh || { tail -5 ../l4/build_l4.txt; exit 1; }
echo "link $((SECONDS - t)) s"; P=$A/$AG/$PKG; RID=$(grep -aoE "BSP_R4_SRC_ID=[0-9a-f]{16}" bsp_boot_rows | head -1 | cut -d= -f2); t=$SECONDS
# the real packer with the lane's own inputs (m7_build.sh's line): it asks the new program for its shaders, writes need.tsv and MANIFEST.tsv, and verifies
[ ! -d $A/$AG/shc_new ] || { cp $A/$AG/shc_new/*.dxbc $L/shader_cache_tree/; sort -u $A/$AG/shc_new/index.tsv $L/shader_cache_tree/index.tsv > $L/index.new; mv $L/index.new $L/shader_cache_tree/index.tsv; }      # shaders this tree changes: the new entries of tools/shader_cache/dump.py, put there before
B=$A/$AG/BUILD_$PKG.txt; rm -rf $P; sed "s/^renderer_id .*/renderer_id $RID/" $L/pkgsrc/BUILD.txt > $B; echo "variant hulldecal relink: $FROM" >> $B
python3 -B $L/linux_pkg/pack.py --stamp $B --native $PWD/bsp_boot_rows --bink $A/linux_p/libbink64.so --dxvk $L/pkgsrc/dxvk \
    --shader-cache $L/shader_cache_tree --game $L/pkgsrc/game --out $P | tail -3; echo "pack $((SECONDS - t)) s"
cd $P; ./bsp.sh --selftest | tail -1; [ -n "$RID" ] && grep -aq "BSP_R4_SRC_ID=$RID" bin/bsp_native || { echo "STOP: the packed program is not the linked one"; exit 1; }
echo "PKG $PKG id $(sha256sum MANIFEST.tsv | cut -c1-16) renderer $RID | $FROM | glibc $(objdump -T bin/bsp_native | grep -o "GLIBC_2\.[0-9]*" | sort -V | tail -1) | probe meter $(grep -ac "shake of the marks on" bin/bsp_native)"
R
