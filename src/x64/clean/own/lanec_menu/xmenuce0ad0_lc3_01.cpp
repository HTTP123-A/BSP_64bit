// xmenuce0ad0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenuce0ad0_lc3_calls.h"

namespace game::xmenuce0ad0_lc3 {
namespace {
// CE0AD0
s32 GuiObjectPool_DestroyGlobal() {
    return exe::GuiObjectPool_Destroy(game::exe::var::data::data_F8BF50);
}

// CE0AE0
s32 GuiGroupPool_DestroyGlobal() {
    return exe::GuiGroupPool_Destroy(game::exe::var::data::data_F8BFA0);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::hud::BSP_GuiObjectPool_DestroyGlobal), "lanec_menu", "GuiObjectPool_DestroyGlobal", GAME_STDCALL(GuiObjectPool_DestroyGlobal)},
    {EXE_ROW(fn::hud::BSP_GuiGroupPool_DestroyGlobal), "lanec_menu", "GuiGroupPool_DestroyGlobal", GAME_STDCALL(GuiGroupPool_DestroyGlobal)},
};
const bool installed = install(rows);
}  // namespace
}
