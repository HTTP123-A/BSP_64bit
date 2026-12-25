#!/bin/bash
# lane_build.sh - L20.1 (main PC): the lane's core and rows rebuilt from THIS tree on big, so the Linux package is the tree's game and not an older one.
# release.py build --linux runs it when the lane's stamp (~/bsp_ci/agents/<lane>/lane_stamp.txt) names another tree or translation; by hand:
#   LB_NAME=l201 LB_GEN=<Windows build of this tree>/out/core_*/game_core/gen LB_GUEST=<its bsp_guest.exe> LB_GAME=<game folder with scripts/> \
#     bash src/x64/clean/linux/boot/lane_build.sh
# 0 host   lane_preflight.sh (folders), host_trust.py ram (its memory); after 5: host_trust.py objects (archives = objects)
# 1 core   the translation (LB_GEN, 9 MB packed) sent when its hash differs from core/gen_hash.txt; core.a made with core.mk (g++ on big)
# 2 guest  LB_GUEST -> <lane>/bsp_guest.exe; config/game/bsp_ultra.ini + replace.ini of this tree -> the lane
# 3 host   linux_sim.sh LH_EXTRA=player LH_NAME=<lane>_host: the player's C++ sources of this tree (own/, gen_src, modules.json) staged on big
# 4 facade m2_stage.sh + the host's gen_src (this tree's) into <lane>/l4, built first (M2_FACADE_ONLY=1 m2_build.sh): the rows link needs ring.cpp
# 5 rows   rows_run.sh: rows.a + bsp_boot_rows, "clean C++: N functions", ROWS plant (physics_port=0 CAUGHT); m2_build.sh: the binary with the renderer
# 6 stamp  <lane>/lane_stamp.txt: tree <commit>, gen <hash>, guest <hash>, boot_rows, renderer (tree_<sha16> | linux_p_l4), core_a, rows_a. m7_build.sh copies it into the package
#          (BUILD.txt, with the hashes of the core / rows it linked); release.py refuses a package whose BUILD.txt is not this tree's.
# Last line: "LANE BUILT <lane> tree <commit> core <sha16> rows <sha16>" or "LANE FAILED <step>: ...". nice 10, -j14, hidden (no window, no sound).
# LB_DLSS=<DLSS SDK folder on big> or 1 (= ~/bsp_ci/thirdparty/dlss; needs LB_RGEN: the NGX code is in this tree's renderer): every m2_build.sh
# below gets it, r4core.o is built with -DBSP_DLSS=1 + libnvsdk_ngx.a ("M2 DLSS: ..." line). The package gets the runtime in m7_pack.sh (same LB_DLSS).
H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../.." && pwd)"; R="$(cd "$X64/../.." && pwd)"
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; T="$(grep -o '^T=[^;]*' "$MOD/tools/autotest/ub.sh" | cut -d= -f2)"
. "$H/play_guard.sh" || { echo "LANE FAILED play guard: the owner plays on big"; exit 75; }   # 23.12: nothing starts on big while the owner plays there
N="${LB_NAME:?LB_NAME (the lane)}"; G="${LB_GEN:?LB_GEN (out/core_*/game_core/gen of this tree)}"; GU="${LB_GUEST:?LB_GUEST (bsp_guest.exe of this tree)}"
GAME="${LB_GAME:?LB_GAME (a game folder with scripts/, for the host stage)}"; L="bsp_ci/agents/$N"
fail() { echo "LANE FAILED $1"; exit 1; }
# train 2 (24.12): the build host's include / lib / data folders, in seconds, before anything is compiled (t2lx died after 20 min on a missing lauxlib.h)
PF="ORA=${LH_ORA:-fn_ora}${M7_DXVK_LIBS:+ M7_DXVK_LIBS=$M7_DXVK_LIBS}"
PFO=$(timeout 90 ssh -o BatchMode=yes $T "$PF bash -s" < "$H/lane_preflight.sh" 2>&1); echo "$PFO" | tail -1
echo "$PFO" | grep -q "^PREFLIGHT OK" || { echo "$PFO" | grep '^  missing:'; fail "preflight: the build host lacks the folders / files above"; }
timeout 90 ssh -o BatchMode=yes $T "$PF bash -s -- --plant" < "$H/lane_preflight.sh" 2>&1 | grep -q "^PREFLIGHT PLANT CAUGHT" || fail "preflight: the plant (a missing folder) was not caught"
[ -n "$LB_DLSS" ] && [ -z "$LB_RGEN" ] && fail "dlss: LB_DLSS needs LB_RGEN (DLSS is built into this tree's renderer only)"
DLE="${LB_DLSS:+LB_DLSS=$LB_DLSS }"   # put before each m2_build.sh on big
# 24.12: the build host's memory (pctest: bad RAM, flipped bits in objects and archives): half its free memory tested, about 40 s, before anything is built there
HR=$(timeout 300 ssh -o BatchMode=yes $T "python3 - ram" < "$H/host_trust.py" 2>&1); echo "$HR" | tail -1
echo "$HR" | grep -qE "^HOST RAM (OK|SKIPPED)" || { echo "$HR" | head -10; fail "host: its memory test failed, nothing built there ships (host_trust.py; build on another host)"; }
for w in ram objects; do timeout 90 ssh -o BatchMode=yes $T "python3 - $w --plant" < "$H/host_trust.py" 2>&1 | grep -q "PLANT CAUGHT" || fail "host: the $w plant (one flipped bit) was not caught"; done
TREE=$(git -C "$R" rev-parse HEAD) || fail "tree: no git"
[ -z "$(git -C "$R" status --porcelain --untracked-files=no)" ] || fail "tree: changes not committed in $R"
GH=$(cd "$G" && ls | LC_ALL=C sort | xargs cat | sha256sum | cut -c1-16); UH=$(sha256sum "$GU" | cut -c1-16)
echo "lane $N: tree ${TREE:0:9}, translation $GH, guest $UH"
# train 3 (24.12): LB_CHECKS_REMOTE=1 runs the tree's offline checks (lua arg slot, msl step, lp64, left out) on the build host, nice 19, python3:
# the main PC sat at 100 % (a dozen agents) and each took ~10 min there. git archive of HEAD (the tree is committed, above) -> ~/<lane>/checks.
CK=; if [ -n "$LB_CHECKS_REMOTE" ]; then git -C "$R" archive HEAD src/x64 src/shared src/game/script src/game/ui | gzip -1 | ssh -o BatchMode=yes $T "rm -rf ~/$L/checks && mkdir -p ~/$L/checks && tar -C ~/$L/checks -xzf -" || fail "checks: tree to the build host"; CK=1; echo "checks on the build host (tree ${TREE:0:9})"; fi
pyc() { local s=$1; shift; if [ -n "$CK" ]; then ssh -o BatchMode=yes $T "cd ~/$L/checks/src/x64 && nice -n 19 python3 -B ${s#$X64/} $*" < /dev/null; else python -B "$s" "$@"; fi; }
# USN06 (23.12): a LuaObject the game takes by value is built in its argument slot (a 5-word copy left the local listed: fault in B66DE0)
LC=$(pyc "$X64/clean/lua_arg_slot_check.py"); echo "$LC" | tail -1
echo "$LC" | grep -q "^LUA ARG SLOT OK" || { echo "$LC" | head -10; fail "lua: by-value LuaObject copies (above)"; }
pyc "$X64/clean/lua_arg_slot_check.py" --plant | grep -q "^LUA ARG SLOT PLANT CAUGHT" || fail "lua: the arg slot plant was not caught"
# L20.11: the host's MSL step test (linux/msl_step, in the tree now; it came from MOD and drifted: StepDiffAny) names only what src/shared/msl_*.h has
MS=$(pyc "$X64/clean/linux/msl_step_check.py"); echo "$MS"; echo "$MS" | grep -q "^MSL STEP OK" || fail "msl: step_diff.cpp and src/shared/msl_*.h differ (above)"
pyc "$X64/clean/linux/msl_step_check.py" --plant | grep -q "^MSL STEP PLANT CAUGHT" || fail "msl: the StepDiffAny plant was not caught"
# LP64 (owner 23.12): the same numbers on Windows and Linux: no bare long (8 bytes here, 4 on Windows) in the shared code, no guest text as wchar_t
LP=$(pyc "$X64/clean/lp64_check.py"); echo "$LP" | tail -1
echo "$LP" | grep -q "^LP64 OK" || { echo "$LP" | head -10; fail "lp64: bare long / guest wchar_t (above)"; }
pyc "$X64/clean/lp64_check.py" --plant | grep -q "^LP64 PLANT CAUGHT" || fail "lp64: the plant was not caught"
# linuxopts 23.12: every C++ unit of the Windows build (modules.json) is built for the Linux boot, or named with its reason in linux/left_out_allow.tsv
LO=$(pyc "$X64/clean/linux/left_out_check.py"); echo "$LO" | tail -1
echo "$LO" | grep -q "^LEFT OUT OK" || { echo "$LO" | head -12; fail "left out: Windows units the Linux boot does not build (above)"; }
pyc "$X64/clean/linux/left_out_check.py" --plant | grep -q "^LEFT OUT PLANT CAUGHT" || fail "left out: the plant was not caught"
# train 4 (25.12): every address the program can call has code (the owner's two stops on big: C2B50F, BF5B81). Same translation and guest as this lane's; a SKIP is no pass
CT=$(python -B "$R/tools/checks/call_targets.py" --selftest --gen "$G" --exe "$GU"); echo "$CT" | grep "^CALL_TARGETS"
echo "$CT" | grep -q "^CALL_TARGETS PASS" && echo "$CT" | grep -q "^CALL_TARGETS SELFTEST PASS" || { echo "$CT" | head -12; fail "call targets: the program can call an address without code (above)"; }
[ -n "$CK" ] && ssh -o BatchMode=yes $T "rm -rf ~/$L/checks"   # RAM home: the copy is not kept
# train 2 (24.12): every remote compile through ~/bsp_ci/ccwrap/g++ = cc_timeout.sh (time limit + one retry; a cc1plus hung 72 min on pctest)
ssh -o BatchMode=yes $T "mkdir -p ~/bsp_ci/ccwrap && cat > ~/bsp_ci/ccwrap/g++ && chmod +x ~/bsp_ci/ccwrap/g++" < "$H/cc_timeout.sh" || fail "ccwrap: install"
CW=$(ssh -o BatchMode=yes $T "cd /tmp && CC_TIMEOUT=1 CC_REAL=bash ~/bsp_ci/ccwrap/g++ -c 'sleep 5' plant.cpp 2>&1; echo rc \$?")   # the plant: a compile that never ends
echo "$CW" | grep -q 'hung.*try 2 of 2' && echo "$CW" | grep -q '^rc 124' && echo "ccwrap: compile time limit on, plant (a compile that hangs) caught" || fail "ccwrap: the hang plant was not caught ($CW)"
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
  python -B "$X64/renderer/linux/compile_calls_check.py" "$X64/renderer/src/host_dx11" --plant | grep -q "COMPILE PLANT CAUGHT" || fail "renderer: compile calls plant missed"
  # lxcache 23.12: this tree's shader texts and whole shader cache into the lane (the r4test.exe of the same Windows build compiles them); m2 / m3 / m5 / m7 use them
  LB_NAME=$N bash "$H/shader_stage.sh" > /tmp/lane_shaders_$N.txt 2>&1 || { tail -15 /tmp/lane_shaders_$N.txt; fail "renderer: shader cache"; }; tail -1 /tmp/lane_shaders_$N.txt; fi
