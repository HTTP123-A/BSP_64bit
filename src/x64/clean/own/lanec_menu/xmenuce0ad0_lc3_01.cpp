// xmenuce0ad0_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenuce0ad0_lc3_calls.h"

namespace game::xmenuce0ad0_lc3 {
namespace {
// CE0AD0
s32 GuiObjectPool_DestroyGlobal() {
    return exe::GuiObjectPool_Destroy(0xF8BF50u);
}

// CE0AE0
s32 GuiGroupPool_DestroyGlobal() {
    return exe::GuiGroupPool_Destroy(0xF8BFA0u);
}

x32::Rep rows[] = {
    {0xCE0AD0, "lanec_menu", "GuiObjectPool_DestroyGlobal", GAME_STDCALL(GuiObjectPool_DestroyGlobal)},
    {0xCE0AE0, "lanec_menu", "GuiGroupPool_DestroyGlobal", GAME_STDCALL(GuiGroupPool_DestroyGlobal)},
};
const bool installed = install(rows);
}  // namespace
}
