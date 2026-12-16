// xsharedcd74b0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd74b0_lc4_calls.h"

namespace game::xsharedcd74b0_lc4 {
namespace {
// CD74B0
void function_CD74B0() {
    if (g_F8BFE8 != 0) return;
    g_F8BFE8 = 1;
    g_F8BFFC = kText_cGuiProgressbar;
    exe::GuiIcon_TypeIdInit(game::exe::var::menu::nameIconAtStartValue);
    auto* typeId = g_F8BDDC.get();
    g_F8BFF0 = g_F8BDD8;
    g_F8BFF4.address = addressOf(typeId);
    g_F8BFF8 = g_F8BDE0;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BFEC = value_4;
}

// CD7510
s32 function_CD7510() {
    exe::GuiScrollbarPool_Construct(game::exe::var::data::data_F8C004);
    return exe::function_BF6FF5(kFunction_CE0AF0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD74B0), "lanec_shared", "function_CD74B0", GAME_STDCALL(function_CD74B0)},
    {EXE_ROW(fn::shared::function_CD7510), "lanec_shared", "function_CD7510", GAME_STDCALL(function_CD7510)},
};
const bool installed = install(rows);
}  // namespace
}
