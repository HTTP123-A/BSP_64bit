// xeffects53dce0b_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xeffects53dce0b_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xeffects53dce0b {
namespace {
// 54AED0
// to be polished: plain form, because: plain form asked for
void enter_54AED0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool carry = false, zero = false;
    const u32 entry = c.esp;
    u32 &arg4 = memory<u32>(entry + 0x10), &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28);
    eax = arg4;
    word4 = ebx;
    word8 = ebp;
    wordC = esi;
    esi = ecx;
    setLow(ecx, memory<u8>(eax));
    eax = memory<u32>(esi + 4);
    { const u32 result = u32(eax); zero = result == 0; }
    part<u8>(arg4, 0) = u8(u8(ecx));
    if (!zero) goto at54AEEA;
    ebp = 0;
    goto at54AEEF;
at54AEEA:
    ebp = memory<u32>(esi + 0xC);
    ebp -= eax;
at54AEEF:
    ebx = arg3;
    if (ebx == 0) goto at54B06D;
    if (eax != 0) goto at54AF03;
    ecx = 0;
    goto at54AF08;
at54AF03:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
at54AF08:
    edx |= 0xFFFFFFFFu;
    edx -= ecx;
    if (edx >= ebx) goto at54AF16;
    enter(c, entry - 0xC, game::exe::fn::menu::fn_54AD60, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x46);
at54AF16:
    if (eax != 0) goto at54AF1E;
    ecx = 0;
    goto at54AF23;
at54AF1E:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
at54AF23:
    ecx += ebx;
    { const u32 left = ebp, right = ecx, result = u32(left - right); carry = left < right; }
    word10 = edi;
    if (!carry) goto at54AFEA;
    ecx = ebp;
    ecx = ecx >> 1;
    edx |= 0xFFFFFFFFu;
    edx -= ecx;
    if (edx >= ebp) goto at54AF3F;
    ebp = 0;
    goto at54AF41;
at54AF3F:
    ebp += ecx;
at54AF41:
    if (eax != 0) goto at54AF49;
    ecx = 0;
    goto at54AF4E;
at54AF49:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
at54AF4E:
    ecx += ebx;
    if (ebp >= ecx) goto at54AF64;
    if (eax != 0) goto at54AF5C;
    ecx = 0;
    goto at54AF61;
at54AF5C:
    ecx = memory<u32>(esi + 8);
    ecx -= eax;
at54AF61:
    ebp = ecx + ebx;
at54AF64:
    word14 = ebp;
    ecx = esi;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_LegacySboString_AllocateBytes, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x9C);  // LegacySboString_AllocateBytes
    ecx = memory<u32>(esi + 4);
    edi = eax;
    eax = arg2;
    { const u32 left = eax, right = ecx, result = u32(left - right); eax = result; zero = result == 0; }
    edx = eax + edi;
    arg3 = edx;
    if (zero) goto at54AF8C;
    word14 = eax;
    word18 = ecx;
    word1C = eax;
    word20 = edi;
    enter(c, entry - 0x20, game::exe::fn::other::memmove_s, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0xB9);  // _memmove_s
at54AF8C:
    ecx = arg3;
    eax = entry + 0x10;
    word14 = eax;
    word18 = ebx;
    word1C = ecx;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::menu::fn_54ACA0, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0xCE);
    ecx = memory<u32>(esi + 8);
    edx = arg2;
    ecx -= edx;
    if (ecx == 0) goto at54AFB5;
    word14 = ecx;
    word18 = edx;
    word1C = ecx;
    word20 = eax;
    enter(c, entry - 0x20, game::exe::fn::other::memmove_s, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0xE2);  // _memmove_s
at54AFB5:
    ecx = memory<u32>(esi + 4);
    if (ecx != 0) goto at54AFC0;
    eax = 0;
    goto at54AFC5;
at54AFC0:
    eax = memory<u32>(esi + 8);
    eax -= ecx;
at54AFC5:
    ebx += eax;
    if (ecx == 0) goto at54AFD4;
    word14 = ecx;
    enter(c, entry - 0x14, game::exe::fn::ship::deleteSlot, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x101);  // _free
at54AFD4:
    edx = edi + ebp;
    eax = edi + ebx;
    memory<u32>(esi + 4) = edi;
    edi = word10;
    memory<u32>(esi + 0xC) = edx;
    memory<u32>(esi + 8) = eax;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x14; return;
at54AFEA:
    ebp = memory<u32>(esi + 8);
    edi = arg2;
    ecx = ebp;
    ecx -= edi;
    { const u32 left = ecx, right = ebx, result = u32(left - right); carry = left < right; }
    ecx = esi;
    if (!carry) goto at54B03B;
    edx = edi + ebx;
    word14 = edx;
    word18 = ebp;
    word1C = edi;
    enter(c, entry - 0x1C, game::exe::fn::menu::fn_54AB90, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x136);
    eax = memory<u32>(esi + 8);
    edx = edi;
    ecx = entry + 0x10;
    word14 = ecx;
    edx -= eax;
    edx += ebx;
    word18 = edx;
    word1C = eax;
    ecx = esi;
    enter(c, entry - 0x1C, game::exe::fn::menu::fn_54ACA0, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x14D);
    memory<u32>(esi + 8) += ebx;
    esi = memory<u32>(esi + 8);
    eax = entry + 0x10;
    word14 = eax;
    esi -= ebx;
    word18 = esi;
    word1C = edi;
    enter(c, entry - 0x1C, game::exe::fn::menu::fn_54A570, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x161);
    edi = word10;
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x14; return;
at54B03B:
    word14 = ebp;
    eax = ebp;
    eax -= ebx;
    word18 = ebp;
    word1C = eax;
    arg3 = eax;
    enter(c, entry - 0x1C, game::exe::fn::menu::fn_54AB90, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x17B);
    ecx = arg3;
    word14 = ebp;
    word18 = ecx;
    word1C = edi;
    memory<u32>(esi + 8) = eax;
    enter(c, entry - 0x1C, game::exe::fn::menu::fn_54A590, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x18A);
    edx = entry + 0x10;
    word20 = edx;
    eax = edi + ebx;
    word24 = eax;
    word28 = edi;
    enter(c, entry - 0x28, game::exe::fn::menu::fn_54A570, game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0 + 0x199);
    edi = word10;
at54B06D:
    esi = wordC;
    ebp = word8;
    ebx = word4;
    c.esp = entry + 0x14; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::TMPL_ByteVector_InsertN_0054aed0), "auto_effects", "TMPL_ByteVector_InsertN", enter_54AED0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0054AED0 = &::game::xeffects53dce0b::enter_54AED0; extern "C" void k3_0054AED0(x32::Cpu& c) { k3a_0054AED0(c); }   // K3 direct target (batch 6: adapter of this module)
