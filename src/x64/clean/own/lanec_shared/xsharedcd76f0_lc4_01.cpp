// xsharedcd76f0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd76f0_lc4_calls.h"

namespace game::xsharedcd76f0_lc4 {
namespace {
// CD76F0
void function_CD76F0() {
    if (g_F8C138 != 0) return;
    g_F8C138 = 1;
    g_F8C180 = kText_cGuiClipBox;
    exe::GuiElement_TypeIdInit(game::exe::var::menu::nameBaseClassValue);
    auto* typeId = g_F8BC8C.get();
    g_F8C178 = g_F8BC88;
    g_F8C17C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8C174 = value_4;
}

// CD7740
s32 function_CD7740() {
    exe::GuiFrameBoxPool_Construct(game::exe::var::data::data_F8C188);
    return exe::function_BF6FF5(kFunction_CE0B40);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD76F0), "lanec_shared", "function_CD76F0", GAME_STDCALL(function_CD76F0)},
    {EXE_ROW(fn::shared::function_CD7740), "lanec_shared", "function_CD7740", GAME_STDCALL(function_CD7740)},
};
const bool installed = install(rows);
}  // namespace
}
