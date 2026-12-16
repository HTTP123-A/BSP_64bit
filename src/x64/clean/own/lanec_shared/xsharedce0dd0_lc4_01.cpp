// xsharedce0dd0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce0dd0_lc4_calls.h"

namespace game::xsharedce0dd0_lc4 {
namespace {
// CE0DD0
void function_CE0DD0(s32 value) {
    const s32 global_108FF34 = g_108FF34;
    if (global_108FF34 != 0) {
        exe::STL_NativeStringRange_Destroy(global_108FF34, g_108FF38, game::exe::var::data::data_108FF30, value);
        exe::free(g_108FF34);
    }
    g_108FF34 = 0;
    g_108FF38 = 0;
    g_108FF3C = 0;
}

// CE0E70
void function_CE0E70() {
    as<String>(&g_10900D8)->destroy();
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE0DD0), "lanec_shared", "function_CE0DD0", GAME_MEMBER(function_CE0DD0)},
    {EXE_ROW(fn::shared::fn_CE0E70), "lanec_shared", "function_CE0E70", GAME_STDCALL(function_CE0E70)},
};
const bool installed = install(rows);
}  // namespace
}
