// xsharedcd8af0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8af0_lc4_calls.h"

namespace game::xsharedcd8af0_lc4 {
namespace {
// CD8AF0
s32 function_CD8AF0() {
    exe::CharacterString_AssignCounted(g_E15118 * 28 + s32(game::exe::var::data::data_109D018), kText_PERF_APP_UPDATE, 15);
    const s32 global_E15118 = g_E15118;
    g_109D014 = global_E15118;
    const s32 value = global_E15118 + 1;
    g_E15118 = value;
    return value;
}

// CD8B30
s32 function_CD8B30() {
    exe::CharacterString_AssignCounted(g_E15118 * 28 + s32(game::exe::var::data::data_109D018), kText_PERF_GAME_ONMOVE, 16);
    const s32 global_E15118 = g_E15118;
    g_109DB08 = global_E15118;
    const s32 value = global_E15118 + 1;
    g_E15118 = value;
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8AF0), "lanec_shared", "function_CD8AF0", GAME_STDCALL(function_CD8AF0)},
    {EXE_ROW(fn::shared::function_CD8B30), "lanec_shared", "function_CD8B30", GAME_STDCALL(function_CD8B30)},
};
const bool installed = install(rows);
}  // namespace
}
