// xscene8f4c50b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscene8f4c50b_calls.h"
#include "../auto/plain_support.h"

namespace game::xscene8f4c50b {
namespace {
// 8F4C50
// to be polished: plain form, because: plain form asked for
void enter_8F4C50(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word10 = ebx;
    word14 = ebp;
    eax = ecx;
    word4 = eax;
    word18 = esi;
    eax += 8;
    word1C = edi;
    wordC = eax;
    word8 = 0x40u;
    ebp = 1;
at8F4C71:
    esi = memory<u32>(eax);
    if (esi == 0) goto at8F4D24;
    goto at8F4C80;
at8F4C80:
    ecx = memory<u32>(esi + 8);
    { const u32 result = u32(ecx); zero = result == 0; }
    ebx = memory<u32>(esi + 0xC);
    if (zero) goto at8F4C98;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax);
    word20 = ebp;
    enter(c, entry - 0x20, edx, 0x8F4C91u);
    memory<u32>(esi + 8) = 0;
at8F4C98:
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at8F4CB2;
    eax = memory<u32>(esi);
    word20 = ebp;
    eax += ebp;
    word24 = eax;
    word28 = ecx;
    enter(c, entry - 0x28, 0x419CC0u, 0x8F4CABu);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x28, 0xBD1510u, 0x8F4CB2u);  // SizedStoragePool_ReturnBlock
at8F4CB2:
    word20 = 0xE1754Cu;
    enter(c, entry - 0x20, memory<u32>(0xCE2218u), 0x8F4CBDu);
    memory<u32>(0xE17564u) += ebp;
    edi = memory<u32>(esi + 0x10);
    eax = memory<u32>(0xE17568u);
    ecx = memory<u32>(eax + edi * 4);
    esi -= ecx;
    eax = 0x66666667u;
    { const int64_t product = int64_t(s32(eax)) * s32(esi); eax = u32(product); edx = u32(product >> 32); }
    edx = u32(s32(edx) >> 3);
    eax = edx;
    eax = eax >> 31;
    eax += edx;
    edx = memory<u16>(ecx + 0x580);
    memory<u16>(ecx + edx * 2 + 0x500) = u16(u16(eax));
    memory<u16>(ecx + 0x580) = u16(memory<u16>(ecx + 0x580) + u16(ebp));
    if (edi >= memory<u32>(0xE17574u)) goto at8F4D05;
    memory<u32>(0xE17574u) = edi;
at8F4D05:
    memory<u32>(0xE17564u) -= ebp;
    word20 = 0xE1754Cu;
    enter(c, entry - 0x20, memory<u32>(0xCE2210u), 0x8F4D16u);
    { const u32 result = u32(ebx); zero = result == 0; }
    esi = ebx;
    if (!zero) goto at8F4C80;
    eax = wordC;
at8F4D24:
    memory<u32>(eax) = 0;
    eax += 4;
    { const u32 left = word8, right = ebp, result = u32(left - right); word8 = result; zero = result == 0; }
    wordC = eax;
    if (!zero) goto at8F4C71;
    eax = word4;
    edi = word1C;
    esi = word18;
    ebp = word14;
    memory<u32>(eax + 4) = 0;
    ebx = word10;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x8F4C50, "auto_scene", "PropertyLibraryMap_ClearOwnedBags", enter_8F4C50},
};
const bool installed = install(rows);
}  // namespace
}
