// xmission6f7c20b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission6f7c20b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmission6f7c20b {
namespace {
// 6F7C20
// to be polished: plain form, because: plain form asked for
void enter_6F7C20(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10);
    word4 = esi;
    word8 = edi;
    edi = ecx;
    esi = memory<u32>(edi + 4);
    if (esi == memory<u32>(edi + 8)) goto at6F7D06;
    wordC = ebx;
    word10 = ebp;
at6F7C32:
    ebp = memory<u32>(esi + 4);
    { const u32 result = u32(ebp); zero = result == 0; }
    ebx = esi;
    if (zero) goto at6F7CF8;
at6F7C40:
    edx = memory<u32>(ebp + 8);
    ecx = memory<u32>(ebx + 8);
    enter(c, entry - 0x10, arg1, game::exe::fn::other::BSP_CommandRegistry_CollectMatching + 0x2A);
    if (eax == 0xFFFFFFFFu) ebx = ebp;
    ebp = memory<u32>(ebp + 4);
    if (ebp != 0) goto at6F7C40;
    if (ebx == esi) goto at6F7CF8;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at6F7C6D;
    ecx = memory<u32>(ebx + 4);
    memory<u32>(eax + 4) = ecx;
    goto at6F7C73;
at6F7C6D:
    edx = memory<u32>(ebx + 4);
    memory<u32>(edi + 4) = edx;
at6F7C73:
    eax = memory<u32>(ebx + 4);
    if (eax == 0) goto at6F7C80;
    ecx = memory<u32>(ebx);
    memory<u32>(eax) = ecx;
    goto at6F7C85;
at6F7C80:
    edx = memory<u32>(ebx);
    memory<u32>(edi + 8) = edx;
at6F7C85:
    memory<u32>(edi) += 0xFFFFFFFFu;
    memory<u32>(ebx) = esi;
    eax = memory<u32>(esi + 4);
    memory<u32>(ebx + 4) = eax;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at6F7C99;
    memory<u32>(eax) = ebx;
at6F7C99:
    memory<u32>(esi + 4) = ebx;
    if (memory<u32>(ebx + 4) != 0) goto at6F7CA5;
    memory<u32>(edi + 8) = ebx;
at6F7CA5:
    memory<u32>(edi) += 1;
    eax = memory<u32>(esi);
    if (eax == 0) goto at6F7CB6;
    ecx = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = ecx;
    goto at6F7CBC;
at6F7CB6:
    edx = memory<u32>(esi + 4);
    memory<u32>(edi + 4) = edx;
at6F7CBC:
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at6F7CC9;
    ecx = memory<u32>(esi);
    memory<u32>(eax) = ecx;
    goto at6F7CCE;
at6F7CC9:
    edx = memory<u32>(esi);
    memory<u32>(edi + 8) = edx;
at6F7CCE:
    memory<u32>(edi) += 0xFFFFFFFFu;
    eax = memory<u32>(edi + 8);
    memory<u32>(esi) = eax;
    if (memory<u32>(edi) == 0) goto at6F7CE3;
    ecx = memory<u32>(edi + 8);
    memory<u32>(ecx + 4) = esi;
    goto at6F7CE6;
at6F7CE3:
    memory<u32>(edi + 4) = esi;
at6F7CE6:
    memory<u32>(edi + 8) = esi;
    memory<u32>(esi + 4) = 0;
    memory<u32>(edi) += 1;
    esi = memory<u32>(ebx + 4);
    goto at6F7CFB;
at6F7CF8:
    esi = memory<u32>(esi + 4);
at6F7CFB:
    if (esi != memory<u32>(edi + 8)) goto at6F7C32;
    ebp = word10;
    ebx = wordC;
at6F7D06:
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_CommandRegistry_CollectMatching), "auto_mission", "CommandRegistry_CollectMatching", enter_6F7C20},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_006F7C20 = &::game::xmission6f7c20b::enter_6F7C20; extern "C" void k3_006F7C20(x32::Cpu& c) { k3a_006F7C20(c); }   // K3 direct target (batch 6: adapter of this module)
