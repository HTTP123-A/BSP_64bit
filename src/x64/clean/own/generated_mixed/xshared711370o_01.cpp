// xshared711370o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared711370o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared711370o {
namespace {
// 711370
// to be polished: plain form, because: plain form asked for
void enter_711370(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_NativeString_FromUnsigned;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    eax = arg1;
    word4C = ebx;
    word50 = ebp;
    word54 = esi;
    word58 = edi;
    esi = ecx;
    word5C = eax;
    ecx = entry - 0x40;
    ebx = 0;
    word60 = game::exe::var::rdata::rdata_CF393C;
    word64 = ecx;
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    enter(c, entry - 0x64, game::exe::fn::other::sprintf, game::exe::fn::other::BSP_NativeString_FromUnsigned + 0x39);  // _sprintf
    eax = entry - 0x40;
    word48 = ebx;
    word44 = ebx;
    edx = eax + 1;
    goto at7113C0;
at7113C0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at7113C0;
    eax -= edx;
    word5C = 1;
    word60 = eax;
    ecx = entry - 0x48;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_FromUnsigned + 0x67);  // NativeString_Resize
    edi = word44;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word48;
    if (zero) goto at7113F5;
    edx = ebp + 1;
    word5C = edx;
    eax = entry - 0x40;
    word60 = eax;
    word64 = edi;
    enter(c, entry - 0x64, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_FromUnsigned + 0x82);  // _memcpy
at7113F5:
    ecx = entry - 0x48;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at71141F;
    word5C = 1;
    word60 = ebp;
    ecx = esi;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_FromUnsigned + 0x9B);  // NativeString_Resize
    if (ebp == ebx) goto at71141F;
    eax = memory<u32>(esi);
    edx = memory<u32>(esi + 4);
    word5C = eax;
    word60 = edi;
    word64 = edx;
    enter(c, entry - 0x64, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_FromUnsigned + 0xAC);  // _memcpy
at71141F:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at71143E;
    word5C = 1;
    ebp += 1;
    word60 = ebp;
    word64 = edi;
    enter(c, entry - 0x64, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_FromUnsigned + 0xC7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x64, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NativeString_FromUnsigned + 0xCE);  // SizedStoragePool_ReturnBlock
at71143E:
    ecx = wordC;
    edi = word58;
    eax = esi;
    esi = word54;
    ebp = word50;
    ebx = word4C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_NativeString_FromUnsigned), "auto_mixed", "NativeString_FromUnsigned", enter_711370},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00711370 = &::game::xshared711370o::enter_711370; extern "C" void k3_00711370(x32::Cpu& c) { k3a_00711370(c); }   // K3 direct target (batch 6: adapter of this module)
