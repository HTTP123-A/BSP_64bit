// xsave7af090b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xsave7af090b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xsave7af090b {
namespace {
// 7AF090
// to be polished: plain form, because: plain form asked for
void enter_7AF090(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    word4 = ebx;
    ebx = arg1;
    word8 = esi;
    wordC = edi;
    edi = ecx;
    esi = 0;
    goto at7AF0A0;
at7AF0A0:
    ecx = memory<u32>(edi + 8);
    if (ecx == 0) goto at7AF0FF;
    eax = memory<u32>(edi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at7AF0FF;
    if (ecx == 0) goto at7AF0C3;
    eax = memory<u32>(edi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at7AF0C8;
at7AF0C3:
    enter(c, entry - 0xC, game::exe::fn::crt::invalidParameter, game::exe::fn::files::BSP_Point3PtrArray_SaveToArchive + 0x38);  // LIBCRT_unmatched_00bf6713
at7AF0C8:
    eax = memory<u32>(edi + 8);
    { const u32 left = memory<u32>(eax + esi * 4), right = 0, result = u32(left - right); zero = result == 0; }
    eax = eax + esi * 4;
    setLow(ecx, (!zero) ? 1 : 0);
    eax = (entry - 0x14);
    memory<u8>(eax + 4) = u8(u8(ecx));
    memory<u32>(eax) = 3;
    eax = (entry - 0x1C);
    memory<u32>(eax) = 1;
    memory<u32>(eax + 4) = esi;
    edx = memory<u32>(ebx);
    eax = memory<u32>(edx + 0xC);
    ecx = ebx;
    enter(c, entry - 0x1C, eax, game::exe::fn::files::BSP_Point3PtrArray_SaveToArchive + 0x6A);
    esi += 1;
    goto at7AF0A0;
at7AF0FF:
    edi = wordC;
    esi = word8;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::files::BSP_Point3PtrArray_SaveToArchive), "auto_save", "Point3PtrArray_SaveToArchive", enter_7AF090},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007AF090 = &::game::xsave7af090b::enter_7AF090; extern "C" void k3_007AF090(x32::Cpu& c) { k3a_007AF090(c); }   // K3 direct target (batch 6: adapter of this module)
