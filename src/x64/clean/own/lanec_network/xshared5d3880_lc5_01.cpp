// xshared5d3880_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared5d3880_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared5d3880_lc5 {
namespace {
// 5DF1A0
// to be polished: plain form, because: plain form asked for
void enter_5DF1A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word148 = memory<u32>(entry - 0x148);
    u32 &word150 = memory<u32>(entry - 0x150), &word154 = memory<u32>(entry - 0x154), &word15C = memory<u32>(entry - 0x15C), &word160 = memory<u32>(entry - 0x160);
    u32 &word164 = memory<u32>(entry - 0x164), &word168 = memory<u32>(entry - 0x168), &word16C = memory<u32>(entry - 0x16C), &word170 = memory<u32>(entry - 0x170);
    u32 &word174 = memory<u32>(entry - 0x174), &word178 = memory<u32>(entry - 0x178), &word17C = memory<u32>(entry - 0x17C), &word180 = memory<u32>(entry - 0x180);
    word4 = 0xFFFFFFFFu;
    word8 = 0xC74A11u;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word160 = ebp;
    ebp = ecx;
    { const u32 left = memory<u32>(ebp + 8), right = 2, result = u32(left - right); carry = left < right; }
    word15C = ebp;
    if (carry) goto at5DF3BA;
    word164 = ebx;
    word168 = esi;
    word16C = edi;
    ecx = entry - 0x158;
    enter(c, entry - 0x16C, 0x4C3020u, 0x5DF1D8u);  // PooledStringList_AllocateSentinel
    ebx = 0;
    word154 = eax;
    word150 = ebx;
    word170 = 0x4D2640u;
    word174 = 0x4C8B30u;
    word178 = 0x1Au;
    word17C = 0xCu;
    eax = entry - 0x144;
    word180 = eax;
    word4 = ebx;
    enter(c, entry - 0x180, 0xBF7CD1u, 0x5DF201u);
    { const u32 left = memory<u32>(ebp + 8), right = ebx, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    if (zero) goto at5DF2FD;
at5DF212:
    eax = memory<u32>(ebp + 4);
    esi = memory<u32>(eax);
    if (esi != eax) goto at5DF220;
    enter(c, entry - 0x16C, 0xBF6713u, 0x5DF220u);  // LIBCRT_unmatched_00bf6713
at5DF220:
    ebp = memory<u32>(ebp + 4);
    ecx = word154;
    edi = memory<u32>(ebp);
    esi = memory<u32>(esi);
    ebp = memory<u32>(ecx);
    edx = entry - 0x158;
    if (edx == word15C) goto at5DF249;
    word170 = 1;
    ecx = edx;
    enter(c, entry - 0x170, 0x4CE780u, 0x5DF241u);  // NativeAliasList_GrowCount
    eax = word15C;
    memory<u32>(eax + 8) += 0xFFFFFFFFu;
at5DF249:
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = esi;
    eax = memory<u32>(esi + 4);
    memory<u32>(eax) = ebp;
    eax = memory<u32>(ebp + 4);
    memory<u32>(eax) = edi;
    ecx = memory<u32>(esi + 4);
    eax = memory<u32>(ebp + 4);
    memory<u32>(ebp + 4) = ecx;
    edx = memory<u32>(edi + 4);
    memory<u32>(esi + 4) = edx;
    memory<u32>(edi + 4) = eax;
    edi = 0;
    { const u32 result = u32(ebx); carry = false; zero = result == 0; }
    if (carry || zero) goto at5DF2C2;
    esi = entry - 0x13C;
at5DF274:
    if (memory<u32>(esi) == 0) goto at5DF2AA;
    eax = entry - 0x158;
    word170 = eax;
    ecx = esi - 8;
    enter(c, entry - 0x170, 0x5DEE40u, 0x5DF286u);
    eax = memory<u32>(esi - 4);
    ecx = word154;
    edx = word150;
    memory<u32>(esi - 4) = ecx;
    word154 = eax;
    eax = memory<u32>(esi);
    memory<u32>(esi) = edx;
    edi += 1;
    esi += 0xCu;
    { const u32 left = edi, right = ebx, result = u32(left - right); carry = left < right; }
    word150 = eax;
    if (carry) goto at5DF274;
at5DF2AA:
    if (edi != 0x19u) goto at5DF2C2;
    eax = entry - 0x158;
    word170 = eax;
    ecx = entry - 0x24;
    enter(c, entry - 0x170, 0x5DEE40u, 0x5DF2C0u);
    goto at5DF2ED;
at5DF2C2:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    edx = word154;
    eax = edi + edi * 2;
    ecx = memory<u32>(entry + eax * 4 - 0x140);
    eax = entry + eax * 4 - 0x144;
    memory<u32>(eax + 4) = edx;
    edx = word150;
    word154 = ecx;
    ecx = memory<u32>(eax + 8);
    memory<u32>(eax + 8) = edx;
    word150 = ecx;
    if (!zero) goto at5DF2ED;
    ebx += 1;
at5DF2ED:
    eax = word15C;
    { const u32 left = memory<u32>(eax + 8), right = 0, result = u32(left - right); zero = result == 0; }
    ebp = eax;
    if (!zero) goto at5DF212;
at5DF2FD:
    if (ebx <= 1) goto at5DF323;
    esi = entry - 0x138;
    edi = ebx - 1;
at5DF310:
    ecx = esi - 0xC;
    word170 = ecx;
    ecx = esi;
    enter(c, entry - 0x170, 0x5DEE40u, 0x5DF31Bu);
    esi += 0xCu;
    edi -= 1;
    if (edi != 0) goto at5DF310;
at5DF323:
    eax = memory<u32>(ebp + 4);
    edx = memory<u32>(eax);
    ebx = ebx + ebx * 2;
    ebx = entry + ebx * 4 - 0x150;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    word148 = edx;
    if (zero) goto at5DF37B;
    eax = memory<u32>(ebx + 8);
    { const u32 result = u32(eax); zero = result == 0; }
    word15C = eax;
    if (zero) goto at5DF37B;
    esi = memory<u32>(ebx + 4);
    edi = memory<u32>(esi);
    word170 = eax;
    ecx = ebp;
    enter(c, entry - 0x170, 0x4CE780u, 0x5DF34Fu);  // NativeAliasList_GrowCount
    eax = word15C;
    memory<u32>(ebx + 8) -= eax;
    eax = memory<u32>(edi + 4);
    memory<u32>(eax) = esi;
    ecx = memory<u32>(esi + 4);
    eax = word148;
    memory<u32>(ecx) = eax;
    ecx = memory<u32>(eax + 4);
    memory<u32>(ecx) = edi;
    ecx = memory<u32>(eax + 4);
    edx = memory<u32>(esi + 4);
    memory<u32>(eax + 4) = edx;
    eax = memory<u32>(edi + 4);
    memory<u32>(esi + 4) = eax;
    memory<u32>(edi + 4) = ecx;
at5DF37B:
    word170 = 0x4D2640u;
    word174 = 0x1Au;
    word178 = 0xCu;
    ecx = entry - 0x144;
    word17C = ecx;
    part<u8>(word4, 0) = u8(0);
    enter(c, entry - 0x17C, 0xBF7C6Eu, 0x5DF396u);
    ecx = entry - 0x158;
    word4 = 0xFFFFFFFFu;
    enter(c, entry - 0x16C, 0x4D05E0u, 0x5DF3AAu);  // PooledStringList_ClearStorage
    edx = word154;
    word170 = edx;
    enter(c, entry - 0x170, 0xBF65ACu, 0x5DF3B4u);  // _free
    edi = word16C;
    esi = word168;
    ebx = word164;
at5DF3BA:
    ecx = wordC;
    ebp = word160;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x5DF1A0, "lanec_network", "STL_List_Sort", enter_5DF1A0},
};
const bool installed = install(rows);
}  // namespace
}
