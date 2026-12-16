// xsharedcd90b7_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcd90b7_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcd90b7_lc4 {
namespace {
// CD90B7
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CD90B7(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CE1118;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CD90B7 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

// CD90D0
void function_CD90D0() {
    if (g_109E9C0 != 0) return;
    g_109E9C0 = 1;
    g_109E9D0 = kText_cShaderTextureSource;
    exe::TypeInfo_InitializeShaderDataSource(game::exe::var::data::sceneTypes);
    auto* typeId = g_F8D42C.get();
    g_109E9C8 = g_F8D428;
    g_109E9CC.address = addressOf(typeId);
    auto* counterSingleton = exe::TypeId_GetCounterSingleton(typeId);
    const s32 value_4 = counterSingleton->field_4;
    counterSingleton->field_4 = value_4 + 1;
    g_109E9C4 = value_4;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CD90B7), "lanec_shared", "sub_CD90B7", enter_CD90B7},
    {EXE_ROW(fn::shared::function_CD90D0), "lanec_shared", "function_CD90D0", GAME_STDCALL(function_CD90D0)},
};
const bool installed = install(rows);
}  // namespace
}
