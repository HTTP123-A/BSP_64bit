// xsharedcd8d70_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8d70_lc4_calls.h"

namespace game::xsharedcd8d70_lc4 {
namespace {
// CD8D70
s32 function_CD8D70() {
    exe::CharacterString_AssignCounted(g_E15118 * 28 + s32(game::exe::var::data::data_109D018), kText_PERF_IS_VISIBLE, 15);
    const s32 global_E15118 = g_E15118;
    g_109DB2C = global_E15118;
    const s32 value = global_E15118 + 1;
    g_E15118 = value;
    return value;
}

// CD8DB0
s32 function_CD8DB0() {
    exe::CharacterString_AssignCounted(g_E15118 * 28 + s32(game::exe::var::data::data_109D018), kText_PERF_GAME_BEGINRENDER, 21);
    const s32 global_E15118 = g_E15118;
    g_109DB30 = global_E15118;
    const s32 value = global_E15118 + 1;
    g_E15118 = value;
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8D70), "lanec_shared", "function_CD8D70", GAME_STDCALL(function_CD8D70)},
    {EXE_ROW(fn::shared::function_CD8DB0), "lanec_shared", "function_CD8DB0", GAME_STDCALL(function_CD8DB0)},
};
const bool installed = install(rows);
}  // namespace
}
