// xsharedce110e_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce110e_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedce110e_lc4 {
namespace {
// CE110E
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CE110E(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi;
    bool less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    goto atCE110E;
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
atCE110E:
    ecx = game::exe::var::data::data_109DD60;
    goto atBF5903;
}

// CE1118
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CE1118(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    bool zero = false;
    const u32 entry = c.esp;
    goto atCE1118;
atBF630A:
    goto atBF6324;
atBF630C:
    ecx = memory<u32>(eax * 4 + game::exe::var::data::data_109DD38);
    ++eax;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(game::exe::var::data::data_E1540C) = eax;
    if (zero) goto atBF6329;
    enter(c, entry, memory<u32>(eax * 4 + game::exe::var::data::data_109DD34), game::exe::fn::other::fn_BF5F37 + 0x3ED);
atBF6324:
    eax = memory<u32>(game::exe::var::data::data_E1540C);
atBF6329:
    if (eax < 0xAu) goto atBF630C;
    c.esp = entry + 4; return;
atCE1118:
    ecx = game::exe::var::data::data_109DD61;
    goto atBF630A;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CE110E), "lanec_shared", "sub_CE110E", enter_CE110E},
    {s32(game::exe::fn::shared::fn_CE1118), "lanec_shared", "sub_CE1118", enter_CE1118},
};
const bool installed = install(rows);
}  // namespace
}
