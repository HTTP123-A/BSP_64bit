#!/bin/bash
# lane_build.sh - L20.1 (main PC): the lane's core and rows rebuilt from THIS tree on big, so the Linux package is the tree's game and not an older one.
# release.py build --linux runs it when the lane's stamp (~/bsp_ci/agents/<lane>/lane_stamp.txt) names another tree or translation; by hand:
#   LB_NAME=l201 LB_GEN=<Windows build of this tree>/out/core_*/game_core/gen LB_GUEST=<its bsp_guest.exe> LB_GAME=<game folder with scripts/> \
#     bash src/x64/clean/linux/boot/lane_build.sh
# 1 core   the translation (LB_GEN, 9 MB packed) sent when its hash differs from core/gen_hash.txt; core.a made with core.mk (g++ on big)
# 2 guest  LB_GUEST -> <lane>/bsp_guest.exe; config/game/bsp_ultra.ini + replace.ini of this tree -> the lane
# 3 host   linux_sim.sh LH_EXTRA=player LH_NAME=<lane>_host: the player's C++ sources of this tree (own/, gen_src, modules.json) staged on big
# 4 facade m2_stage.sh + the host's gen_src (this tree's) into <lane>/l4, built first (M2_FACADE_ONLY=1 m2_build.sh): the rows link needs ring.cpp
# 5 rows   rows_run.sh: rows.a + bsp_boot_rows, "clean C++: N functions", ROWS plant (physics_port=0 CAUGHT); m2_build.sh: the binary with the renderer
# 6 stamp  <lane>/lane_stamp.txt: tree <commit>, gen <hash>, guest <hash>, boot_rows, renderer (tree_<sha16> | linux_p_l4), core_a, rows_a. m7_build.sh copies it into the package
#          (BUILD.txt, with the hashes of the core / rows it linked); release.py refuses a package whose BUILD.txt is not this tree's.
# Last line: "LANE BUILT <lane> tree <commit> core <sha16> rows <sha16>" or "LANE FAILED <step>: ...". nice 10, -j14, hidden (no window, no sound).
H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../.." && pwd)"; R="$(cd "$X64/../.." && pwd)"
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; T="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" | cut -d= -f2)"
N="${LB_NAME:?LB_NAME (the lane)}"; G="${LB_GEN:?LB_GEN (out/core_*/game_core/gen of this tree)}"; GU="${LB_GUEST:?LB_GUEST (bsp_guest.exe of this tree)}"
GAME="${LB_GAME:?LB_GAME (a game folder with scripts/, for the host stage)}"; L="bsp_ci/agents/$N"
fail() { echo "LANE FAILED $1"; exit 1; }
TREE=$(git -C "$R" rev-parse HEAD) || fail "tree: no git"
[ -z "$(git -C "$R" status --porcelain --untracked-files=no)" ] || fail "tree: changes not committed in $R"
GH=$(cd "$G" && ls | LC_ALL=C sort | xargs cat | sha256sum | cut -c1-16); UH=$(sha256sum "$GU" | cut -c1-16)
echo "lane $N: tree ${TREE:0:9}, translation $GH, guest $UH"
# USN06 (23.12): a LuaObject the game takes by value is built in its argument slot (a 5-word copy left the local listed: fault in B66DE0)
LC=$(python -B "$X64/clean/lua_arg_slot_check.py"); echo "$LC" | tail -1
echo "$LC" | grep -q "^LUA ARG SLOT OK" || { echo "$LC" | head -10; fail "lua: by-value LuaObject copies (above)"; }
python -B "$X64/clean/lua_arg_slot_check.py" --plant | grep -q "^LUA ARG SLOT PLANT CAUGHT" || fail "lua: the arg slot plant was not caught"
# LP64 (owner 23.12): the same numbers on Windows and Linux: no bare long (8 bytes here, 4 on Windows) in the shared code, no guest text as wchar_t
LP=$(python -B "$X64/clean/lp64_check.py"); echo "$LP" | tail -1
echo "$LP" | grep -q "^LP64 OK" || { echo "$LP" | head -10; fail "lp64: bare long / guest wchar_t (above)"; }
python -B "$X64/clean/lp64_check.py" --plant | grep -q "^LP64 PLANT CAUGHT" || fail "lp64: the plant was not caught"
# 1 core
OLD=$(ssh -o BatchMode=yes $T "cat ~/$L/core/gen_hash.txt 2>/dev/null")
if [ "$OLD" != "$GH" ] || ! ssh -o BatchMode=yes $T "test -s ~/$L/core/core.a"; then
  tar -C "$(dirname "$G")" -cz "$(basename "$G")" | ssh -o BatchMode=yes $T "mkdir -p ~/$L/core && cd ~/$L/core && rm -rf gen o core.a gen_hash.txt && tar -xz && { [ -d gen ] || mv $(basename "$G") gen; }" || fail "core: send"
  LB_NAME=$N bash "$H/m1_run.sh" "cp clean/linux/boot/core.mk ../core/core.mk && cd ../core && (nice -n 10 make -j14 -f core.mk core.a > make.log 2>&1 || { grep -A3 '^FAIL' make.log | head; exit 1; }) && echo $GH > gen_hash.txt && echo CORE MADE" | tail -3
  ssh -o BatchMode=yes $T "test -s ~/$L/core/core.a && test \"\$(cat ~/$L/core/gen_hash.txt)\" = $GH" || fail "core: core.a not made (core/make.log on big)"
