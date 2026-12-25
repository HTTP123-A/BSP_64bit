#!/bin/bash
# linux_sweep.sh DUMP_OUT GEN_DIR OCEAN_DIR [WORK] - the renderer's shader sweep as g++ builds it, on a Linux machine (default the A40), against a cache made by dump.py: the
# Linux program must ask for the very same keys as the Windows one. No game, no GPU, no window. Then the plants (real program, real cache): an entry
# removed, one damaged, one source changed -> the program must say MISS and end with 1 each time.
#   DUMP_OUT   dump.py's OUT (analysis/, cache/, need.tsv)        GEN_DIR    obj/renderer/gen of a finished Windows build (fxc headers)
#   OCEAN_DIR  vendor/src32/src/modules/ocean of that build       WORK       folder on the machine (default /dev/shm/t4_shader, emptied at the end unless KEEP=1)
# Env: SW_SSH = command that runs a script given on stdin there; SW_DXVK = DXVK-native prefix there; SW_VK = Vulkan-Headers include folder if the machine has none.
# Last line: LINUX SWEEP PASS | FAIL.
set -o pipefail
D="$(cd "$1" && pwd)"; GEN="$(cd "$2" && pwd)"; OC="$(cd "$3" && pwd)"; W="${4:-/dev/shm/t4_shader}"; H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../src/x64" && pwd)"
[ -n "$SW_SSH" ] || { echo "linux_sweep: SW_SSH is not set"; exit 2; }; : "${SW_DXVK:?DXVK-native prefix on the machine}"
# each folder goes over as a tar of its own (no copy on this side)
part() { local d="$1" t="$2"; shift 2; printf 'mkdir -p %s/%s && base64 -d <<"EOB" | tar -C %s/%s -xzmf - || { echo NOT SENT; exit 1; }\n' "$W" "$t" "$W" "$t"; tar -C "$d" -czf - "$@" | base64 -w 60000; printf 'EOB\n'; }
send() { printf 'rm -rf %s\n' "$W"; part "$X64/renderer" x64/renderer src linux tests rt_vk r4core.cpp; part "$X64/d3d9" x64/d3d9 .; part "$X64/clean/linux/native_player" x64/clean/linux/native_player .
  part "$X64/runtime" x64/runtime async_log.h; part "$X64/../shared" shared .; part "$GEN" gen .; part "$OC" ocean include src; part "$D" . analysis cache need.tsv; part "$H" shader_cache_tools shcache.py known_bad.txt prewarm_check.py; part "$H/../linux_pkg" linux_pkg bsppkg.py pack.py test_pkg.py; echo 'echo SENT'; }
