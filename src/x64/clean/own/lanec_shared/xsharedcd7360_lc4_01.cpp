// xsharedcd7360_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7360_lc4_calls.h"

namespace game::xsharedcd7360_lc4 {
namespace {
// CD7360
s32 function_CD7360() {
    exe::GuiLinePool_Construct(game::exe::var::menu::deleteLineValue);
    return exe::function_BF6FF5(kFunction_CE0AC0);
}

// CD7380
void function_CD7380() {
    if (g_F8BEF8 != 0) return;
    g_F8BEF8 = 1;
    g_F8BF40 = kText_cGuiLine;
    exe::GuiElement_TypeIdInit(game::exe::var::menu::nameBaseClassValue);
    auto* typeId = g_F8BC8C.get();
    g_F8BF38 = g_F8BC88;
    g_F8BF3C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BF34 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7360), "lanec_shared", "function_CD7360", GAME_STDCALL(function_CD7360)},
    {EXE_ROW(fn::shared::function_CD7380), "lanec_shared", "function_CD7380", GAME_STDCALL(function_CD7380)},
};
const bool installed = install(rows);
}  // namespace
}
