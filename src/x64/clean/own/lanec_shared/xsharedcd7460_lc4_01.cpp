// xsharedcd7460_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7460_lc4_calls.h"

namespace game::xsharedcd7460_lc4 {
namespace {
// CD7460
void CG_static_init() {
    if (g_F8BF9C != 0) return;
    g_F8BF9C = 1;
    g_F8BFE4 = kText_cGuiGroup;
    exe::GuiElement_TypeIdInit(game::exe::var::menu::nameBaseClassValue);
    auto* typeId = g_F8BC8C.get();
    g_F8BFDC = g_F8BC88;
    g_F8BFE0.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BFD8 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::CG_static_init), "lanec_shared", "CG_static_init", GAME_STDCALL(CG_static_init)},
};
const bool installed = install(rows);
}  // namespace
}
