// xshared4c2900_lc3_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared4c2900_lc3_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared4c2900_lc3 {
namespace {
// 4C2900
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_4C2900(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4);
    word4 = 0x1Cu;
    enter(c, entry - 4, game::exe::fn::crt::newMemory, game::exe::fn::shared::fn_4C2900 + 0x7);  // operator_new_00bf681b
    if (eax == 0) goto at4C2914;
    memory<u32>(eax) = 0;
at4C2914:
    ecx = eax + 4;
    if (ecx == 0) goto at4C2921;
    memory<u32>(ecx) = 0;
at4C2921:
    ecx = eax + 8;
    if (ecx == 0) goto at4C292E;
    memory<u32>(ecx) = 0;
at4C292E:
    memory<u8>(eax + 0x18) = u8(1);
    memory<u8>(eax + 0x19) = u8(0);
    c.esp = entry + 4; return;
}

// 4D23D0
// to be polished: plain form, because: BUG TypeError("'NoneType' object is not subscriptable")
void enter_4D23D0(Cpu& c) {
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
    if (zero) goto at4D23EA;
    if (edi == esi) goto at4D23EF;
at4D23EA:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_4D23D0 + 0x1F);  // LIBCRT_unmatched_00bf6713
at4D23EF:
    ebx = arg3;
    if (ebx != ebp) goto at4D2450;
    eax = arg4;
    { const u32 result = u32(eax); zero = result == 0; }
    ebp = memory<u32>(esi + 4);
    if (zero) goto at4D2406;
    if (eax == esi) goto at4D240B;
at4D2406:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_4D23D0 + 0x3B);  // LIBCRT_unmatched_00bf6713
at4D240B:
    if (arg5 != ebp) goto at4D2450;
    ecx = memory<u32>(esi + 4);
    edx = memory<u32>(ecx + 4);
    word1C = edx;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::other::fn_4C1FF0, game::exe::fn::shared::fn_4D23D0 + 0x4F);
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
at4D2450:
    if (edi == 0) goto at4D245A;
    if (edi == arg4) goto at4D245F;
at4D245A:
    enter(c, entry - 0x18, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_4D23D0 + 0x8F);  // LIBCRT_unmatched_00bf6713
at4D245F:
    if (ebx == arg5) goto at4D2486;
    ecx = entry + 8;
    enter(c, entry - 0x18, game::exe::fn::other::fn_4B7C70, game::exe::fn::shared::fn_4D23D0 + 0x9E);
    word1C = ebx;
    word20 = edi;
    edx = entry - 8;
    word24 = edx;
    ecx = esi;
    enter(c, entry - 0x24, game::exe::fn::other::fn_4D01E0, game::exe::fn::shared::fn_4D23D0 + 0xAC);
    ebx = arg3;
    edi = arg2;
    goto at4D2450;
at4D2486:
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
    {s32(game::exe::fn::shared::fn_4C2900), "lanec_shared", "sub_4C2900", enter_4C2900},
    {s32(game::exe::fn::shared::fn_4D23D0), "lanec_shared", "sub_4D23D0", enter_4D23D0},
};
const bool installed = install(rows);
}  // namespace
}
