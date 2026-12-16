// xships8039e0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xships8039e0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships8039e0e {
namespace {
// 8039E0
void ReconTables_InstallCategories() {
    auto* object = pointer<Object_2>(game::exe::var::ship::categoryNamed);
    ReconTableScope reconTableScope{};
    for (;;) {
        const s32 constructNamed = exe::ReconTableScope_ConstructNamed(&reconTableScope, g_E188A8->field_1A08->field_4, object->field_0);
        const s32 value_4 = reconTableScope.field_4->field_4;
        reconTableScope.vtable00 = kTable_ReconTableScope;
        exe::function_A673E0(value_4, -2, constructNamed);
        object = advance(object, 4);
        if (s32(addressOf(object)) >= s32(game::exe::var::data::data_E0B5DC)) return;
    }
}

x32::Rep rows[] = {
    {EXE_ROW(fn::planes::BSP_ReconTables_InstallCategories), "auto_ships", "ReconTables_InstallCategories", GAME_STDCALL(ReconTables_InstallCategories)},
};
extern "C" const x32::Fn k3a_008039E0 = GAME_STDCALL(ReconTables_InstallCategories); extern "C" void k3_008039E0(x32::Cpu& c) { k3a_008039E0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
