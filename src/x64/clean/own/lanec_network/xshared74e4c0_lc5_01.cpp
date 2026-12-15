// xshared74e4c0_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared74e4c0_lc5_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared74e4c0_lc5 {
namespace {
// 751BD0
// to be polished: plain form, because: plain form asked for
void enter_751BD0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, negative = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34);
    word20 = ebx;
    word24 = ebp;
    word28 = esi;
    word2C = edi;
    edi = ecx;
    ecx = memory<u32>(0xE188A8u);
    { const u32 left = memory<u32>(ecx + 0x6A0), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    eax = ecx + 0x6A0;
    if (!carry && !zero) goto at751BF4;
    eax = ecx + 0x68C;
at751BF4:
    eax = memory<u32>(eax + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    word1C = eax;
    if (!zero) goto at751C07;
    word1C = 0xE1AED8u;
at751C07:
    eax = entry - 0x10;
    word30 = eax;
    enter(c, entry - 0x30, memory<u32>(0xCE226Cu), 0x751C12u);
    ecx = part<u16>(word10, 0);
    eax = edi + 0x1CE;
    ecx -= 0x7D8u;
    word14 = eax;
    memory<u8>(eax) = u8(0x20u);
    enter(c, entry - 0x2C, 0x750880u, 0x751C2Fu);  // Metrics_EncodeIdChar
    ecx = part<u16>(word10, 2);
    memory<u8>(edi + 0x1CF) = u8(u8(eax));
    enter(c, entry - 0x2C, 0x750880u, 0x751C3Fu);  // Metrics_EncodeIdChar
    ecx = part<u16>(wordC, 2);
    memory<u8>(edi + 0x1D0) = u8(u8(eax));
    enter(c, entry - 0x2C, 0x750880u, 0x751C4Fu);  // Metrics_EncodeIdChar
    ecx = part<u16>(word8, 0);
    memory<u8>(edi + 0x1D1) = u8(u8(eax));
    enter(c, entry - 0x2C, 0x750880u, 0x751C5Fu);  // Metrics_EncodeIdChar
    ecx = part<u16>(word8, 2);
    memory<u8>(edi + 0x1D2) = u8(u8(eax));
    enter(c, entry - 0x2C, 0x750880u, 0x751C6Fu);  // Metrics_EncodeIdChar
    ecx = part<u16>(word4, 0);
    memory<u8>(edi + 0x1D3) = u8(u8(eax));
    enter(c, entry - 0x2C, 0x750880u, 0x751C7Fu);  // Metrics_EncodeIdChar
    setWord(ebx, part<u16>(word4, 2));
    esi = u16(ebx);
    ecx = esi;
    { const u32 result = u32(ecx & 0x8000003Fu); ecx = result; negative = s32(result) < 0; }
    memory<u8>(edi + 0x1D4) = u8(u8(eax));
    if (!negative) goto at751C9C;
    --ecx;
    ecx |= 0xFFFFFFC0u;
    ++ecx;
at751C9C:
    enter(c, entry - 0x2C, 0x750880u, 0x751CA1u);  // Metrics_EncodeIdChar
    { const u16 left = u16(ebx), right = 0x40u, result = u16(left - right); carry = left < right; zero = result == 0; }
    memory<u8>(edi + 0x1D5) = u8(u8(eax));
    if (carry || zero) goto at751CC4;
    ecx = esi - 0x40;
    ecx &= 0x8000003Fu;
    if (s32(ecx) >= 0) goto at751CBD;
    --ecx;
    ecx |= 0xFFFFFFC0u;
    ++ecx;
at751CBD:
    enter(c, entry - 0x2C, 0x750880u, 0x751CC2u);  // Metrics_EncodeIdChar
    goto at751CC6;
at751CC4:
    setLow(eax, 0x30u);
at751CC6:
    memory<u8>(edi + 0x1D6) = u8(u8(eax));
    ecx = memory<u32>(0xE188A8u);
    { const u32 left = memory<u32>(ecx + 0x6A0), right = 0, result = u32(left - right); carry = left < right; zero = result == 0; }
    eax = ecx + 0x6A0;
    if (!carry && !zero) goto at751CE7;
    eax = ecx + 0x68C;
at751CE7:
    ecx = memory<u32>(eax);
    ebp = 0xFFFFFE32u;
    word18 = ecx;
    esi = edi + 0x1D7;
    ebx = 1;
    ebp -= edi;
at751D00:
    if (s32(ebx) >= s32(word18)) goto at751D26;
    eax = word1C;
    edx = u32(s32(s8(memory<u8>(ebx + eax))));
    eax = u32(s32(s8(memory<u8>(eax + ebx - 1))));
    ecx = edx + eax - 0x40;
    ecx &= 0x8000003Fu;
    if (s32(ecx) >= 0) goto at751D32;
    --ecx;
    ecx |= 0xFFFFFFC0u;
    ++ecx;
    goto at751D32;
at751D26:
    ecx = 0;
    enter(c, entry - 0x2C, 0xBD2FC0u, 0x751D2Du);  // RandomThreads_NextU32
    ecx = eax;
    ecx &= 0x3Fu;
at751D32:
    enter(c, entry - 0x2C, 0x750880u, 0x751D37u);  // Metrics_EncodeIdChar
    memory<u8>(esi) = u8(u8(eax));
    esi += 1;
    ecx = esi + ebp;
    ebx += 2;
    if (s32(ecx) < 23) goto at751D00;
    edx = word14;
    word30 = edx;
    word34 = 0xD012A8u;  // "Generated Session id %s"
    memory<u8>(edi + 0x1E5) = u8(0);
    enter(c, entry - 0x34, 0x4254B0u, 0x751D5Du);
    edi = word2C;
    esi = word28;
    ebp = word24;
    ebx = word20;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {0x751BD0, "lanec_network", "MetricsSystem_GenerateSessionId", enter_751BD0},
};
const bool installed = install(rows);
}  // namespace
}
