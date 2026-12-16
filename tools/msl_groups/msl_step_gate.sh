#!/bin/bash
# msl_step_gate.sh [GAME]: the gate of the missile port: step_diff (MOD\native\test\msl\step) runs smartweapons.lua (the game's, real Lua 5.1.5)
# and the C++ of src/shared/msl_*.h side by side on the Ubuntu host big, 20 seeds x 600 ticks. PASS = 0 missile / SAM / AAM / torpedo ticks differ.
# The x64 player build compiles the same headers (vendor/bsp_src/src/shared, equal but for one macro line); keep the two copies equal.
#   bash tools/msl_groups/msl_step_gate.sh                 (GAME defaults to C:\BSP\BSP_Source\out\game)
# 17/12: with the headers before BURKE_MSL in C++: 39,996 missile ticks and 10,289 SAM ticks differed; after: 0.
R="$(cd "$(dirname "$0")/../.." && pwd)"; GAME="${GAME:-${1:-/c/BSP/BSP_Source/out/game}}"; MSL="$R/../Battlestation Pacifics/MOD/native/test/msl/step"
[ -d "$MSL" ] || MSL="/c/BSP/Battlestation Pacifics/MOD/native/test/msl/step"
G="$GAME/scripts"; [ -f "$G/global/smartweapons.lua" ] || { echo "INFRA: no $G/global/smartweapons.lua"; exit 2; }
for f in msl_step.h msl_sam.h msl_core.h msl_aam.h msl_torp.h; do
  diff -q <(grep -v '_M_IX86\|BSP_X86' "$R/src/shared/$f" | tr -d '\r') <(grep -v '_M_IX86\|BSP_X86' "$R/vendor/bsp_src/src/shared/$f" | tr -d '\r') >/dev/null || { echo "FAIL: src/shared/$f and vendor/bsp_src/src/shared/$f differ"; exit 1; }
done
O="$(mktemp -d)"; S="$O/stage"; mkdir -p "$S/game/scripts/datatables/autoload" "$S/game/scripts/global" "$S/msl" "$S/shared"
cp "$G/fundamentals.lua" "$S/game/scripts/"; cp "$G/datatables/shipglobals.lua" "$G/datatables/scriptoptions.lua" "$S/game/scripts/datatables/"
cp "$G/datatables/autoload/vehicleclasses.lua" "$S/game/scripts/datatables/autoload/"; cp "$G/global/smartweapons.lua" "$S/game/scripts/global/"
cp "$MSL/step_diff.cpp" "$MSL/step_world.lua" "$S/msl/"; cp "$R"/src/shared/msl_*.h "$S/shared/"
cat > "$S/run.sh" <<'EOS'
renice -n 19 $$ >/dev/null
[ -f lua51/liblua.a ] || { rm -rf lua51 && cp -r ~/lua51src/lua-5.1.5/src lua51 && sed -i "s/^#define LUA_COMPAT_LSTR\t\t1/#define LUA_COMPAT_LSTR\t\t2/" lua51/luaconf.h && make -C lua51 -j8 liblua.a CFLAGS="-O2 -DLUA_USE_LINUX" > lua51.log 2>&1; }
rm -f msl_step; g++ -std=c++17 -O2 -DLUA51 -Ishared -Ilua51 -o msl_step msl/step_diff.cpp lua51/liblua.a -lm -ldl 2>&1 | grep error | head
export GAME=$PWD/game/scripts LC_ALL=C
nice -n 19 ./msl_step game/scripts/global/smartweapons.lua msl/step_world.lua 20 600 2>&1 | tail -7
EOS
OUT="$(bash "$R/../Battlestation Pacifics/MOD/tools/autotest/ub.sh" big msl_gate "rm -rf game msl shared && cp -r stage/. . && rm -rf stage && bash run.sh" "$S" 2>&1)"; rm -rf "$O"
echo "$OUT"; echo "$OUT" | grep -qx PASS
