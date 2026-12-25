#!/bin/bash
# shader_stage.sh (lxcache 23.12) - main PC: the renderer's shader texts and the whole shader cache of THIS tree, made on Windows (tools/shader_cache/
# dump.py: the renderer's own sweep, no flight), into the lane: ~/bsp_ci/agents/$LB_NAME/analysis_win + shader_cache_tree. m7_pack.sh and lane_build.sh
# call it; m2_boot.sh, m3_input.sh, m5_gpu.sh and m7_build.sh use these two folders. There is no other source of shaders on Linux.
# Env: BSP_R4TEST = r4test.exe of this tree's Windows build (default: LB_RGEN's build, else <tree>/out/player/tree_*), M7_SHADERS = local.json "shaders",
#      BSP_SHADER_WORK = work folder, kept between runs so that only changed shaders are compiled (default D:/BSP_work/shader_cache/<LB_NAME>),
#      M7_SHADER_DUMP = a finished dump.py folder to take as it is (its cache/ and need.tsv are checked again here).
# Last line: "SHADERS STAGED <lane> ..." or "SHADERS FAILED: ..." (exit 1).
H="$(cd "$(dirname "$0")" && pwd)"; R="$(cd "$H/../../../../.." && pwd)"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; T="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" | cut -d= -f2)"
N=${LB_NAME:-lxm1}; SH="${M7_SHADERS:-C:/BSP/BSP_Source/assets/shaders}"; TC="$R/tools/shader_cache"
[ -d "$SH/shaders_sm5" ] || { echo "SHADERS FAILED: no shaders_sm5 in $SH (M7_SHADERS)"; exit 1; }
# train 3 (24.12): the dump is skipped when its inputs are unchanged. Key = git trees of src/x64/renderer + tools/shader_cache (committed, no change
# in the work tree), the content of every file under M7_SHADERS, sha256 of r4test.exe. Kept in <work>/stage_key.txt (static check + dump) and in the
# lane (<lane>/shader_key.txt: the upload). SHADER_NO_CACHE=1: always make it. --key: print the key and what a run would do, change nothing.
# --plant: a copy of M7_SHADERS with one byte changed must give another key ("SHADER KEY PLANT CAUGHT").
# No r4test.exe found = no key (the hash of a missing file is the same for every program).
r4exe() { local e="$BSP_R4TEST"; [ -z "$e" ] && [ -n "$LB_RGEN" ] && e="$LB_RGEN/../../../renderer/tests/r4test.exe"; [ -z "$e" ] && e=$(ls "$R"/out/player/tree_*/renderer/tests/r4test.exe 2>/dev/null | LC_ALL=C sort | head -1); echo "$e"; }   # the choice of dump.py
skey() {   # [shaders folder]
  local sh=${1:-$SH} e; e=$(r4exe); [ -s "$e" ] || { echo dirty; return; }
  [ -z "$(git -C "$R" status --porcelain --untracked-files=no -- src/x64/renderer tools/shader_cache)" ] || { echo dirty; return; }
  { echo "renderer $(git -C "$R" rev-parse HEAD:src/x64/renderer) tools $(git -C "$R" rev-parse HEAD:tools/shader_cache)"; echo "r4test $(sha256sum < "$e" | cut -c1-64)"
    (cd "$sh" && find . -type f -print0 | LC_ALL=C sort -z | xargs -0 sha256sum); } | sha256sum | cut -c1-16; }
if [ "$1" = --plant ]; then P=$(mktemp -d); cp -r "$SH/." "$P/"; f=$(cd "$P" && find shaders_sm5 -type f -name "*.hlsl" | LC_ALL=C sort | head -1); k1=$(skey "$P")
  python -c "import sys; p = sys.argv[1]; d = bytearray(open(p, 'rb').read()); d[-1] ^= 1; open(p, 'wb').write(bytes(d))" "$P/$f"; k2=$(skey "$P"); rm -rf "$P"
  [ -n "$k1" ] && [ "$k1" != dirty ] && [ "$k1" != "$k2" ] && echo "SHADER KEY PLANT CAUGHT ($f: one byte -> key $k1 -> $k2: the dump runs again)" || echo "SHADER KEY PLANT MISSED ($k1 $k2)"; exit 0; fi
