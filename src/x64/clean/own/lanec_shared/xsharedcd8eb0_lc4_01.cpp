// xsharedcd8eb0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8eb0_lc4_calls.h"

namespace game::xsharedcd8eb0_lc4 {
namespace {
// CD8EB0
s32 function_CD8EB0() {
    exe::CharacterString_AssignCounted(g_E15118 * 28 + s32(game::exe::var::data::data_109D018), kText_PERF_RENDERPIPE_FLUSH, 21);
    const s32 global_E15118 = g_E15118;
    g_109DB40 = global_E15118;
    const s32 value = global_E15118 + 1;
    g_E15118 = value;
    return value;
}

// CD8EF0
s32 function_CD8EF0() {
    exe::CharacterString_AssignCounted(g_E15118 * 28 + s32(game::exe::var::data::data_109D018), kText_PERF_SHADERACTIVATE, 19);
    const s32 global_E15118 = g_E15118;
    g_109DB44 = global_E15118;
    const s32 value = global_E15118 + 1;
    g_E15118 = value;
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8EB0), "lanec_shared", "function_CD8EB0", GAME_STDCALL(function_CD8EB0)},
    {EXE_ROW(fn::shared::function_CD8EF0), "lanec_shared", "function_CD8EF0", GAME_STDCALL(function_CD8EF0)},
};
const bool installed = install(rows);
}  // namespace
}
