// xsharedce1104_lc4_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsharedce1104_lc4_calls.h"
#include "../auto/plain_support.h"

namespace game::xsharedce1104_lc4 {
namespace {
// CE1104
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_CE1104(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    goto atCE1104;
at98DAF0:
    word4 = ecx;
    word8 = edi;
    edi = memory<u32>(ecx);
    if (edi == 0) goto at98DB39;
    wordC = 0;
    ecx = entry - 4;
    enter(c, entry - 0xC, game::exe::fn::other::fn_BF5993, game::exe::fn::render::fn_98DAF0 + 0x13);
    eax = memory<u32>(edi + 4);
    { const u32 result = u32(eax); carry = false; zero = result == 0; }
    if (carry || zero) goto at98DB15;
    if (eax >= 0xFFFFFFFFu) goto at98DB15;
    eax += 0xFFFFFFFFu;
    memory<u32>(edi + 4) = eax;
at98DB15:
    wordC = esi;
    esi = memory<u32>(edi + 4);
    { const u32 old = esi, result = u32(0 - old); esi = result; carry = old != 0; }
    esi = carry ? 0xFFFFFFFFu : 0;
    esi = ~esi;
    ecx = entry - 4;
    esi &= edi;
    enter(c, entry - 0xC, game::exe::fn::other::fn_BF59B4, game::exe::fn::render::fn_98DAF0 + 0x3A);
    if (esi == 0) goto at98DB38;
    eax = memory<u32>(esi);
    edx = memory<u32>(eax);
    word10 = 1;
    ecx = esi;
    enter(c, entry - 0x10, edx, game::exe::fn::render::fn_98DAF0 + 0x48);
at98DB38:
    esi = wordC;
at98DB39:
    edi = word8;
    ecx = word4;
    c.esp = entry + 4; return;
atCE1104:
    ecx = game::exe::var::data::data_109DCCC;
    goto at98DAF0;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_CE1104), "lanec_shared", "sub_CE1104", enter_CE1104},
};
const bool installed = install(rows);
}  // namespace
}
