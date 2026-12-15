// xnetworka607e2_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetworka607e2_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetworka607e2_lc5 {
namespace {
// A62D10
// to be polished: plain form, because: plain form asked for
void enter_A62D10(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word11C = memory<u32>(entry - 0x11C);
    u32 &word120 = memory<u32>(entry - 0x120), &word124 = memory<u32>(entry - 0x124), &word128 = memory<u32>(entry - 0x128), &word12C = memory<u32>(entry - 0x12C);
    u32 &word130 = memory<u32>(entry - 0x130), &word134 = memory<u32>(entry - 0x134), &word138 = memory<u32>(entry - 0x138), &word13C = memory<u32>(entry - 0x13C);
    u32 &word140 = memory<u32>(entry - 0x140), &word144 = memory<u32>(entry - 0x144);
    word4 = ebp;
    ebp = (entry - 4);
    word12C = ebx;
    word130 = esi;
    esi = eax;
    word134 = edi;
    eax = entry - 0xC;
    word138 = eax;
    edx = 1;
    ecx = esi;
    enter(c, entry - 0x138, 0xA6A4E0u, 0xA62D2Eu);
    ecx = entry - 0x10;
    word138 = ecx;
    edx = 2;
    ecx = esi;
    ebx = eax;
    enter(c, entry - 0x138, 0xA6A4E0u, 0xA62D40u);
    edi = wordC;
    word138 = 1;
    edx = 3;
    ecx = esi;
    word8 = eax;
    enter(c, entry - 0x138, 0xA6A6C0u, 0xA62D54u);  // luaL_optinteger
    if (s32(eax) >= 0) goto atA62D5C;
    eax = eax + edi + 1;
atA62D5C:
    edi = eax - 1;
    { const u32 result = u32(edi); less = s32(result) < 0; }
    eax = wordC;
    if (!less) goto atA62D6A;
    edi = 0;
    goto atA62D70;
atA62D6A:
    if (edi <= eax) goto atA62D70;
    edi = eax;
atA62D70:
    if (arg1 == 0) goto atA62DE5;
    edx = 4;
    ecx = esi;
    enter(c, entry - 0x134, 0xA677E0u, 0xA62D82u);
    if (eax != 0) goto atA62D9B;
    edx = word8;
    word138 = 0xD57534u;  // "^$*+?.([%-"
    word13C = edx;
    enter(c, entry - 0x13C, 0xBFF1D0u, 0xA62D94u);  // _strpbrk
    if (eax != 0) goto atA62DE2;
atA62D9B:
    eax = word10;
    ecx = word8;
    edx = wordC;
    word138 = eax;
    word13C = ecx;
    edx -= edi;
    word140 = edx;
    edi += ebx;
    word144 = edi;
    enter(c, entry - 0x144, 0xA62AE0u, 0xA62DB1u);  // lmemfind
    if (eax == 0) goto atA62E4C;
    edi = eax;
    edi -= ebx;
    edx = edi + 1;
    ecx = esi;
    enter(c, entry - 0x134, 0xA679F0u, 0xA62DC7u);
    eax = word10;
    edx = edi + eax;
    ecx = esi;
    enter(c, entry - 0x134, 0xA679F0u, 0xA62DD4u);
    edi = word134;
    esi = word130;
    eax = 2;
    ebx = word12C;
    ebp = word4;
    c.esp = entry + 8; return;
atA62DE2:
    eax = wordC;
atA62DE5:
    ecx = word8;
    if (memory<u8>(ecx) != 0x5Eu) goto atA62DFA;
    ecx = 1;
    word8 += ecx;
    word14 = ecx;
    goto atA62E01;
atA62DFA:
    word14 = 0;
atA62E01:
    edi += ebx;
    eax += ebx;
    word120 = esi;
    word128 = ebx;
    word124 = eax;
atA62E17:
    edx = word8;
    word138 = edx;
    edx = edi;
    ecx = entry - 0x128;
    word11C = 0;
    enter(c, entry - 0x138, 0xA627F0u, 0xA62E32u);  // match
    { const u32 result = u32(eax); zero = result == 0; }
    word18 = eax;
    if (!zero) goto atA62E61;
    eax = edi;
    edi += 1;
    if (eax >= word124) goto atA62E4C;
    if (word14 == 0) goto atA62E17;
atA62E4C:
    ecx = esi;
    enter(c, entry - 0x134, 0xA679C0u, 0xA62E53u);
    edi = word134;
    esi = word130;
    eax = 1;
    ebx = word12C;
    ebp = word4;
    c.esp = entry + 8; return;
atA62E61:
    if (arg1 == 0) goto atA62E9C;
    edx = edi;
    edx -= ebx;
    edx += 1;
    ecx = esi;
    enter(c, entry - 0x134, 0xA679F0u, 0xA62E75u);
    edx = word18;
    edx -= ebx;
    ecx = esi;
    enter(c, entry - 0x134, 0xA679F0u, 0xA62E81u);
    word138 = 0;
    word13C = 0;
    esi = entry - 0x128;
    enter(c, entry - 0x13C, 0xA62C50u, 0xA62E90u);  // push_captures
    edi = word134;
    esi = word130;
    eax += 2;
    ebx = word12C;
    ebp = word4;
    c.esp = entry + 8; return;
atA62E9C:
    word138 = eax;
    word13C = edi;
    esi = entry - 0x128;
    enter(c, entry - 0x13C, 0xA62C50u, 0xA62EA9u);  // push_captures
    edi = word134;
    esi = word130;
    ebx = word12C;
    ebp = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {0xA62D10, "lanec_shared", "str_find_aux", enter_A62D10},
};
const bool installed = install(rows);
}  // namespace
}
