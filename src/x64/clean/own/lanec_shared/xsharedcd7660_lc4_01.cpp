// xsharedcd7660_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7660_lc4_calls.h"

namespace game::xsharedcd7660_lc4 {
namespace {
// CD7660
s32 function_CD7660() {
    exe::GuiSoundPool_Construct(game::exe::var::data::data_F8C0EC);
    return exe::function_BF6FF5(kFunction_CE0B20);
}

// CD7680
void function_CD7680() {
    if (g_F8C0E8 != 0) return;
    g_F8C0E8 = 1;
    g_F8C130 = kText_cGuiSound;
    exe::GuiElement_TypeIdInit(game::exe::var::menu::nameBaseClassValue);
    auto* typeId = g_F8BC8C.get();
    g_F8C128 = g_F8BC88;
    g_F8C12C.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8C124 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7660), "lanec_shared", "function_CD7660", GAME_STDCALL(function_CD7660)},
    {EXE_ROW(fn::shared::function_CD7680), "lanec_shared", "function_CD7680", GAME_STDCALL(function_CD7680)},
};
const bool installed = install(rows);
}  // namespace
}
