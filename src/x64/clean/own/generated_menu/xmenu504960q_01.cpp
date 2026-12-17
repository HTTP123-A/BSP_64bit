// xmenu504960q_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu504960q_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu504960q {
namespace {
// 504960
// to be polished: plain form, because: plain form asked for
void enter_504960(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    word4 = ebp;
    ebp = arg1;
    word8 = esi;
    esi = ecx;
    if (s32(ebp) <= s32(memory<u32>(esi + 8))) goto at504973;
    wordC = ebp;
    enter(c, entry - 0xC, game::exe::fn::other::TMPL_RefPtrArray_Reserve_005017a0, game::exe::fn::other::TMPL_RefPtrArray_Resize_00504960 + 0x13);  // TMPL_RefPtrArray_Reserve_005017a0
at504973:
    eax = memory<u32>(esi + 4);
    if (s32(eax) >= s32(ebp)) goto at504996;
    ebx = ebx;
at504980:
    ecx = memory<u32>(esi);
    ecx = ecx + eax * 4;
    if (ecx == 0) goto at50498F;
    memory<u32>(ecx) = 0;
at50498F:
    eax += 1;
    if (s32(eax) < s32(ebp)) goto at504980;
at504996:
    if (s32(ebp) >= s32(memory<u32>(esi + 4))) goto at5049D6;
    wordC = ebx;
    word10 = edi;
    ecx = ecx;
at5049A0:
    memory<u32>(esi + 4) += 0xFFFFFFFFu;
    eax = memory<u32>(esi + 4);
    edx = memory<u32>(esi);
    edi = memory<u32>(edx + eax * 4);
    { const u32 result = u32(edi); zero = result == 0; }
    ebx = edx + eax * 4;
    if (zero) goto at5049CF;
    eax = edi + 4;
    word14 = eax;
    enter(c, entry - 0x14, memory<u32>(game::exe::var::imports::interlockedDecrement), game::exe::fn::other::TMPL_RefPtrArray_Resize_00504960 + 0x5D);
    if (eax != 0) goto at5049C9;
    edx = memory<u32>(edi);
    eax = memory<u32>(edx);
    ecx = edi;
    enter(c, entry - 0x10, eax, game::exe::fn::other::TMPL_RefPtrArray_Resize_00504960 + 0x69);
at5049C9:
    memory<u32>(ebx) = 0;
at5049CF:
    if (s32(ebp) < s32(memory<u32>(esi + 4))) goto at5049A0;
    edi = word10;
    ebx = wordC;
at5049D6:
    memory<u32>(esi + 4) = ebp;
    esi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::TMPL_RefPtrArray_Resize_00504960), "auto_menu", "TMPL_RefPtrArray_Resize", enter_504960},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00504960 = &::game::xmenu504960q::enter_504960; extern "C" void k3_00504960(x32::Cpu& c) { k3a_00504960(c); }   // K3 direct target (batch 6: adapter of this module)
