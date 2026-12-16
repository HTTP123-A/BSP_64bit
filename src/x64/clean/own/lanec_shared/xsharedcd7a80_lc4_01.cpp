// xsharedcd7a80_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7a80_lc4_calls.h"

namespace game::xsharedcd7a80_lc4 {
namespace {
// CD7A80
void function_CD7A80() {
    const float global_E13068 = g_E13068;
    const float x = -0.0f - global_E13068;
    g_108D4D0 = x;
    g_108D4D4 = x;
    g_108D4DC = global_E13068;
    g_108D4E0 = x;
    g_108D4E8 = x;
    g_108D4EC = global_E13068;
    g_108D4F4 = global_E13068;
    g_108D4F8 = global_E13068;
    g_108D500 = x;
    g_108D504 = x;
    g_108D508 = global_E13068;
    g_108D50C = global_E13068;
    g_108D510 = x;
    g_108D514 = global_E13068;
    g_108D518 = x;
    g_108D51C = global_E13068;
    g_108D520 = global_E13068;
    g_108D524 = global_E13068;
    g_108D528 = global_E13068;
    g_108D52C = global_E13068;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7A80), "lanec_shared", "function_CD7A80", GAME_STDCALL(function_CD7A80)},
};
const bool installed = install(rows);
}  // namespace
}
