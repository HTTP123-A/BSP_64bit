// xsharedcd7f40_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd7f40_lc4_calls.h"

namespace game::xsharedcd7f40_lc4 {
namespace {
// CD7F40
void function_CD7F40() {
    if (g_10900C4 != 0) return;
    g_10900C4 = 1;
    g_10900D4 = kText_cAnimTrack;
    exe::InitializeSceneResource(game::exe::var::data::sceneResourceType);
    auto* typeId = g_1090214.get();
    g_10900CC = g_1090210;
    g_10900D0.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_10900C8 = value_4;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CD7F40), "lanec_shared", "function_CD7F40", GAME_STDCALL(function_CD7F40)},
};
const bool installed = install(rows);
}  // namespace
}
