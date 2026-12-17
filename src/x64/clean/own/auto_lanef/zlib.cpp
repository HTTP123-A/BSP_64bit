// own/auto_lanef/zlib.cpp - lane F 17.12: exe functions that had NO row (the translated exe code ran), in their plain form (autocpp/plain.py,
// written from the machine code). Step 1 of removing the guest layer; readable rewrites come later. One row per function, module lanef_plain;
// a row is switched on by its own line ADDR:lanef_plain=1 in replace.ini only after the fault-sim judge rated it equal.
#include "own/auto/plain_support.h"

namespace game::lanef_plain_zlib {
namespace {
using x32::Cpu;
// BCBB40 longest_match_fast
void enter_BCBB40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    ecx = memory<u32>(esi + 0x30);
    eax = memory<u32>(esi + 0x64);
    word4 = ebp;
    ebp = arg1;
    setLow(edx, memory<u8>(ecx + ebp));
    eax += ecx;
    ecx += ebp;
    { const u8 left = u8(edx), right = memory<u8>(eax), result = u8(left - right); zero = result == 0; }
    word8 = edi;
    edi = eax + 0x102;
    if (!zero) goto atBCBBFC;
    setLow(edx, memory<u8>(ecx + 1));
    if (u8(edx) != memory<u8>(eax + 1)) goto atBCBBFC;
    eax += 2;
    ecx += 2;
atBCBB73:
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    ecx += 1;
    if (u8(edx) != memory<u8>(ecx)) goto atBCBBDF;
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    ecx += 1;
    if (u8(edx) != memory<u8>(ecx)) goto atBCBBDF;
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    ecx += 1;
    if (u8(edx) != memory<u8>(ecx)) goto atBCBBDF;
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    ecx += 1;
    if (u8(edx) != memory<u8>(ecx)) goto atBCBBDF;
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    ecx += 1;
    if (u8(edx) != memory<u8>(ecx)) goto atBCBBDF;
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    ecx += 1;
    if (u8(edx) != memory<u8>(ecx)) goto atBCBBDF;
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    ecx += 1;
    if (u8(edx) != memory<u8>(ecx)) goto atBCBBDF;
    setLow(edx, memory<u8>(eax + 1));
    eax += 1;
    ecx += 1;
    if (u8(edx) != memory<u8>(ecx)) goto atBCBBDF;
    if (eax < edi) goto atBCBB73;
atBCBBDF:
    eax -= edi;
    eax += 0x102u;
    if (s32(eax) < 3) goto atBCBBFC;
    ecx = memory<u32>(esi + 0x6C);
    { const u32 left = eax, right = ecx, result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esi + 0x68) = ebp;
    if (carry || zero) goto atBCBC01;
    edi = word8;
    eax = ecx;
    ebp = word4;
    c.esp = entry + 8; return;
atBCBBFC:
    eax = 2;
atBCBC01:
    edi = word8;
    ebp = word4;
    c.esp = entry + 8; return;
}

// BCEE90 set_data_type
void enter_BCEE90(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    edx = memory<u16>(ecx + 0xA0);
    eax = memory<u16>(ecx + 0xA4);
    eax += edx;
    edx = memory<u16>(ecx + 0x9C);
    eax += edx;
    edx = memory<u16>(ecx + 0x98);
    eax += edx;
    edx = memory<u16>(ecx + 0x94);
    eax += edx;
    edx = memory<u16>(ecx + 0x90);
    eax += edx;
    edx = memory<u16>(ecx + 0x8C);
    word4 = ebx;
    word8 = esi;
    esi = 0;
    wordC = edi;
    eax += edx;
    edx = ecx + 0xA8;
    edi = 0x79u;
    ecx = ecx;
atBCEEE0:
    ebx = memory<u16>(edx);
    esi += ebx;
    edx += 4;
    edi -= 1;
    if (edi != 0) goto atBCEEE0;
    edx = ecx + 0x28C;
    edi = 0x80u;
atBCEEF8:
    ebx = memory<u16>(edx);
    eax += ebx;
    edx += 4;
    edi -= 1;
    if (edi != 0) goto atBCEEF8;
    esi = esi >> 2;
    { const u32 left = eax, right = esi, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = wordC;
    setLow(eax, (carry || zero) ? 1 : 0);
    esi = word8;
    memory<u8>(ecx + 0x1C) = u8(u8(eax));
    ebx = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x00BCBB40, "lanef_plain", "longest_match_fast", enter_BCBB40},
    {0x00BCEE90, "lanef_plain", "set_data_type", enter_BCEE90},
};
const bool installed = install(rows);
}  // namespace
}  // namespace game::lanef_plain_zlib
