#!/bin/bash
# ub.sh "COMMANDS": builds own/shared, own/ships and the tests of this folder on the Ubuntu machine and runs COMMANDS there (test program: ./t). As fn_tools/lib/linux_test.sh, with the Lua types and our folder of tests.
H="$(cd "$(dirname "$0")" && pwd)"; C="$H/../.."; S="$C/../.."; OUT="$S/fn_tools/out/linux/ships_ub"; mkdir -p "$OUT"; L="$S/fn_tools/lib"
python "$H/make_cases.py" || exit 1
cd "$C" && { find own/shared own/ships -name '*.cpp'; echo own/gui_call.cpp; ls tests/ships/ships_test*.cpp tests/writer/harness.cpp; } | sort -u > "$OUT/linux_sources.txt"
rm -rf "$OUT/lua" && mkdir -p "$OUT/lua" && cp -r "$S/guest64/clean/gen_src/modules/lua_cpp" "$S/guest64/clean/gen_src/modules/gui" "$OUT/lua/"
python "$H/gcc_order.py" "$OUT/lua/lua_cpp/lua_types.h"                           # g++ wants a function with the result "auto" before its first use
tar -czf "$OUT/linux_sources.tgz" *.h own tests/writer tests/ships -C "$OUT" lua
bash "$S/../../tools/autotest/ub.sh" big ships_ub "mkdir -p clean new && ln -sfn ../fn_ora/bodies/runtime runtime && tar -xzf linux_sources.tgz -C new && rsync -rc new/ clean/ && make -k -j10 -f ub.mk t > make.log 2>&1 || echo BUILD FAILED; grep -E 'error|undefined|multiple' make.log | head -40 | cut -c1-230; export ORA_EXE=\$PWD/../fn_ora/bsp_hybrid.exe; $1" "$OUT/linux_sources.tgz" "$OUT/linux_sources.txt" "$L/linux_test.mk" "$H/ub.mk"
