#!/bin/bash
# rt_lane_pctest.sh - renderer changes in the real Linux game without a player.py build: bsp_native linked again ON pctest from the objects of the
# release lane L20.11b (big ~/bsp_ci/agents/l2011, copied once), only the renderer units (r4core.cpp, r4api_linux.cpp, rt_vk.cpp + SPIR-V of
# rt_shade.comp) built from this worktree. Run on the main PC (Git Bash); nothing is built or run on big (files are read from it).
#   bash rt_lane_pctest.sh setup          once: objects, fxc headers, DXVK headers, g++ 13's static runtime and glslang (with its own glibc) to pctest
#                                         ~/bsp_ci/agents/rtlow/lane (~0.5 GB)
#   bash rt_lane_pctest.sh build [NAME]   renderer sources of this worktree (RL_REF=<commit>: of that commit) -> ~/bsp_ci/agents/rtlow/lane/pkg_NAME
#                                         (RL_PATCH=<file>: a git diff put on that staged copy only: probes, plants)
#                                         (default "new"), a copy of the L20.11b package with the new bin/bsp_native. 1-2 minutes.
# Then: RF_PKG='~/bsp_ci/agents/rtlow/lane/pkg_NAME' bash rt_flicker_game.sh go ww2 RESULT_NAME
# The game parts (core, rows, facade) are L20.11b's; only .hlsl whose compiled header is committed (rt_compose_dxbc.h) takes effect, other fxc
# headers (gen/) stay the lane's. Last line: "RT LANE BUILT pkg_NAME renderer <id>" or "RT LANE FAILED <step>".
H="$(cd "$(dirname "$0")" && pwd)"; R="$(cd "$H/../../../.." && pwd)"; MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; J="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" 2>/dev/null | cut -d= -f2)"; W='bsp_ci/agents/rtlow/lane'
S="ssh -o BatchMode=yes -o ConnectTimeout=20 -o ServerAliveInterval=30"
case "$1" in
setup)
  $S $J "cd ~/bsp_ci/agents/l2011 || exit 1; grep -q '^renderer_id' pkgsrc/BUILD.txt && cat pkgsrc/BUILD.txt | $S pctest 'mkdir -p ~/$W && cat > ~/$W/BUILD_lane.txt'
    A=\$(sha256sum core/core.a | cut -c1-16); B=\$(sha256sum rows/rows.a | cut -c1-16)
    grep -q \"linked_core_a \$A\" pkgsrc/BUILD.txt && grep -q \"linked_rows_a \$B\" pkgsrc/BUILD.txt || { echo 'RT LANE FAILED setup: the lane is no longer the one L20.11b was linked from'; exit 1; }
    tar -cf - core/core.a rows/rows.a rows/o/k3_exe.o x64/o x64/m2_make.log l4/o/d3d9 l4/o/test/win_shim_impl.o l4/gen l4/shared l4/x64 r4 | $S pctest 'tar -C ~/$W -xf -' || exit 1
    G=\$(dirname \$(g++ -print-libgcc-file-name)); tar -C \$G -chf - libstdc++.a libgcc.a libgcc_eh.a | $S pctest 'mkdir -p ~/$W/gcc13 && tar -C ~/$W/gcc13 -xf -' || exit 1
    tar -C /mnt/bspfast/bsp_native/dxvk-native -chf - include | $S pctest 'mkdir -p ~/$W/dxvk && tar -C ~/$W/dxvk -xf -' || exit 1
    tar -C /usr/include -chf - vulkan vk_video | $S pctest 'mkdir -p ~/$W/vkh && tar -C ~/$W/vkh -xf -' || exit 1
    V=/mnt/bspfast/bsp_native/tools/bin/glslangValidator; tar -chPf - --transform 's,.*/,,' \$V \$(ldd \$V | grep -o '/[^ ]*') | $S pctest 'mkdir -p ~/$W/glslang && tar -C ~/$W/glslang -xf -'" || { echo "RT LANE FAILED setup"; exit 1; }
  $S $J "$S pctest 'cd ~/$W && glslang/ld-linux-x86-64.so.2 --library-path glslang glslang/glslangValidator --version | head -1 && du -sh . && df -h ~ | tail -1'" || { echo "RT LANE FAILED setup: glslang does not run"; exit 1; }
  echo "RT LANE SETUP OK";;
