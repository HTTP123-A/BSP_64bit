// xsharedcd8530_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8530_lc4_calls.h"

namespace game::xsharedcd8530_lc4 {
namespace {
// CD8530
s32 function_CD8530() {
    exe::Mit_PoolAllocator_404_32_Construct(game::exe::var::scene::backValue3);
    return exe::function_BF6FF5(kFunction_CE0F10);
}

// CD85D0
void function_CD85D0() {
    if (g_10903DC != 0) return;
    g_10903DC = 1;
    g_10903EC = kText_cQuadTreeNode;
    exe::TypeInfo_Initialize3dNode(game::exe::var::describeType::base);
    auto* typeId = g_108FF94.get();
    g_10903E4 = g_108FF90;
    g_10903E8.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_10903E0 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8530), "lanec_shared", "function_CD8530", GAME_STDCALL(function_CD8530)},
    {EXE_ROW(fn::shared::function_CD85D0), "lanec_shared", "function_CD85D0", GAME_STDCALL(function_CD85D0)},
};
const bool installed = install(rows);
}  // namespace
}
