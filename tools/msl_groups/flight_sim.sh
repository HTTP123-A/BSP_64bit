#!/bin/bash
# flight_sim.sh [GAME]: offline flight of ship-launched missiles from their real launchers (flight_sim.cpp) on the Ubuntu host big:
# the game's Lua 5.1.5 + smartweapons.lua + MOD\native\test\msl\step\step_world.lua, the game's missile headers. Then the PNGs (top + side per launcher):
#   bash tools/msl_groups/flight_sim.sh            -> out/flight_sim/flight_sim.csv, flight_sim.txt, <launcher>.png   (exit 0 = PASS)
R="$(cd "$(dirname "$0")/../.." && pwd)"; GAME="${GAME:-${1:-/c/BSP/BSP_Source/out/game}}"
MSL="/c/BSP/Battlestation Pacifics/MOD/native/test/msl/step"; G="$GAME/scripts"; OUTD="$R/out/flight_sim"
[ -f "$G/global/smartweapons.lua" ] || { echo "INFRA: no $G/global/smartweapons.lua"; exit 2; }
O="$(mktemp -d)"; S="$O/stage"; mkdir -p "$S/game/scripts/datatables/autoload" "$S/game/scripts/global" "$S/msl" "$S/shared" "$OUTD"
cp "$G/fundamentals.lua" "$S/game/scripts/"; cp "$G/datatables/shipglobals.lua" "$G/datatables/scriptoptions.lua" "$S/game/scripts/datatables/"
cp "$G/datatables/autoload/vehicleclasses.lua" "$S/game/scripts/datatables/autoload/"; cp "$G/global/smartweapons.lua" "$S/game/scripts/global/"
cp "$MSL/step_world.lua" "$S/msl/"; cp "$R"/src/shared/msl_*.h "$S/shared/"
M="$R/src/x64/clean/own/weapons/missiles"
cp "$R/tools/msl_groups/flight_sim.cpp" "$M/missile_host.h" "$M/shot_inbox.h" "$M/launch_style.h" "$M/cell_launch.h" "$M/missile_reach.h" "$S/msl/"
cat > "$S/run.sh" <<'EOS'
renice -n 19 $$ >/dev/null
[ -f lua51/liblua.a ] || { rm -rf lua51 && cp -r ~/lua51src/lua-5.1.5/src lua51 && sed -i "s/^#define LUA_COMPAT_LSTR\t\t1/#define LUA_COMPAT_LSTR\t\t2/" lua51/luaconf.h && make -C lua51 -j8 liblua.a CFLAGS="-O2 -DLUA_USE_LINUX" > lua51.log 2>&1; }
rm -f flight_sim; g++ -std=c++17 -O2 -Ishared -Imsl -o flight_sim msl/flight_sim.cpp lua51/liblua.a -lm -ldl 2>&1 | grep -E "error" | head
export LC_ALL=C
nice -n 19 ./flight_sim game/scripts/global/smartweapons.lua msl/step_world.lua flight_sim.csv > flight_sim.txt 2>&1; echo "exit $?" >> flight_sim.txt
cat flight_sim.txt
EOS
UB="$R/../Battlestation Pacifics/MOD/tools/autotest/ub.sh"; [ -f "$UB" ] || UB="/c/BSP/Battlestation Pacifics/MOD/tools/autotest/ub.sh"
OUT="$(bash "$UB" big flight_sim "rm -rf game msl shared && cp -r stage/. . && rm -rf stage && bash run.sh" "$S" 2>&1)"; rm -rf "$O"
echo "$OUT" > "$OUTD/flight_sim.txt"; echo "$OUT" | tail -40
bash "$UB" big flight_sim get flight_sim.csv "$OUTD/flight_sim.csv"
python -B "$R/tools/msl_groups/flight_sim_plot.py" "$OUTD/flight_sim.csv" "$OUTD" || echo "plot failed"
echo "$OUT" | grep -qx PASS
