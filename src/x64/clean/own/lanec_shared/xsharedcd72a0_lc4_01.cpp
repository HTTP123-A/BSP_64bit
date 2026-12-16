// xsharedcd72a0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd72a0_lc4_calls.h"

namespace game::xsharedcd72a0_lc4 {
namespace {
// CD72A0
void function_CD72A0() {
    if (g_F8BE58 != 0) return;
    g_F8BE58 = 1;
    g_F8BEA0 = kText_cGuiCurve;
    exe::GuiElement_TypeIdInit(game::exe::var::menu::nameBaseClassValue);
    auto* typeId = g_F8BC8C.get();
    g_F8BE98 = g_F8BC88;
    g_F8BE9C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BE94 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD72A0), "lanec_shared", "function_CD72A0", GAME_STDCALL(function_CD72A0)},
};
const bool installed = install(rows);
}  // namespace
}
