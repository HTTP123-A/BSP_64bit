#!/bin/bash
# rows_run.sh - plan L1: the player's C++ rows in the Linux boot (bsp_boot_rows), checked against the Linux host's choice of rows (same source).
# linux_rows: with ../l4 (m2_stage.sh + build_l4.sh) the link takes the d3d9 facade and the test driver too, so the same bsp_boot_rows serves M1/M5.
# On big: <build folder>/rows = the Linux host's staged tree of this lane (~/bsp_ci/agents/${LH_NAME:-linux_p}, made by native_run.sh /
# linux_sim.sh LH_EXTRA=player; hard links, files we change are replaced, not written through) + rows.mk -> rows.a; bsp_boot_rows linked by
# boot.mk (boot_run.sh first: runtime, eh, core); then both programs list the rows that run:
#   bsp_boot_rows G64_ROWS_LIST (clean/replace.cpp replace_install, boot.exe's own code) and bsp_native ROWS_LIST (the host's pickRowsAsThePlayer)
# rows_check.py: ROWS SAME (rows the translation of the boot does not have are shown apart). Plant: replace.ini with physics_port=0 -> CAUGHT.
#   bash src/x64/clean/linux/boot/rows_run.sh   (from the worktree root, after boot_run.sh)
H="$(cd "$(dirname "$0")" && pwd)"; X64="$(cd "$H/../../.." && pwd)"
MOD="${MOD:-/c/BSP/Battlestation Pacifics/MOD}"; NAME="${LB_NAME:-linux_p_boot}"; HOST="${LH_NAME:-linux_p}"
. "$H/play_guard.sh" || exit 75   # 23.12: nothing starts on big while the owner plays on its desktop (play_guard.sh)
S="$(mktemp -d)"; mkdir -p "$S/stage_rows/tests/argcount"
cp "$H/rows.mk" "$H/rows_check.py" "$X64/clean/replace.cpp" "$X64/clean/entry.cpp" "$X64/clean/ultra_x64.cpp" "$X64/clean/count_calls.cpp" "$X64/clean/draw_calls.cpp" "$S/stage_rows/"; cp "$X64/tests/argcount/argcheck.h" "$X64/tests/argcount/argcount.inc" "$S/stage_rows/tests/argcount/"
bash "$MOD/tools/autotest/ub.sh" big "$NAME" "set -e; export PATH=\$HOME/bsp_ci/ccwrap:\$PATH; H=\$HOME/bsp_ci/agents/$HOST; [ -f \$H/linux_sources.txt ] || { echo 'ROWS INFRA: no host build in '\$H; exit 2; }
mkdir -p rows && cd rows
for d in clean shared mmod game msl d3d9 imports boot patches renderer; do [ -e \$H/\$d ] && { rm -rf \$d; cp -al \$H/\$d .; }; done   # L20.2: fresh links every run (a kept rows/clean was the first tree's: B20.8 sources met old headers); renderer = the packet headers
cp \$H/linux_sources.txt \$H/player_units.mk .; cp ../stage_rows/rows.mk ../stage_rows/rows_check.py .; mkdir -p tests && cp -r ../stage_rows/tests/argcount tests/
for f in replace.cpp entry.cpp ultra_x64.cpp count_calls.cpp draw_calls.cpp; do rm -f clean/\$f; cp ../stage_rows/\$f clean/\$f; done   # never written through a hard link
mkdir -p runtime && cp ../x64/runtime/*.h runtime/; rm -rf ../stage_rows
rm -f rows.a; nice -n 10 make -k -j14 -f rows.mk rows.a > rows_make.log 2>&1 || true; grep -A3 '^FAIL' rows_make.log | head -12
# L20.11b: a unit that failed is made once more (pctest: random compiler crashes / hangs); one that fails twice stays a rows_weak no-op as before
if grep -q '^FAIL' rows_make.log; then echo \"rows: \$(grep -c '^FAIL' rows_make.log) units failed, made once more\"; rm -f rows.a; nice -n 10 make -k -j8 -f rows.mk rows.a > rows_make_again.log 2>&1 || true; echo \"rows: \$(grep -c '^FAIL' rows_make_again.log) units failed again\"; grep -A3 '^FAIL' rows_make_again.log | head -12; fi
cd ../x64 && D9=\$(ls ../l4/o/d3d9/*.o 2>/dev/null | tr '\n' ' '); [ -n \"\$D9\" ] && D9=\"\$D9 ../l4/o/test/win_shim_impl.o\"; nice -n 10 make -j14 -f clean/linux/boot/boot.mk CORE=../core/core.a ROWS=../rows \"D9_O=\$D9\" \"TEST_O=\${D9:+o/boot_test_linux.o o/test_autostart.o o/test_formation_test.o o/boot_input_script_linux.o}\" bsp_boot_rows > rows_link_make.log 2>&1 || { echo 'ROWS LINK FAILED'; head -20 rows_undefined.txt 2>/dev/null; exit 1; }
mkdir -p runr/clean && cd runr && cp \$H/replace.ini clean/replace.ini && cp ../PATCHES.tsv . 2>/dev/null; set +e
export G64_INI=\$H/bsp_ultra.ini G64_GUEST=\$HOME/bsp_ci/agents/$NAME/bsp_guest.exe G64_LIMIT=60
G64_ROWS_LIST=boot_rows.txt nice -n 10 timeout 120 ../bsp_boot_rows > boot.txt 2>&1; grep -E 'clean C\+\+: [0-9]+ functions' boot.txt | cut -c18-200
( cd \$H && G64_INI=\$H/bsp_ultra.ini ORA_EXE=\$H/../${LH_ORA:-fn_ora}/bsp_hybrid.exe GAME=\$H/game/scripts KEYS=\$H/clean/linux/settings_keys.tsv LC_ALL=C ROWS_LIST=\$HOME/bsp_ci/agents/$NAME/x64/runr/host_rows.txt SNAP=../linuxhost/snaps/snap_B1040_ijn12_60s_atomic.bin.gz SERVE_FRAMES=1 NATIVE_VIDEO=headless NATIVE_RENDER=null nice -n 10 timeout 300 setarch -R ./bsp_native serve > \$HOME/bsp_ci/agents/$NAME/x64/runr/host_run.txt 2>&1 )
python3 ../../rows/rows_check.py boot_rows.txt host_rows.txt --refused boot.txt
cp clean/replace.ini replace.keep && echo 'physics_port=0' >> clean/replace.ini && G64_ROWS_LIST=plant_rows.txt nice -n 10 timeout 120 ../bsp_boot_rows > plant.txt 2>&1; mv replace.keep clean/replace.ini
python3 ../../rows/rows_check.py plant_rows.txt host_rows.txt --refused plant.txt --expect-fail | tail -1" "$S/stage_rows" > "$S/out.txt" 2>&1
r=$?; cat "$S/out.txt"; rm -rf "$S"; exit $r
