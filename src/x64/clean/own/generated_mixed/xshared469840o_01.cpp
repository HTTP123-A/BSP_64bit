// xshared469840o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared469840o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared469840o {
namespace {
// 469840
// to be polished: plain form, because: plain form asked for
void enter_469840(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false, less = false;
    const u32 entry = c.esp;
    u32 &arg3 = memory<u32>(entry + 0xC), &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4);
    u32 &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14);
    u32 &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24);
    u32 &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C), &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_NativeString_Substring;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word1C = ebx;
    ebx = 0;
    word18 = ebx;
    word20 = esi;
    word14 = ebx;
    word10 = ebx;
    eax = arg2;
    { const u32 left = eax, right = ebx, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    esi = arg3;
    word4 = 1;
    if (!less) goto at469882;
    esi += eax;
    eax = 0;
    goto at46988A;
at469882:
    edx = memory<u32>(ecx);
    if (eax <= edx) goto at46988A;
    eax = edx;
at46988A:
    edx = memory<u32>(ecx + 4);
    if (edx == ebx) goto at469920;
    ecx = memory<u32>(ecx);
    if (ecx == ebx) goto at469920;
    if (eax >= ecx) goto at469920;
    word24 = ebp;
    word28 = edi;
    edi = eax + esi;
    if (edi <= ecx) goto at4698B0;
    ecx -= eax;
    esi = ecx;
at4698B0:
    word2C = 1;
    word30 = esi;
    ecx = entry - 0x14;
    edi = edx + eax;
    enter(c, entry - 0x30, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_Substring + 0x7F);  // NativeString_Resize
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word10;
    if (zero) goto at4698D2;
    word2C = esi;
    word30 = edi;
    word34 = ebp;
    enter(c, entry - 0x34, game::exe::fn::other::strncpy, game::exe::fn::other::BSP_NativeString_Substring + 0x8F);  // _strncpy
at4698D2:
    esi = arg1;
    eax = entry - 0x14;
    word2C = eax;
    ecx = esi;
    enter(c, entry - 0x2C, game::exe::fn::other::BSP_NativeString_CopyConstruct, game::exe::fn::other::BSP_NativeString_Substring + 0xA2);  // NativeString_CopyConstruct
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    word18 = 1;
    part<u8>(word4, 0) = u8(u8(ebx));
    if (zero) goto at469909;
    ecx = word14;
    word2C = 1;
    ecx += 1;
    word30 = ecx;
    word34 = ebp;
    enter(c, entry - 0x34, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_Substring + 0xC2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x34, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NativeString_Substring + 0xC9);  // SizedStoragePool_ReturnBlock
at469909:
    edi = word28;
    ebp = word24;
    eax = esi;
    esi = word20;
    ebx = word1C;
    ecx = wordC;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
at469920:
    esi = arg1;
    edx = entry - 0x14;
    { const u32 left = esi, right = edx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    if (zero) goto at46993B;
    word24 = 1;
    word28 = ebx;
    ecx = esi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_Substring + 0xFB);  // NativeString_Resize
at46993B:
    ecx = wordC;
    eax = esi;
    esi = word20;
    ebx = word1C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0x10; return;
}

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
    {s32(game::exe::fn::other::BSP_NativeString_Substring), "auto_mixed", "NativeString_Substring", enter_469840},
    {s32(game::exe::fn::other::BSP_EnumSymbol_Bucket), "auto_mixed", "EnumSymbol_Bucket", enter_4895B0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00469840 = &::game::xshared469840o::enter_469840; extern "C" void k3_00469840(x32::Cpu& c) { k3a_00469840(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004895B0 = &::game::xshared469840o::enter_4895B0; extern "C" void k3_004895B0(x32::Cpu& c) { k3a_004895B0(c); }   // K3 direct target (batch 6: adapter of this module)
