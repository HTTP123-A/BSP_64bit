// xsharedcd8920_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd8920_lc4_calls.h"

namespace game::xsharedcd8920_lc4 {
namespace {
// CD8920
s32 function_CD8920() {
    return exe::Crc32_BuildTable(game::exe::var::data::data_1090500);
}

// CD8930
void function_CD8930() {
    if (g_109090C != 0) return;
    g_109090C = 1;
    g_1090920 = kText_cCloudInstance;
    exe::TypeInfo_Initialize3dObject(game::exe::var::describeType::base2);
    auto* typeId = g_1090038.get();
    g_1090914 = g_1090034;
    g_1090918.address = addressOf(typeId);
    g_109091C = g_109003C;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_1090910 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD8920), "lanec_shared", "function_CD8920", GAME_STDCALL(function_CD8920)},
    {EXE_ROW(fn::shared::function_CD8930), "lanec_shared", "function_CD8930", GAME_STDCALL(function_CD8930)},
};
const bool installed = install(rows);
}  // namespace
}
