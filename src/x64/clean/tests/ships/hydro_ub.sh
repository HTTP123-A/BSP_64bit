#!/bin/bash
# hydro_ub.sh "COMMANDS": builds own/shared, own/ships/{hydro,heel,helm}.cpp and hydro_test.cpp with g++ on the Ubuntu machine (~/bsp_ci/agents/laneE_hydro) against
# the oracle (the translated exe, ../fn_ora) and runs COMMANDS there; the program is ./t GROUP [NAME]. Groups: hydro, heel2. ROUNDS=n, CLOSE=tolerance.
#   bash tests/ships/hydro_ub.sh "./t hydro"        (from src/x64/clean, after tools/build/player.py stage overlay: the Lua types come from its gen_src)
H="$(cd "$(dirname "$0")" && pwd)"; C="$H/../.."; R="$(cd "$C/../../.." && pwd)"; OUT="$R/out/linux/hydro"; mkdir -p "$OUT"
G="$(ls -d "$R"/out/player/tree*/clean/gen_src/modules | head -1)"; [ -d "$G/lua_cpp" ] || { echo "no staged gen_src: run tools/build/player.py stage overlay"; exit 1; }
cd "$C" && { for f in geometry library_arrays library_objects library_trees memory observers strings tick_order; do echo own/shared/$f.cpp; done; echo own/ships/hydro.cpp; echo own/ships/heel.cpp; echo own/ships/helm.cpp; echo tests/ships/hydro_test.cpp; echo tests/writer/harness.cpp; } > "$OUT/linux_sources.txt"
rm -rf "$OUT/lua" && mkdir -p "$OUT/lua" && cp -r "$G/lua_cpp" "$G/gui" "$OUT/lua/" && python "$H/gcc_order.py" "$OUT/lua/lua_cpp/lua_types.h" || exit 1
tar --exclude='own/generated_*' --exclude='own/lanec_*' -czf "$OUT/linux_sources.tgz" *.h own tests/writer tests/ships -C "$OUT" lua
cp "$C/tests/linux/std_first.h" "$OUT/" 2>/dev/null
bash "$R/../Battlestation Pacifics/MOD/tools/autotest/ub.sh" big laneE_hydro "mkdir -p clean new && ln -sfn ../fn_ora/bodies/runtime runtime && cp ../ships_ub/linux_test.mk ../ships_ub/ub.mk . && tar -xzf linux_sources.tgz -C new && rsync -rc new/ clean/ && make -k -j10 -f ub.mk t > make.log 2>&1 || echo BUILD FAILED; grep -E 'error|undefined|multiple' make.log | head -40 | cut -c1-260; export ORA_EXE=\$PWD/../fn_ora/bsp_hybrid.exe; $1" "$OUT/linux_sources.tgz" "$OUT/linux_sources.txt"
