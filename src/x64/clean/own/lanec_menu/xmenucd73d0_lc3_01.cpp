// xmenucd73d0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenucd73d0_lc3_calls.h"

namespace game::xmenucd73d0_lc3 {
namespace {
// CD73D0
s32 GuiObjectPool_InitializeGlobal() {
    exe::GuiObjectPool_Initialize(game::exe::var::data::data_F8BF50);
    return exe::function_BF6FF5(kFunction_GuiObjectPool_DestroyGlobal);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::menu::GuiObjectPool_InitializeGlobal), "lanec_menu", "GuiObjectPool_InitializeGlobal", GAME_STDCALL(GuiObjectPool_InitializeGlobal)},
};
const bool installed = install(rows);
}  // namespace
}
