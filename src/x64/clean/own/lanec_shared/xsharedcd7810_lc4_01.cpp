// xsharedcd7810_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7810_lc4_calls.h"

namespace game::xsharedcd7810_lc4 {
namespace {
// CD7810
s32 function_CD7810() {
    g_F8C284 = exe::CriticalSection_Create();
    return exe::function_BF6FF5(kFunction_CE0B80);
}

// CD7850
void function_CD7850() {
    if (g_F8D2CC != 0) return;
    g_F8D2CC = 1;
    g_F8D318 = kText_MwParticleSystem;
    exe::TypeInfo_Initialize3dObject(game::exe::var::describeType::base2);
    auto* typeId = g_1090038.get();
    g_F8D30C = g_1090034;
    g_F8D310.address = addressOf(typeId);
    g_F8D314 = g_109003C;
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_F8D308 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7810), "lanec_shared", "function_CD7810", GAME_STDCALL(function_CD7810)},
    {EXE_ROW(fn::shared::function_CD7850), "lanec_shared", "function_CD7850", GAME_STDCALL(function_CD7850)},
};
const bool installed = install(rows);
}  // namespace
}
