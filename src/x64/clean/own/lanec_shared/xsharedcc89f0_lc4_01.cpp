// xsharedcc89f0_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedcc89f0_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedcc89f0_lc4 {
namespace {
// CC89F0
s32 function_CC89F0() {
    exe::Mit_PoolAllocator_20_128_Construct();
    return exe::function_BF6FF5(kFunction_CD9250);
}

// CC8DB0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CC8DB0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = game::exe::fn::shared::fn_CD9470;
    enter(c, entry - 4, game::exe::fn::scene::atEnd, game::exe::fn::shared::fn_CC8DB0 + 0xA);
    ecx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::function_CC89F0), "lanec_shared", "function_CC89F0", GAME_STDCALL(function_CC89F0)},
    {s32(game::exe::fn::shared::fn_CC8DB0), "lanec_shared", "sub_CC8DB0", enter_CC8DB0},
};
const bool installed = install(rows);
}  // namespace
}
