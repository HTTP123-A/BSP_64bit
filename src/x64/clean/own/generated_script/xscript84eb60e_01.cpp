// xscript84eb60e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscript84eb60e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xscript84eb60e {
namespace {
// 84EB60
void Stationary_ResetLuaClassTable() {
    exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_StationaryClass_nil, 0, 0, 2);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_Stationary_ResetLuaClassTable), "auto_script", "Stationary_ResetLuaClassTable", GAME_STDCALL(Stationary_ResetLuaClassTable)},
};
extern "C" const x32::Fn k3a_0084EB60 = GAME_STDCALL(Stationary_ResetLuaClassTable); extern "C" void k3_0084EB60(x32::Cpu& c) { k3a_0084EB60(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
