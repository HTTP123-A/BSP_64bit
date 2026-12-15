// xsharedcd72f0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd72f0_lc4_calls.h"

namespace game::xsharedcd72f0_lc4 {
namespace {
// CD72F0
s32 function_CD72F0() {
    exe::GuiSectionPool_Construct(0xF8BEACu);
    return exe::function_BF6FF5(kFunction_CE0AB0);
}

// CD7310
void function_CD7310() {
    if (g_F8BEA8 != 0) return;
    g_F8BEA8 = 1;
    g_F8BEF0 = kText_cGuiSection;
    exe::GuiElement_TypeIdInit(0xF8BC88u);
    auto* typeId = g_F8BC8C.get();
    g_F8BEE8 = g_F8BC88;
    g_F8BEEC.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BEE4 = value_4;
}

x32::Rep rows[] = {
    {0xCD72F0, "lanec_shared", "function_CD72F0", GAME_STDCALL(function_CD72F0)},
    {0xCD7310, "lanec_shared", "function_CD7310", GAME_STDCALL(function_CD7310)},
};
const bool installed = install(rows);
}  // namespace
}