LB_NAME=$N bash "$H/m2_stage.sh" | tail -1
ssh -o BatchMode=yes $T "rm -rf ~/$L/l4/x64/clean/gen_src && mkdir -p ~/$L/l4/x64/clean && cp -r ~/bsp_ci/agents/${N}_host/clean/gen_src ~/$L/l4/x64/clean/" || fail "facade: gen_src"
# LB_RGEN=<this tree's Windows build>/obj/renderer/gen (fxc headers): the renderer is built from this tree too (m2_build.sh sees l4/gen as a folder)
if [ -n "$LB_RGEN" ]; then ssh -o BatchMode=yes $T "rm -rf ~/$L/l4/gen" && tar -C "$LB_RGEN" -cz . | ssh -o BatchMode=yes $T "mkdir -p ~/$L/l4/gen && tar -C ~/$L/l4/gen -xz" || fail "facade: fxc headers"; fi
LB_NAME=$N M1_EXTRA="d3d9 test" bash "$H/m1_run.sh" "${DLE}M2_FACADE_ONLY=1 bash clean/linux/boot/m2_build.sh" > /tmp/lane_l4_$N.txt 2>&1
grep -q '^M2 facade built' /tmp/lane_l4_$N.txt || { tail -20 /tmp/lane_l4_$N.txt; fail "facade: build_l4.sh"; }
# 5 rows, then the lane's usual binary with the renderer (m2_build.sh)
LB_NAME=$N LH_NAME=${N}_host bash "$H/rows_run.sh" > /tmp/lane_rows_$N.txt 2>&1
ON=$(grep -o 'clean C++: [0-9]* functions on, [0-9]* off, [0-9]* refused' /tmp/lane_rows_$N.txt | head -1); echo "rows: ${ON:-no boot line}"
[ -n "$ON" ] || { tail -20 /tmp/lane_rows_$N.txt; fail "rows: rows_run.sh (the boot printed no clean C++ line)"; }
# linuxopts: a unit rows.mk could not compile falls back to rows_weak.cpp's no-op and the boot still links; its FAIL line (rows_run.sh) stops the lane here
LR=$(python -B "$X64/clean/linux/left_out_check.py" --make-log /tmp/lane_rows_$N.txt); echo "$LR" | tail -1
echo "$LR" | grep -q "^LEFT OUT OK" || { echo "$LR" | head -12; fail "rows: units that did not compile for the Linux boot (FAIL lines of rows_make.log, above)"; }
ssh -o BatchMode=yes $T "test -s ~/$L/rows/rows.a" || fail "rows: rows.a not made"
# 24.12: rows.a and core.a hold exactly the objects they were made from (pctest: 7 flipped bits in one member, one in an instruction of another)
HO=$(timeout 300 ssh -o BatchMode=yes $T "python3 - objects ~/$L" < "$H/host_trust.py" 2>&1); echo "$HO" | tail -1
echo "$HO" | grep -q "^HOST OBJECTS OK" || { echo "$HO" | head -10; fail "rows: an archive is not its objects (above): this host's memory or disk"; }
# the plant (physics_port=0) must change the boot's own row list; the host comparison of rows_run.sh needs the host's bsp_native (not built here)
P=$(ssh -o BatchMode=yes $T "cd ~/$L/x64/runr && python3 ../../rows/rows_check.py plant_rows.txt boot_rows.txt --expect-fail | tail -1")
echo "rows plant (physics_port=0 vs the boot's list): $P"; [ "$P" = "ROWS PLANT CAUGHT" ] || fail "rows: the plant was not caught ($P)"
# L20.11: rows.mk header dependencies (-MMD -MP): a header-only change must make its unit again and change rows_a (rows_dep_plant.sh, restored after)
DP=$(ssh -o BatchMode=yes $T "bash ~/$L/x64/clean/linux/boot/rows_dep_plant.sh ~/$L/rows | tail -1"); echo "rows dependency plant: $DP"
case "$DP" in "DEP PLANT CAUGHT"*) ;; *) fail "rows: the header dependency plant was not caught ($DP)";; esac
LB_NAME=$N M1_EXTRA="d3d9 test" bash "$H/m1_run.sh" "${DLE}bash clean/linux/boot/m2_build.sh" > /tmp/lane_m2_$N.txt 2>&1
grep -q '^M2 built' /tmp/lane_m2_$N.txt || { tail -20 /tmp/lane_m2_$N.txt; fail "link: m2_build.sh"; }
[ -n "$LB_DLSS" ] && { grep -m1 '^M2 DLSS:' /tmp/lane_m2_$N.txt || fail "dlss: no M2 DLSS line (NGX not linked)"; }
if [ -n "$LB_RGEN" ]; then   # the renderer id check must stop a program linked with a stale r4core.o (plant: L4's older object), then the real link again
  grep -m1 '^M2 renderer id' /tmp/lane_m2_$N.txt || fail "renderer: no renderer id in the program"
  LB_NAME=$N M1_EXTRA="d3d9 test" bash "$H/m1_run.sh" "${DLE}M2_PLANT_STALE_R4=1 bash clean/linux/boot/m2_build.sh" > /tmp/lane_m2p_$N.txt 2>&1
  grep -q "the linked renderer is not this tree's" /tmp/lane_m2p_$N.txt && echo "RENDERER PLANT CAUGHT (stale r4core.o refused)" || { tail -5 /tmp/lane_m2p_$N.txt; fail "renderer: the stale-object plant was not caught"; }
  LB_NAME=$N M1_EXTRA="d3d9 test" bash "$H/m1_run.sh" "${DLE}bash clean/linux/boot/m2_build.sh" > /tmp/lane_m2_$N.txt 2>&1; grep -q '^M2 built' /tmp/lane_m2_$N.txt || fail "link: m2_build.sh after the plant"
fi
# 6 stamp
S=$(ssh -o BatchMode=yes $T "cd ~/$L && printf 'tree %s\ngen %s\nguest %s\nboot_rows %s\nrenderer %s\ncore_a %s\nrows_a %s\n' $TREE $GH $UH \"$(echo $ON | tr -d , | awk '{print $3"on/"$6"off/"$8"refused"}')\" \$([ -d l4/gen ] && [ ! -L l4/gen ] && echo tree_\$(sha256sum r4/r4core.o | cut -c1-16) || echo linux_p_l4) \$(sha256sum core/core.a | cut -c1-16) \$(sha256sum rows/rows.a | cut -c1-16) | tee lane_stamp.txt") || fail "stamp"
echo "$S"; echo "LANE BUILT $N tree ${TREE:0:9} core $(echo "$S" | awk '/^core_a/ {print $2}') rows $(echo "$S" | awk '/^rows_a/ {print $2}')"
