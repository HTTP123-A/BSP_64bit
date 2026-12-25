// xshared469840o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared469840o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared469840o {
namespace {
// 4895B0
// to be polished: plain form, because: plain form asked for
void enter_4895B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    eax = arg1;
    word4 = ebx;
    word8 = ebp;
    ebp = memory<u32>(eax + 4);
    wordC = esi;
    esi = memory<u32>(eax);
    word10 = edi;
    edi = esi;
    edi |= 0x20u;
    edi = edi >> 5;
    if (ebp != 0) goto at4895CE;
    ebp = game::exe::var::data::data_E186ED;
at4895CE:
    { const u32 left = esi, right = edi, result = u32(left - right); carry = left < right; }
    ebx = esi;
    if (carry) goto at4895FD;
at4895D4:
    eax = u32(s32(s8(memory<u8>(ebp))));
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::other::fn_BF924E, game::exe::fn::other::BSP_EnumSymbol_Bucket + 0x2E);
    eax = u8(eax);
    ecx = esi;
    ecx = ecx << 5;
    edx = esi;
    eax += ecx;
    edx = edx >> 2;
    eax += edx;
    ebx -= edi;
    esi ^= eax;
    ebp += 1;
    if (ebx >= edi) goto at4895D4;
at4895FD:
    edi = word10;
    eax = esi;
    esi = wordC;
    ebp = word8;
    eax &= 0x3Fu;
    ebx = word4;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_EnumSymbol_Bucket), "auto_mixed", "EnumSymbol_Bucket", enter_4895B0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004895B0 = &::game::xshared469840o::enter_4895B0; extern "C" void k3_004895B0(x32::Cpu& c) { k3a_004895B0(c); }   // K3 direct target (batch 6: adapter of this module)