send | bash -c "$SW_SSH" | tail -1 | grep -q SENT || { echo "LINUX SWEEP FAIL: could not send"; exit 1; }
{ printf 'W=%s; DXVK=%s; KEEP=%s; VK=%s\n' "$W" "$SW_DXVK" "$KEEP" "$SW_VK"; cat <<'R'
cd "$W" || exit 1; mkdir -p o; renice -n 19 $$ > /dev/null
RI="-Ix64/renderer/src/host_dx11 -Ix64/renderer/linux -include win_shim.h -I$DXVK/include/dxvk -Ix64/renderer/src -Ishared -I. -Iocean/include -Igen ${VK:+-I$VK}"
F="-std=c++17 -O1 -fno-strict-aliasing -w"; fail=0; p=()
g++ $F $RI -DBSP_R4_LIB -c x64/renderer/r4core.cpp -o o/r4core.o 2> o/r4core.err & p+=($!)
for n in scalar sse2 foam host; do g++ $F $RI -c ocean/src/ocean_$n.cpp -o o/ocean_$n.o 2>> o/ocean.err & p+=($!); done
g++ $F $RI -mavx2 -mfma -c ocean/src/ocean_avx2.cpp -o o/ocean_avx2.o 2>> o/ocean.err & p+=($!)
g++ $F $RI -c x64/renderer/linux/win_shim_impl.cpp -o o/win_shim_impl.o 2> o/shim.err & p+=($!)
g++ $F $RI -c x64/renderer/linux/r4api_linux.cpp -o o/r4api_linux.o 2> o/api.err & p+=($!)
g++ $F -c x64/renderer/tests/sweep_linux.cpp -o o/sweep_linux.o & p+=($!)
for x in "${p[@]}"; do wait $x || fail=1; done
[ $fail = 0 ] || { head -c 3000 o/*.err; echo "LINUX SWEEP FAIL: compile"; exit 1; }
# rtvk::* (ray tracing side path) is not linked: the sweep never calls it
g++ -o sweep_linux o/*.o -L$DXVK/lib/x86_64-linux-gnu -ldxvk_d3d11 -ldxvk_dxgi -ldl -lpthread -Wl,-rpath,$DXVK/lib/x86_64-linux-gnu -Wl,--unresolved-symbols=ignore-all 2> link.err || { head -20 link.err; echo "LINUX SWEEP FAIL: link"; exit 1; }
go() { rm -f $1.log need_$1.tsv; BSP_SHADER_CACHE_DIR=$W/cache BSP_SHADER_NEED=$W/need_$1.tsv ./sweep_linux $W/${2:-analysis} $W/$1.log > $1.out 2>&1; echo $?; }
t0=$(date +%s%N); r=$(go real); echo "sweep of the Linux program: exit $r, $(( ($(date +%s%N) - t0) / 1000000 )) ms"; grep -h 'shader sweep:\|SHADER SWEEP\|asked for' real.log | cut -c16-
keys() { grep -v '^#' "$1" | cut -f1 | LC_ALL=C sort; }
A=$(comm -23 <(keys need.tsv) <(keys need_real.tsv) | wc -l); B=$(comm -13 <(keys need.tsv) <(keys need_real.tsv) | wc -l)
echo "keys: Windows $(keys need.tsv | wc -l), Linux $(keys need_real.tsv | wc -l), only Windows $A, only Linux $B"
ok=1; [ "$r" = 0 ] && [ "$A" = 0 ] && [ "$B" = 0 ] || { ok=0; grep -h 'CACHE MISS' real.log | head -10 | cut -c1-260; }
python3 -B shader_cache_tools/shcache.py flight real.log --need need.tsv | tail -2 | grep -q 'FLIGHT PASS' && echo "judge on the program's log: PASS" || { ok=0; echo "judge on the program's log: FAIL"; }
# the shaders made ahead of play are the ones the draws ask for, on real threads, with its plants (shader_prewarm_check.inl)
python3 -B shader_cache_tools/prewarm_check.py "$W" ./sweep_linux || ok=0
key() { awk -F'\t' -v n="$1" '$2 == n {print $1; exit}' need.tsv; }
plant() { # name, what the log must say
  local r; r=$(go plant ${3:-analysis}); local l; l=$(grep -h 'CACHE MISS' plant.log | head -1 | cut -c16-190); local n; n=$(grep -c 'CACHE MISS' plant.log); local j; j=$(python3 -B shader_cache_tools/shcache.py flight plant.log | tail -1)
  if [ "$r" = 1 ] && grep -q "$2" plant.log && [[ "$j" == *"FLIGHT FAIL"* ]]; then echo "PLANT CAUGHT: $1 -> exit 1, $n miss: $l"; else echo "PLANT MISSED: $1 (exit $r) $l"; ok=0; fi; }
K=$(key sun); mv cache/$K.dxbc held; plant "entry of sun removed" "MISS sun .*no entry"; mv held cache/$K.dxbc
K=$(key flags); cp cache/$K.dxbc held; printf '\x5a' | dd of=cache/$K.dxbc bs=1 seek=300 conv=notrunc status=none; plant "one byte of flags damaged" "MISS flags .*corrupt"; mv held cache/$K.dxbc
cp -r analysis analysis2; sed -i '1s/$/ changed/' analysis2/shaders_sm5/ship0F3.pso.hlsl; plant "source of ship0F3.pso changed, cache not made again" "MISS ship0F3.pso.hlsl .*stale" analysis2
# the packing step (pack.py ask_program + fill_cache) with this program in bsp_native's place: whole cache accepted, one with a missing entry refused
cat > packstep.py <<'P'
import os, shutil, sys
sys.path.insert(0, 'linux_pkg'); import bsppkg, pack
W = os.getcwd(); out = W + '/pkg'; shutil.rmtree(out, ignore_errors=True); os.makedirs(out + '/bin'); os.makedirs(out + '/lib'); os.makedirs(out + '/game')
shutil.copy('sweep_linux', out + '/bin/bsp_native'); os.symlink(W + '/analysis', out + '/game/analysis')
def step(cache):
    shutil.rmtree(out + '/shader_cache', ignore_errors=True); shutil.copytree(cache, out + '/shader_cache')
    need, said = pack.ask_program(out)
    if not need: return ['no list: ' + said]
    p = pack.fill_cache(cache, need, out); return p or bsppkg.cache_problems(out + '/shader_cache', native=out + '/bin/bsp_native', exact=True)
good = step('cache'); print('packing step, whole cache: %s' % (good[:3] or 'accepted, %d entries' % (len(os.listdir(out + '/shader_cache')) - 2)))
shutil.copytree('cache', 'cache2'); k = sys.argv[1]; os.remove('cache2/%s.dxbc' % k); bad = step('cache2')
print('PLANT %s: packing step, one entry removed -> %s' % ('CAUGHT' if len(bad) == 1 and bad[0].startswith('MISSING thin_gs') else 'MISSED', bad[:3]))
sys.exit(bool(good) or len(bad) != 1)
P
LD_LIBRARY_PATH=$DXVK/lib/x86_64-linux-gnu python3 -B packstep.py "$(key thin_gs)" || ok=0
r=$(go again); [ "$r" = 0 ] && echo "after the plants: exit 0" || { ok=0; echo "after the plants: exit $r"; }
cd /; [ "$KEEP" = 1 ] || rm -rf "$W"
[ $ok = 1 ] && echo "LINUX SWEEP PASS" || echo "LINUX SWEEP FAIL"
R
} | bash -c "$SW_SSH" | tee "$D/linux_sweep.txt"
tail -1 "$D/linux_sweep.txt" | grep -q 'LINUX SWEEP PASS'
