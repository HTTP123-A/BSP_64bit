// xsharedce1080_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce1080_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedce1080_lc4 {
namespace {
// CE1080
void function_CE1080() {
    exe::destroyArray(game::exe::var::data::data_109D018, 28, 100, kFunction_LegacySboString_Destroy);
}

// CE10FA
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CE10FA(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    goto atCE10FA;
atBF5903:
    word4 = game::exe::var::data::data_E1536C;
    enter(c, entry - 4, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::shared::fn_BF58D4 + 0x3A);
    if (s32(eax) >= 0) goto atBF592B;
    word4 = esi;
    esi = game::exe::var::data::data_109DC48;
atBF5918:
    word8 = esi;
    enter(c, entry - 8, game::exe::fn::other::fn_BF62C9, game::exe::fn::shared::fn_BF58D4 + 0x4A);
    esi += 0x18u;
    { const u32 left = esi, right = game::exe::var::data::data_109DCA8, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    ecx = word8;
    if (less) goto atBF5918;
    esi = word4;
atBF592B:
    c.esp = entry + 4; return;
atCE10FA:
    ecx = game::exe::var::data::data_109DCA8;
    goto atBF5903;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::shared::fn_CE1080), "lanec_shared", "function_CE1080", GAME_STDCALL(function_CE1080)},
    {s32(game::exe::fn::shared::fn_CE10FA), "lanec_shared", "sub_CE10FA", enter_CE10FA},
};
const bool installed = install(rows);
}  // namespace
}
