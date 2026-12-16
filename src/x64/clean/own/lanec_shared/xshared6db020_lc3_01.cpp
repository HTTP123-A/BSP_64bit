// xshared6db020_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared6db020_lc3_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared6db020_lc3 {
namespace {
// 6DB020
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_6DB020(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg5 = memory<u32>(entry + 0x14), &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8);
    u32 &arg1 = memory<u32>(entry + 4), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    wordC = ebx;
    word10 = ebp;
    word14 = esi;
    word18 = edi;
    edi = arg2;
    { const u32 result = u32(edi); zero = result == 0; }
    esi = ecx;
    eax = memory<u32>(esi + 4);
    ebp = memory<u32>(eax);
    if (zero) goto at6DB03A;
    if (edi == esi) goto at6DB03F;
at6DB03A:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_6DB020 + 0x1F);  // LIBCRT_unmatched_00bf6713
at6DB03F:
    ebx = arg3;
    if (ebx != ebp) goto at6DB0A0;
    eax = arg4;
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = memory<u32>(esi + 4);
    if (zero) goto at6DB056;
    if (eax == esi) goto at6DB05B;
at6DB056:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_6DB020 + 0x3B);  // LIBCRT_unmatched_00bf6713
at6DB05B:
    if (arg5 != ebp) goto at6DB0A0;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 4);
    word1C = edx;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::other::MarkerClassRegistry_FullRootKeyDestruction, game::exe::fn::shared::fn_6DB020 + 0x4F);  // MarkerClassRegistry_FullRootKeyDestruction
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = eax;
    eax = memory<u32>(esi + 4);
    memory<u32>(esi + 8) = 0;
    memory<u32>(eax) = eax;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax + 8) = eax;
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(eax);
    eax = arg1;
    edi = word18;
    memory<u32>(eax) = esi;
    esi = word14;
    ebp = word10;
    memory<u32>(eax + 4) = ecx;
    ebx = wordC;
    c.esp = entry + 0x18; return;
at6DB0A0:
    if (edi == 0) goto at6DB0AA;
    if (edi == arg4) goto at6DB0AF;
at6DB0AA:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_6DB020 + 0x8F);  // LIBCRT_unmatched_00bf6713
at6DB0AF:
    if (ebx == arg5) goto at6DB0D6;
    ecx = entry + 8;
    enter(c, entry - 0x18, game::exe::fn::other::fn_6D7C10, game::exe::fn::shared::fn_6DB020 + 0x9E);
    word1C = ebx;
    word20 = edi;
    edx = entry - 8;
    word24 = edx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::fn_6DA190, game::exe::fn::shared::fn_6DB020 + 0xAC);
    ebx = arg3;
    edi = arg2;
    goto at6DB0A0;
at6DB0D6:
    eax = arg1;
    memory<u32>(eax) = edi;
    edi = word18;
    esi = word14;
    ebp = word10;
    memory<u32>(eax + 4) = ebx;
    ebx = wordC;
    c.esp = entry + 0x18; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_6DB020), "lanec_shared", "sub_6DB020", enter_6DB020},
};
const bool installed = install(rows);
}  // namespace
}
