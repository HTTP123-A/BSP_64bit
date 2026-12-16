// xmenucd73f0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenucd73f0_lc3_calls.h"

namespace game::xmenucd73f0_lc3 {
namespace {
// CD73F0
void GuiLayer_TypeIdStaticInit() {
    if (g_F8BF48 != 0) return;
    g_F8BF48 = 1;
    g_F8BF94 = kText_cGuiLayer;
    exe::GuiElement_TypeIdInit(game::exe::var::menu::nameBaseClassValue);
    auto* typeId = g_F8BC8C.get();
    g_F8BF8C = g_F8BC88;
    g_F8BF90.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8BF88 = value_4;
}

// CD7440
s32 GuiGroupPool_InitializeGlobal() {
    exe::GuiGroupPool_Construct(game::exe::var::data::data_F8BFA0);
    return exe::function_BF6FF5(kFunction_GuiGroupPool_DestroyGlobal);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiLayer_TypeIdStaticInit), "lanec_menu", "GuiLayer_TypeIdStaticInit", GAME_STDCALL(GuiLayer_TypeIdStaticInit)},
    {EXE_ROW(fn::menu::GuiGroupPool_InitializeGlobal), "lanec_menu", "GuiGroupPool_InitializeGlobal", GAME_STDCALL(GuiGroupPool_InitializeGlobal)},
};
const bool installed = install(rows);
}  // namespace
}
