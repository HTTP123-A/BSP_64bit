#!/bin/bash
# lx_variant.sh NAME [GEN] - a Linux package variant with THIS worktree's renderer, facade and clean C++, without a whole lane build (24.12).
#   The lane ng2vis_l on the A40 is a private copy of a finished lane; only files that differ from BASE (default t3prep 57442efbd) are sent, make builds
#   what they touch (renderer 1 unit, rows by their .d files), one link, and $BASE_DIR/pkgs/NAME = hard links of the frozen package + the new program,
#   bsp_ultra.ini and the sun shaders + a new manifest. GEN = folder with ocean_v5/*.h of this tree's sea shader (fxc on Windows; build.py's lines).
#   VAR_LANE = the lane folder on the A40 (one per source tree: a lane keeps the files it was sent, two trees in one lane would mix).
#   Fly it with PKGV=NAME in job.env. Last line: "VARIANT <NAME> program <sha16>" or "VARIANT FAILED ...". Not a release: the train builds that.
H="$(cd "$(dirname "$0")" && pwd)"; R="$(cd "$H/../.." && pwd)"; N=${1:?name}; GEN=${2:-D:/BSP_work/ng2_visuals/gen}; B=${VAR_BASE:-57442efbd}; PK=${VAR_PKG:-ng2vis/pkg}   # PKG = the finished package on the A40 the variant starts from (below agents/)
case "$N" in *[!A-Za-z0-9_]*) echo "bad name"; exit 2;; esac
S="$(mktemp -d)"; mkdir -p "$S/src" "$S/gen" "$S/sc"; cd "$R" || exit 2
# partial checkout: only files that are on the disk count (--diff-filter=AM against the base, never deletions); new files too
{ git diff --name-only --diff-filter=AM $B -- src/x64 config/game; git ls-files -o --exclude-standard -- src/x64; } | sort -u > "$S/files.txt"
while read -r f; do mkdir -p "$S/src/$(dirname "$f")"; cp "$f" "$S/src/$f"; done < "$S/files.txt"
cp -r "$GEN/ocean_v5" "$S/gen/"; python -B "$H/sun_cache.py" "$R" "$(cygpath -w "$S/sc")" || { echo "VARIANT FAILED sun shaders"; exit 1; }
SH=${VAR_SHADERS:-C:/BSP/BSP_Source/assets/shaders}; python -B "$H/sea_vs_cache.py" "$R" "$SH" "$(cygpath -w "$S/sc")" || { echo "VARIANT FAILED sea VS"; exit 1; }   # the sea VS holds wake_s2.hlsli: other text, other key
cat > "$S/build.sh" <<'EOF'
set -u; N=$1; export HOME=/dev/shm/t2home; A=$HOME/bsp_ci/agents; L=$A/$2; V=$A/ng2vis; J=$V/in_$N; fail() { echo "VARIANT FAILED $*"; exit 1; }
renice -n 10 $$ > /dev/null; exec 8> $V/build_$2.lock; flock 8; cd $J/src
find . -type f | sed 's|^\./||' | while read -r f; do case $f in
  src/x64/clean/*) for d in $L/rows/${f#src/x64/} $L/x64/${f#src/x64/} $L/l4/x64/${f#src/x64/}; do [ -d $(dirname $d) ] && { [ -f $d ] || [ "$d" = "$L/rows/${f#src/x64/}" ]; } && ! cmp -s $f $d && cp --remove-destination $f $d; done;;
  src/x64/*) for d in $L/l4/x64/${f#src/x64/} $L/x64/${f#src/x64/} $L/rows/${f#src/x64/}; do [ -d $(dirname $d) ] && { [ -f $d ] || [ "$d" = "$L/l4/x64/${f#src/x64/}" ]; } && ! cmp -s $f $d && cp --remove-destination $f $d; done;;
esac; done; for f in $J/gen/ocean_v5/*.h; do d=$L/l4/gen/ocean_v5/$(basename $f); cmp -s $f $d || cp --remove-destination $f $d; done
cd $L/rows && rm -f rows.a && { nice -n 10 make -j24 -f rows.mk rows.a > rows_make.log 2>&1; grep -A3 '^FAIL' rows_make.log | head -12; [ -s rows.a ] || fail "rows ($(tail -3 rows_make.log))"; }
export DXVK=$HOME/bsp_native/dxvk-pkg CPATH=$HOME/bsp_native/inc_extra GV=$A/ng2look_t/glslangValidator   # as the lane scripts do on this machine
cd $L/x64 && export PATH=$HOME/bsp_ci/ccwrap:$PATH M2_RPATH= && export M2_LINK_EXTRA="$PWD/o/glibc235_shim.o -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf"
rm -f bsp_boot_rows; bash clean/linux/boot/m2_build.sh > $J/m2.txt 2>&1 || { grep -h 'error' $L/l4/o/*/*.err 2>/dev/null | head -8; tail -5 $J/m2.txt; fail link; }
P=$V/pkgs/$N; rm -rf $P; mkdir -p $V/pkgs; cp -al $A/$3 $P; cp --remove-destination bsp_boot_rows $P/bin/bsp_native
[ -f $J/src/config/game/bsp_ultra.ini ] && cp --remove-destination $J/src/config/game/bsp_ultra.ini $P/game/bsp_ultra.ini
# the shader cache as pack.py makes it: the lane's cache of its tree + this tree's sun shaders; the new program is asked for its list
C=$J/cache; cp -al $L/shader_cache_tree $C; for k in $(awk -F'\t' '$2 == "sun" || $2 ~ /[|]wake$/ {print $1}' $C/index.tsv); do rm -f $C/$k.dxbc; done; grep -vP '\t(sun|[^\t]*\|wake)\t' $L/shader_cache_tree/index.tsv > $J/ix; cat $J/sc/index.tsv >> $J/ix; cp --remove-destination $J/ix $C/index.tsv; cp --remove-destination $J/sc/*.dxbc $C/
rm -rf $P/shader_cache; cp -a $C $P/shader_cache; cd $P && python3 -B - $L/linux_pkg $C $P <<'PY' || fail "shader cache (above)"
import sys; sys.path.insert(0, sys.argv[1]); sys.dont_write_bytecode = True; import os, pack, bsppkg
c, p = sys.argv[2:]; need, said = pack.ask_program(p)
if not need: sys.exit(said)
wrong = [x for x in pack.fill_cache(c, need, p) if x.split(' ')[0] in ('MISSING', 'STALE', 'CORRUPT', 'OLD', 'no', 'need.tsv')]
if wrong: sys.exit('\n'.join(wrong[:20]))
os.remove(os.path.join(p, 'MANIFEST.tsv')); bsppkg.write_manifest(p)
PY
XDG_DATA_HOME=$J/state ./bsp.sh --selftest 2>&1 | tail -1 | grep -q 'SELFTEST PASS' || { XDG_DATA_HOME=$J/state ./bsp.sh --selftest 2>&1 | grep FAIL | head -5; fail selftest; }
echo "VARIANT $N program $(sha256sum bin/bsp_native | cut -c1-16) $(wc -l < $J/files.txt) files"; rm -rf $J
EOF
read -r BIG A < "${LXF_HOSTS:-C:/BSP/g2d_wt/out/a40_ssh.txt}"; A=${A%$'\r'}
RS() { ssh -o BatchMode=yes -o ConnectTimeout=20 $BIG "ssh -o BatchMode=yes $A '$1'"; }
D=/dev/shm/t2home/bsp_ci/agents/ng2vis/in_$N
tar -C "$S" -czf - . | RS "rm -rf $D && mkdir -p $D && tar -C $D -xzf - && tr -d \"\\r\" < $D/build.sh > $D/b.sh && bash $D/b.sh $N ${VAR_LANE:-ng2vis_l} $PK"; r=$?; rm -rf "$S"; exit $r