else echo "core: translation unchanged ($GH), core.a kept"; fi
# 2 guest + ini
scp -q "$GU" $T:$L/bsp_guest.exe && scp -q "$R/config/game/bsp_ultra.ini" "$R/config/game/replace.ini" $T:$L/ || fail "guest: copy"
# 3 host
LH_EXTRA=player LH_NAME=${N}_host GAME="$GAME" bash "$X64/clean/linux/linux_sim.sh" "echo HOST STAGED" > /tmp/lane_host_$N.txt 2>&1
grep -q '^HOST STAGED' /tmp/lane_host_$N.txt || { tail -15 /tmp/lane_host_$N.txt; fail "host: linux_sim.sh (player sources) did not stage"; }
# L20.2: a host unit that does not COMPILE (the host's own bsp_native link may fail, known: units it leaves out) (B20.8: missing renderer headers) left HOST STAGED but the rows link 600 symbols short; stop here, naming it
grep -E 'fatal error|\.(cpp|h|inl):[0-9]+:[0-9]+: error:' /tmp/lane_host_$N.txt | head -5 | grep . && fail "host: the player's sources did not compile on big (above)"
# 4 facade (the rows link needs ring.cpp & co.): this tree's d3d9 + the host's gen_src into <lane>/l4, built by build_l4.sh
# L20.2: the renderer reaches the HLSL compiler only through shader_cache.inl (Linux has none; B20.8 sun post / flags / thin_aa called D3DCompile directly)
if [ -n "$LB_RGEN" ]; then CC=$(python -B "$X64/renderer/linux/compile_calls_check.py" "$X64/renderer/src/host_dx11"); echo "$CC" | tail -1
  echo "$CC" | grep -q "COMPILE CALLS OK" || fail "renderer: direct compiler calls"
  python -B "$X64/renderer/linux/compile_calls_check.py" "$X64/renderer/src/host_dx11" --plant | grep -q "COMPILE PLANT CAUGHT" || fail "renderer: compile calls plant missed"; fi