build)
  N=${2:-new}; T=$(mktemp -d); mkdir -p $T/x64
  if [ -n "$RL_REF" ]; then git -C "$R" archive --format=tar "$RL_REF" src/x64/renderer src/shared | tar -x -C $T; mv $T/src/x64/renderer $T/x64/; mv $T/src/shared $T/; rm -rf $T/src; TREE="$(git -C "$R" rev-parse --short=9 "$RL_REF")"
  else cp -r "$R/src/x64/renderer" $T/x64/; cp -r "$R/src/shared" $T/; TREE="$(git -C "$R" rev-parse --short=9 HEAD)+worktree"; fi
  if [ -n "$RL_PATCH" ]; then (cd $T && git apply -p2 --unsafe-paths "$(cygpath -m "$RL_PATCH")") || { echo "RT LANE FAILED patch"; exit 1; }; TREE="$TREE+$(basename "$RL_PATCH")"; fi
  rm -rf $T/x64/renderer/tests $T/x64/renderer/replay; rm -f $T/x64/renderer/rt_vk/*.spv.h; cp "$H/rt_lane_pctest.sh" $T/; sed -i 's/\r$//' $T/rt_lane_pctest.sh
  tar -C $T -cz . | $S $J "$S pctest 'cd ~/$W && rm -rf src && mkdir src && tar -C src -xzmf -'" || { echo "RT LANE FAILED sync"; exit 1; }; rm -rf $T
  $S $J "$S pctest 'cd ~/$W && bash src/rt_lane_pctest.sh make $N $TREE'";;
make)   # on pctest, in the lane folder
  N=$2; TREE=$3; L=$HOME/$W; cd $L || exit 1; fail() { echo "RT LANE FAILED $1"; exit 1; }
  P0=${RL_PKG:-$HOME/bsp_release_test/L20.11b}; mkdir -p new_o
  [ $(df --output=avail -BG ~ | tail -1 | tr -dc 0-9) -ge 45 ] || fail "disk: under 45 GB free"
  # the sources as l4 lays them out: the lane's x64/clean + shared, this tree's renderer
  rm -rf x && mkdir -p x/x64 && cp -r src/x64/renderer x/x64/renderer && cp -r l4/shared x/shared && cp -r src/shared/. x/shared/ && for d in clean d3d9 runtime imports; do ln -s $L/l4/x64/$d x/x64/$d; done; ln -s $L/l4/gen x/gen; cd x || fail "stage"
  GV="$L/glslang/ld-linux-x86-64.so.2 --library-path $L/glslang $L/glslang/glslangValidator"; RV=x64/renderer/rt_vk
  $GV -V --target-env vulkan1.2 -DMODE=1 --vn spv_shadow $RV/rt_shade.comp -o $RV/rt_shadow.spv.h > glsl.log && $GV -V --target-env vulkan1.2 -DMODE=2 --vn spv_reflect $RV/rt_shade.comp -o $RV/rt_reflect.spv.h >> glsl.log || { cat glsl.log | head -20; fail "SPIR-V"; }
  # the source id build_l4.sh makes (renderer/src, renderer/linux, gen, r4core.cpp) + rt_vk, compiled into r4core.o
  RID=$( (find -L x64/renderer/src x64/renderer/linux x64/renderer/rt_vk gen -type f \( -name '*.cpp' -o -name '*.h' -o -name '*.inl' -o -name '*.hlsl' -o -name '*.hlsli' -o -name '*.comp' \); echo x64/renderer/r4core.cpp) | LC_ALL=C sort | xargs cat | sha256sum | cut -c1-16)
  printf 'extern "C" __attribute__((used, visibility("default"))) const char bsp_r4_src_id[] = "BSP_R4_SRC_ID=%s";\n' $RID > r4id.h
  DX=$L/dxvk/include/dxvk; VK=$L/vkh; RF="-std=c++17 -O2 -g1 -fno-strict-aliasing -w"
  RI="-Ix64/renderer/src/host_dx11 -Ix64/renderer/linux -include win_shim.h -I$DX -Ix64/renderer/src -I. -Ix64/clean/gen_src/modules/ocean/include -Igen -I$VK"
  # pctest's g++ crashes at random under load (23.12: the same command 1 of 3 times "internal compiler error" at another line each time; chrome and
  # python3 segfault there too, a syntax error in an unchanged header in 1 of 2: the machine, not the source). So each unit is compiled twice at once and used only when both objects are the same.
  cc2() { local o=$1; shift; local k
    for k in 1 2 3 4; do nice -n 10 g++ $RF "$@" -o $L/new_o/$o.a.o 2> $o.err & local p=$!; nice -n 10 g++ $RF "$@" -o $L/new_o/$o.b.o 2> $o.err2; local r2=$?; wait $p; local r1=$?
      [ $r1$r2 = 00 ] && cmp -s $L/new_o/$o.a.o $L/new_o/$o.b.o && { mv $L/new_o/$o.a.o $L/new_o/$o.o; rm -f $L/new_o/$o.b.o; return 0; }
      grep -q "internal compiler error" $o.err $o.err2 || [ $r1$r2 = 00 ] || [ $r1 != $r2 ] || return 1; echo "$o: compiler crash or two different results (try $k), again"
    done; return 1; }
  rm -f $L/new_o/*.o
  cc2 r4core $RI -DBSP_R4_LIB -include $PWD/r4id.h -c x64/renderer/r4core.cpp & a=$!
  cc2 r4api_linux $RI -c x64/renderer/linux/r4api_linux.cpp & b=$!
  cc2 rt_vk -I$RV -I$DX -I$VK -c $RV/rt_vk.cpp & c=$!
  bad=; wait $a || bad="$bad r4core"; wait $b || bad="$bad r4api_linux"; wait $c || bad="$bad rt_vk"
  [ -z "$bad" ] || { for u in $bad; do grep -h "error" $u.err | head -12; done; fail "compile:$bad"; }
  # the lane's own link line (m2_make.log), the package's variant of m7_build.sh (22.04 shim, static g++ 13 runtime, no rpath)
  cd $L/x64 && nice -n 10 gcc -std=c11 -O2 -fPIC -fvisibility=hidden -c $L/l4/x64/../../src/x64/renderer/rt_vk/glibc235_shim.c -o $L/new_o/shim_rt.o 2>/dev/null
  SHIM=o/glibc235_shim.o; [ -s $SHIM ] || SHIM=$L/new_o/shim_rt.o
  OBJ=$(grep -m1 -o ' o/bootm_main_linux_rows.o .* o/boot_kobj.o ' m2_make.log | sed "s,\.\./r4/\(r4core\|r4api_linux\|rt_vk\)\.o,../new_o/\1.o,g"); [ -n "$OBJ" ] || fail "link: no link line in m2_make.log"
  nice -n 10 g++ -no-pie -pthread -Wl,-Ttext-segment=0x70000000 -Wl,--section-start=.kuser_page=0x7FFE0000 -o $L/bsp_native.new $OBJ -Wl,--whole-archive ../rows/rows.a -Wl,--no-whole-archive ../rows/o/k3_exe.o -Wl,--start-group ../core/core.a -Wl,--end-group \
    $P0/lib/libdxvk_d3d11.so.0 $P0/lib/libdxvk_dxgi.so.0 $SHIM -L$L/gcc13 -static-libstdc++ -static-libgcc -Wl,--wrap=fmod -Wl,--wrap=fmodf -Wl,--allow-shlib-undefined -ldl -lpthread 2> $L/link.err \
    || { grep -o "undefined reference to [^']*'[^']*'\|multiple definition.*" $L/link.err | sort | uniq -c | sort -rn | head -20; tail -3 $L/link.err; fail "link"; }
  cd $L; grep -aq "BSP_R4_SRC_ID=$RID" bsp_native.new || fail "link: the program does not carry the renderer $RID"
  # cp -a: the renderer takes a .cso only when it is not older than its .hlsl; new dates = every shader "missing" = a white picture
  Q=pkg_$N; rm -rf $Q; cp -a $P0 $Q || fail "package copy"; rm -f $Q/bin/bsp_native; mv bsp_native.new $Q/bin/bsp_native; chmod 755 $Q/bin/bsp_native
  sed -i "s/^renderer_id .*/renderer_id $RID/; s/^renderer .*/renderer rtlow_lane $TREE/" $Q/BUILD.txt
  python3 - $Q <<'E' || fail "manifest"
import hashlib, os, sys
q = sys.argv[1]; f = q + '/MANIFEST.tsv'; out = []; done = 0   # the package's self-test checks these (path, size, sha256)
for l in open(f, encoding='utf-8', newline=''):
    c = l.rstrip('\r\n').split('\t')
    if c[0] in ('bin/bsp_native', 'BUILD.txt'): p = q + '/' + c[0]; l = '\t'.join([c[0], str(os.path.getsize(p)), hashlib.sha256(open(p, 'rb').read()).hexdigest()] + c[3:]) + '\n'; done += 1
    out.append(l)
open(f, 'w', encoding='utf-8', newline='').write(''.join(out)); sys.exit(done != 2)
E
  echo "RT LANE BUILT $Q renderer $RID ($TREE)";;
*) sed -n 2,15p "$0"; exit 2;;
esac
