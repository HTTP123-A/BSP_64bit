// xsharedcd8480_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8480_lc4_calls.h"

namespace game::xsharedcd8480_lc4 {
namespace {
// CD8480
void function_CD8480() {
    if (g_10902E1 != 0) return;
    g_10902E1 = 1;
    g_1090338 = kText_cGroup;
    exe::TypeInfo_Initialize3dNode(game::exe::var::describeType::base);
    auto* typeId = g_108FF94.get();
    g_1090330 = g_108FF90;
    g_1090334.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_109032C = value_4;
}

// CD84D0
void function_CD84D0() {
    if (g_1090340 != 0) return;
    g_1090340 = 1;
    g_1090354 = kText_cSkined3dObject;
    exe::TypeInfo_Initialize3dObject(game::exe::var::describeType::base2);
    auto* typeId = g_1090038.get();
    g_1090348 = g_1090034;
    g_109034C.address = addressOf(typeId);
    g_1090350 = g_109003C;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090344 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8480), "lanec_shared", "function_CD8480", GAME_STDCALL(function_CD8480)},
    {EXE_ROW(fn::shared::function_CD84D0), "lanec_shared", "function_CD84D0", GAME_STDCALL(function_CD84D0)},
};
const bool installed = install(rows);
}  // namespace
}