LB_NAME=$N bash "$H/m2_stage.sh" | tail -1
ssh -o BatchMode=yes $T "rm -rf ~/$L/l4/x64/clean/gen_src && mkdir -p ~/$L/l4/x64/clean && cp -r ~/bsp_ci/agents/${N}_host/clean/gen_src ~/$L/l4/x64/clean/" || fail "facade: gen_src"
# LB_RGEN=<this tree's Windows build>/obj/renderer/gen (fxc headers): the renderer is built from this tree too (m2_build.sh sees l4/gen as a folder)
if [ -n "$LB_RGEN" ]; then ssh -o BatchMode=yes $T "rm -rf ~/$L/l4/gen" && tar -C "$LB_RGEN" -cz . | ssh -o BatchMode=yes $T "mkdir -p ~/$L/l4/gen && tar -C ~/$L/l4/gen -xz" || fail "facade: fxc headers"; fi
LB_NAME=$N M1_EXTRA="d3d9 test" bash "$H/m1_run.sh" "M2_FACADE_ONLY=1 bash clean/linux/boot/m2_build.sh" > /tmp/lane_l4_$N.txt 2>&1
grep -q '^M2 facade built' /tmp/lane_l4_$N.txt || { tail -20 /tmp/lane_l4_$N.txt; fail "facade: build_l4.sh"; }
# 5 rows, then the lane's usual binary with the renderer (m2_build.sh)
LB_NAME=$N LH_NAME=${N}_host bash "$H/rows_run.sh" > /tmp/lane_rows_$N.txt 2>&1
ON=$(grep -o 'clean C++: [0-9]* functions on, [0-9]* off, [0-9]* refused' /tmp/lane_rows_$N.txt | head -1); echo "rows: ${ON:-no boot line}"
[ -n "$ON" ] || { tail -20 /tmp/lane_rows_$N.txt; fail "rows: rows_run.sh (the boot printed no clean C++ line)"; }
ssh -o BatchMode=yes $T "test -s ~/$L/rows/rows.a" || fail "rows: rows.a not made"
# the plant (physics_port=0) must change the boot's own row list; the host comparison of rows_run.sh needs the host's bsp_native (not built here)
P=$(ssh -o BatchMode=yes $T "cd ~/$L/x64/runr && python3 ../../rows/rows_check.py plant_rows.txt boot_rows.txt --expect-fail | tail -1")
echo "rows plant (physics_port=0 vs the boot's list): $P"; [ "$P" = "ROWS PLANT CAUGHT" ] || fail "rows: the plant was not caught ($P)"
LB_NAME=$N M1_EXTRA="d3d9 test" bash "$H/m1_run.sh" "bash clean/linux/boot/m2_build.sh" > /tmp/lane_m2_$N.txt 2>&1
grep -q '^M2 built' /tmp/lane_m2_$N.txt || { tail -20 /tmp/lane_m2_$N.txt; fail "link: m2_build.sh"; }
if [ -n "$LB_RGEN" ]; then   # the renderer id check must stop a program linked with a stale r4core.o (plant: L4's older object), then the real link again
  grep -m1 '^M2 renderer id' /tmp/lane_m2_$N.txt || fail "renderer: no renderer id in the program"
  LB_NAME=$N M1_EXTRA="d3d9 test" bash "$H/m1_run.sh" "M2_PLANT_STALE_R4=1 bash clean/linux/boot/m2_build.sh" > /tmp/lane_m2p_$N.txt 2>&1
  grep -q "the linked renderer is not this tree's" /tmp/lane_m2p_$N.txt && echo "RENDERER PLANT CAUGHT (stale r4core.o refused)" || { tail -5 /tmp/lane_m2p_$N.txt; fail "renderer: the stale-object plant was not caught"; }
  LB_NAME=$N M1_EXTRA="d3d9 test" bash "$H/m1_run.sh" "bash clean/linux/boot/m2_build.sh" > /tmp/lane_m2_$N.txt 2>&1; grep -q '^M2 built' /tmp/lane_m2_$N.txt || fail "link: m2_build.sh after the plant"
fi
# 6 stamp
S=$(ssh -o BatchMode=yes $T "cd ~/$L && printf 'tree %s\ngen %s\nguest %s\nboot_rows %s\nrenderer %s\ncore_a %s\nrows_a %s\n' $TREE $GH $UH \"$(echo $ON | tr -d , | awk '{print $3"on/"$6"off/"$8"refused"}')\" \$([ -d l4/gen ] && [ ! -L l4/gen ] && echo tree_\$(sha256sum r4/r4core.o | cut -c1-16) || echo linux_p_l4) \$(sha256sum core/core.a | cut -c1-16) \$(sha256sum rows/rows.a | cut -c1-16) | tee lane_stamp.txt") || fail "stamp"
echo "$S"; echo "LANE BUILT $N tree ${TREE:0:9} core $(echo "$S" | awk '/^core_a/ {print $2}') rows $(echo "$S" | awk '/^rows_a/ {print $2}')"
