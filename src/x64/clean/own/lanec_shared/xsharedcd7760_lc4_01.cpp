// xsharedcd7760_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7760_lc4_calls.h"

namespace game::xsharedcd7760_lc4 {
namespace {
// CD7760
void function_CD7760() {
    if (g_F8C184 != 0) return;
    g_F8C184 = 1;
    g_F8C1CC = kText_cGuiFrameBox;
    exe::GuiElement_TypeIdInit(game::exe::var::menu::nameBaseClassValue);
    auto* typeId = g_F8BC8C.get();
    g_F8C1C4 = g_F8BC88;
    g_F8C1C8.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8C1C0 = value_4;
}

// CD77B0
s32 function_CD77B0() {
    exe::GuiAnimIconPool_Construct(game::exe::var::data::data_F8C1D4);
    return exe::function_BF6FF5(kFunction_CE0B50);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7760), "lanec_shared", "function_CD7760", GAME_STDCALL(function_CD7760)},
    {EXE_ROW(fn::shared::function_CD77B0), "lanec_shared", "function_CD77B0", GAME_STDCALL(function_CD77B0)},
};
const bool installed = install(rows);
}  // namespace
}
