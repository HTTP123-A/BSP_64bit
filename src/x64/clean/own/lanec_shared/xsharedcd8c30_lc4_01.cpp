// xsharedcd8c30_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8c30_lc4_calls.h"

namespace game::xsharedcd8c30_lc4 {
namespace {
// CD8C30
s32 function_CD8C30() {
    exe::CharacterString_AssignCounted(g_E15118 * 28 + s32(game::exe::var::data::data_109D018), kText_PERF_3D_SCENE_RENDER, 20);
    const s32 global_E15118 = g_E15118;
    g_109DB18 = global_E15118;
    const s32 value = global_E15118 + 1;
    g_E15118 = value;
    return value;
}

// CD8C70
s32 function_CD8C70() {
    exe::CharacterString_AssignCounted(g_E15118 * 28 + s32(game::exe::var::data::data_109D018), kText_PERF_QUAD_TREE_NODE_RENDER, 26);
    const s32 global_E15118 = g_E15118;
    g_109DB1C = global_E15118;
    const s32 value = global_E15118 + 1;
    g_E15118 = value;
    return value;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8C30), "lanec_shared", "function_CD8C30", GAME_STDCALL(function_CD8C30)},
    {EXE_ROW(fn::shared::function_CD8C70), "lanec_shared", "function_CD8C70", GAME_STDCALL(function_CD8C70)},
};
const bool installed = install(rows);
}  // namespace
}