O="${BSP_SHADER_WORK:-D:/BSP_work/shader_cache/$N}"; KEY=; [ -z "$SHADER_NO_CACHE" ] && [ -z "$M7_SHADER_DUMP" ] && KEY=$(skey); [ "$KEY" = dirty ] && KEY=
OLD=$(cat "$(cygpath -u "$O")/stage_key.txt" 2>/dev/null); LOLD=$([ -n "$KEY" ] && ssh -o BatchMode=yes $T "cat ~/bsp_ci/agents/$N/shader_key.txt 2>/dev/null" < /dev/null)
if [ "$1" = --key ]; then echo "shader key ${KEY:-none (dirty or no cache)}; work folder ${OLD:-none}, lane ${LOLD:-none}: $([ -n "$KEY" ] && [ "$KEY" = "$OLD" ] && echo "dump skipped" || echo "dump runs")$([ -n "$KEY" ] && [ "$KEY" = "$LOLD" ] && echo ", upload skipped")"; exit 0; fi
if [ -n "$KEY" ] && [ "$KEY" = "$OLD" ] && [ -s "$(cygpath -u "$O")/need.tsv" ]; then
  if [ "$KEY" = "$LOLD" ]; then echo "SHADERS STAGED $N: $(grep -vc '^#' "$(cygpath -u "$O")/need.tsv") shaders (unchanged, key $KEY: nothing done)"; exit 0; fi
  echo "shaders: inputs unchanged (key $KEY), the dump of $O is taken again"; M7_SHADER_DUMP="$O"; fi
[ -n "$M7_SHADER_DUMP" ] || python -B "$TC/static_check.py" || { echo "SHADERS FAILED: the renderer can ask for shaders the sweep does not make (above)"; exit 1; }
if [ -n "$M7_SHADER_DUMP" ]; then O="$M7_SHADER_DUMP"; [ -d "$O/analysis" ] && python -B "$TC/shcache.py" check "$O/cache" "$O/need.tsv" || { echo "SHADERS FAILED: $O is not a whole dump.py folder"; exit 1; }
else O="${BSP_SHADER_WORK:-D:/BSP_work/shader_cache/$N}"; E=$(r4exe)
  python -B "$TC/dump.py" "$O" --shaders "$SH" ${E:+--r4test "$E"} || { echo "SHADERS FAILED: dump.py (above)"; exit 1; }
fi
ssh -o BatchMode=yes $T "rm -f ~/bsp_ci/agents/$N/shader_key.txt" < /dev/null   # an upload that stops half way must not leave the key of the one before
put() { ssh -o BatchMode=yes $T "rm -rf ~/bsp_ci/agents/$N/$1 && mkdir -p ~/bsp_ci/agents/$N/$1 && tar -C ~/bsp_ci/agents/$N/$1 -xzf -"; }
tar -czf - -C "$(cygpath -u "$O")/analysis" shaders_bin shaders_sm5 $([ -d "$SH/shader_overlays" ] && echo "-C $(cygpath -u "$SH") shader_overlays") | put analysis_win && tar -czf - -C "$(cygpath -u "$O")/cache" . | put shader_cache_tree || { echo "SHADERS FAILED: copy to the lane"; exit 1; }
[ -n "$KEY" ] && { echo "$KEY" > "$(cygpath -u "$O")/stage_key.txt"; ssh -o BatchMode=yes $T "echo $KEY > ~/bsp_ci/agents/$N/shader_key.txt" < /dev/null; }
echo "SHADERS STAGED $N: $(grep -vc '^#' "$O/need.tsv") shaders${KEY:+ (key $KEY)}"
