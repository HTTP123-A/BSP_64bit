#!/bin/bash
# rt_replay.sh - RT phase 3 (22.12): deterministic "rt=off is today's renderer" proof. The same recorded game (linuxhost trace.rec,
# r4 records) is replayed off screen through replay_linux built twice: BASE = the renderer of the merge before RT phase 2 (5b21d3152),
# NEW = this tree. Shots of frames 3, 6, 10 must be byte-identical with rt=0; rt=1 must differ (and the plant rt_plant=1 too).
# Run on big in <lane>/r3rt (made from linux_native/r3: gen/, shared/, modules/, analysis/, clean/, d3d9/) with base.tgz + new.tgz
# (git archive of src/x64/renderer). env: DXVK (patched dxvk-native of the lane), TRACE.
set -u
DXVK="${DXVK:-$HOME/bsp_ci/agents/rt_vk/dxvk-native}"; TRACE="${TRACE:-$HOME/bsp_ci/agents/linuxhost/traces/trace.rec}"
GV=/mnt/bspfast/bsp_native/tools/bin/glslangValidator
I="-Irenderer/src/host_dx11 -Irenderer/linux -include win_shim.h -I$DXVK/include/dxvk -Irenderer/src -I. -Imodules/ocean/include -Igen"
F="-std=c++17 -O2 -g1 -fno-strict-aliasing -Wno-format-security -Wno-subobject-linkage -Wno-format-extra-args -w"
OPT="lean=2,white_guard=0,ocean_v5_foam2=1,ocean_v5_preset=3,ocean_v5=1,ocean_v5_wake=1,aniso=16,a2c=0,aa=0,tonemap=4,shadow_zbias=20,scene_cull=2,post_native=1"
# SAN=1 (phase 5): only a "san" build of this tree with the address sanitizer, replayed with rt=1 (q0, q1, worker on / off): the game itself
# cannot run under GCC's ASan (its fixed shadow 0x7fff8000.. covers the guest's 32-bit space and native64's 4-8 GB block), the replay can
SANF=; [ "${1:-}" = san ] && SANF="-fsanitize=address -fno-omit-frame-pointer -g"
build() {   # $1 = base|new|san
  rm -rf renderer; mkdir renderer; tar -xzf $1.tgz --strip-components=3 -C renderer src/x64/renderer || return 1
  local x=""
  if [ -f renderer/rt_vk/rt_vk.cpp ]; then
    mkdir -p o_$1; ( cd renderer/rt_vk && $GV -V --target-env vulkan1.2 -DMODE=1 --vn spv_shadow rt_shade.comp -o rt_shadow.spv.h >/dev/null && $GV -V --target-env vulkan1.2 -DMODE=2 --vn spv_reflect rt_shade.comp -o rt_reflect.spv.h >/dev/null ) || return 1
    nice -n 10 g++ -std=c++17 -O2 -g1 $SANF -w -Irenderer/rt_vk -I$DXVK/include/dxvk -c renderer/rt_vk/rt_vk.cpp -o o_$1/rt_vk.o || return 1; x=o_$1/rt_vk.o
  fi
  nice -n 10 g++ $F $SANF $I -DBSP_R4_LIB -c renderer/r4core.cpp -o o_$1/r4core.o 2>o_$1/err.txt || { tail -5 o_$1/err.txt; return 1; }
  nice -n 10 g++ $F $I -c renderer/linux/win_shim_impl.cpp -o o_$1/win_shim_impl.o && nice -n 10 g++ $F $SANF $I -c renderer/linux/replay_linux.cpp -o o_$1/replay_linux.o || return 1
  nice -n 10 g++ $SANF -o replay_$1 o_$1/r4core.o o/ocean_*.o o_$1/win_shim_impl.o o_$1/replay_linux.o $x -L$DXVK/lib/x86_64-linux-gnu -ldxvk_d3d11 -ldxvk_dxgi -ldl -lpthread -Wl,-rpath,"$DXVK/lib/x86_64-linux-gnu" || return 1
  echo "built replay_$1"
}
run() {   # $1 binary  $2 tag  $3 extra options
  rm -f shot_$2_*.png
  xvfb-run -a -n 200 env SDL_VIDEODRIVER=x11 DXVK_LOG_LEVEL=none ./replay_$1 file=$TRACE analysis=analysis shots=3,6,10 shots_to=shot_$2 "options=$OPT$3" log=log_$2.txt > out_$2.txt 2>&1
  echo "$2: $(grep -h SUMMARY out_$2.txt | cut -c1-120) | $(for f in 3 6 10; do md5sum shot_$2_$f.png 2>/dev/null | cut -c1-12; done | tr '\n' ' ')"
}
mkdir -p o_base o_new o_san
if [ -n "$SANF" ]; then   # tar of this tree: new.tgz
  cp new.tgz san.tgz && build san || { echo "RT REPLAY SAN BUILD FAILED"; exit 1; }
  export ASAN_OPTIONS="detect_leaks=0:halt_on_error=1:alloc_dealloc_mismatch=0:detect_odr_violation=0:log_path=$PWD/asan_log"; rm -f asan_log*
  for o in ",rt=1" ",rt=1,rt_q=1" ",rt=1,rt_q=1,rt_worker=0" ",rt=1,rt_q=2,rt_check=6" ",rt=1,rt_plant=4"; do run san "san$(echo $o | tr -dc 'a-z0-9_')" "$o"; done
  ok=$(grep -l "SUMMARY frames=30" out_san*.txt 2>/dev/null | wc -l)
  if ls asan_log* > /dev/null 2>&1; then echo "RT REPLAY ASAN: ERRORS"; head -40 asan_log*
  elif [ "$ok" = 5 ]; then echo "RT REPLAY ASAN: no errors in 5 replays (rt=1 q0 / q1 / q1 worker off / q2 + check / race plant)"
  else echo "RT REPLAY ASAN: NOT RUN ($ok of 5 replays finished; 22.12 on big: NVIDIA vkCreateDevice fails with VK_ERROR_INITIALIZATION_FAILED under GCC's ASan)"; fi
  exit 0
fi
# the base binary does not change: built once (REBUILD_BASE=1 forces it)
[ "${SKIP_BUILD:-0}" = 1 ] || { { { [ -x replay_base ] && [ "${REBUILD_BASE:-0}" != 1 ]; } || build base; } && build new; } || { echo "RT REPLAY BUILD FAILED"; exit 1; }
run base base_off ""
run new new_off ",rt=0"
run new new_on ",rt=1"
run new new_plant ",rt=1,rt_plant=1"
h() { for f in 3 6 10; do md5sum shot_$1_$f.png 2>/dev/null | cut -c1-32; done | tr '\n' ' '; }
[ -n "$(h base_off)" ] && [ "$(h base_off)" = "$(h new_off)" ] && echo "RT OFF REPLAY IDENTICAL PASS (3 frames, base 5b21d3152 vs this tree rt=0)" || echo "RT OFF REPLAY IDENTICAL FAIL"
[ "$(h new_on)" != "$(h new_off)" ] && echo "RT ON REPLAY differs from rt=0 (as it must)" || echo "RT ON REPLAY same as rt=0 (RT not active in this trace?)"
grep -h "RT on\|RT unavailable\|RT shadows on\|RT: " log_new_on.txt | head -3
