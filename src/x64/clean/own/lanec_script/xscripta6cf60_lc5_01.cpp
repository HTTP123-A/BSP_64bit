// xscripta6cf60_lc5_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xscripta6cf60_lc5_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xscripta6cf60_lc5 {
namespace {
// A6FBB0
// to be polished: plain form, because: plain form asked for
void enter_A6FBB0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false, less = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10);
    u32 &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20);
    u32 &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    word4 = ebp;
    ebp = (entry - 4);
    word18 = ebx;
    ebx = ecx;
    eax = memory<u32>(ebx + 0x10);
    { const u8 left = memory<u8>(eax + 0x15), right = 2, result = u8(left - right); zero = result == 0; }
    word1C = edi;
    edi = edx;
    word8 = edi;
    word14 = ebx;
    if (zero) goto atA6FC65;
    ecx = edi + 1;
    { const u32 left = ecx, right = 0x3FFFFFFFu, result = u32(left - right); carry = left < right; zero = result == 0; }
    word20 = esi;
    ecx = ebx;
    if (!carry && !zero) goto atA6FBF0;
    edx = edi * 4;
    word24 = edx;
    word28 = 0;
    edx = 0;
    enter(c, entry - 0x28, game::exe::fn::script::luaM_realloc, game::exe::fn::script::fn_A6FBB0 + 0x3E);  // luaM_realloc_
    goto atA6FBF5;
atA6FBF0:
    enter(c, entry - 0x20, game::exe::fn::script::luaM_toobig, game::exe::fn::script::fn_A6FBB0 + 0x45);  // luaM_toobig
atA6FBF5:
    { const u32 result = u32(edi); zero = result == 0; less = s32(result) < 0; }
    ebx = memory<u32>(ebx + 0x10);
    esi = eax;
    word10 = ebx;
    if (less || zero) goto atA6FC0C;
    ecx = edi;
    eax = 0;
    edi = esi;
    for (; ecx; --ecx) { memory<u32>(edi) = eax; edi += 4; }
    edi = word8;
atA6FC0C:
    ecx = 0;
    { const u32 left = memory<u32>(ebx + 8), right = ecx, result = u32(left - right); zero = result == 0; less = int64_t(s32(left)) - s32(right) < 0; }
    wordC = ecx;
    if (less || zero) goto atA6FC4B;
atA6FC16:
    eax = memory<u32>(ebx);
    eax = memory<u32>(eax + ecx * 4);
    if (eax == 0) goto atA6FC40;
    edi += 0xFFFFFFFFu;
atA6FC22:
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(eax);
    ecx &= edi;
    { const u32 result = u32(edx); zero = result == 0; }
    ebx = memory<u32>(esi + ecx * 4);
    memory<u32>(eax) = ebx;
    memory<u32>(esi + ecx * 4) = eax;
    eax = edx;
    if (!zero) goto atA6FC22;
    ebx = word10;
    ecx = wordC;
    edi = word8;
atA6FC40:
    ecx += 1;
    { const u32 left = ecx, right = memory<u32>(ebx + 8), result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    wordC = ecx;
    if (less) goto atA6FC16;
atA6FC4B:
    ecx = memory<u32>(ebx + 8);
    edx = memory<u32>(ebx);
    ecx += ecx;
    ecx += ecx;
    word24 = 0;
    word28 = ecx;
    ecx = word14;
    enter(c, entry - 0x28, game::exe::fn::script::luaM_realloc, game::exe::fn::script::fn_A6FBB0 + 0xAF);  // luaM_realloc_
    memory<u32>(ebx) = esi;
    memory<u32>(ebx + 8) = edi;
    esi = word20;
atA6FC65:
    edi = word1C;
    ebx = word18;
    ebp = word4;
    c.esp = entry + 4; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::script::fn_A6FBB0), "lanec_script", "sub_A6FBB0", enter_A6FBB0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00A6FBB0 = &::game::xscripta6cf60_lc5::enter_A6FBB0; extern "C" void k3_00A6FBB0(x32::Cpu& c) { k3a_00A6FBB0(c); }   // K3 direct target (batch 6: adapter of this module)
