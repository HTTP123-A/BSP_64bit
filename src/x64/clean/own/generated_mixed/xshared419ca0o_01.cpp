// xshared419ca0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared419ca0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared419ca0o {
namespace {
// 419CA0
// to be polished: plain form, because: plain form asked for
void enter_419CA0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx;
    const u32 entry = c.esp;
    eax = memory<u32>(ecx + 4);
    if (eax != 0) goto at419CAC;
    eax = game::exe::var::data::data_E17654;
at419CAC:
    c.esp = entry + 4; return;
}

// 41DD40
// to be polished: plain form, because: plain form asked for
void enter_41DD40(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(esi);
    word8 = edi;
    edi = arg1;
    if (edi == ecx) goto at41DDDF;
    if (edi != 0) goto at41DD82;
    eax = memory<u32>(esi + 4);
    if (eax == 0) goto at41DD70;
    wordC = 1;
    ecx += 1;
    word10 = ecx;
    word14 = eax;
    enter(c, entry - 0x14, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_Resize + 0x29);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NativeString_Resize + 0x30);  // SizedStoragePool_ReturnBlock
at41DD70:
    edi = word8;
    memory<u32>(esi + 4) = 0;
    memory<u32>(esi) = 0;
    esi = word4;
    c.esp = entry + 0xC; return;
at41DD82:
    wordC = ebx;
    enter(c, entry - 0xC, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_Resize + 0x48);  // SizedStoragePool_GetSingleton
    word10 = 1;
    ecx = edi + 1;
    word14 = ecx;
    ecx = eax;
    enter(c, entry - 0x14, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::other::BSP_NativeString_Resize + 0x55);  // SizedStoragePool_AllocateBlock
    { const u8 left = part<u8>(arg2, 0), right = 0, result = u8(left - right); zero = result == 0; }
    ebx = eax;
    if (zero) goto at41DDB9;
    eax = memory<u32>(esi);
    if (edi <= eax) goto at41DDAB;
    edx = memory<u32>(esi + 4);
    word10 = eax;
    word14 = edx;
    goto at41DDB0;
at41DDAB:
    eax = memory<u32>(esi + 4);
    word10 = edi;
    word14 = eax;
at41DDB0:
    word18 = ebx;
    enter(c, entry - 0x18, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_Resize + 0x76);  // _memcpy
at41DDB9:
    ecx = memory<u32>(esi + 4);
    if (ecx == 0) goto at41DDD5;
    eax = memory<u32>(esi);
    word10 = 1;
    eax += 1;
    word14 = eax;
    word18 = ecx;
    enter(c, entry - 0x18, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_Resize + 0x8E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x18, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NativeString_Resize + 0x95);  // SizedStoragePool_ReturnBlock
at41DDD5:
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi) = edi;
    memory<u8>(ebx + edi) = u8(0);
    ebx = wordC;
at41DDDF:
    edi = word8;
    esi = word4;
    c.esp = entry + 0xC; return;
}

// 4260B0
// to be polished: plain form, because: plain form asked for
void enter_4260B0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_NativeString_FromInt;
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
    word60 = game::exe::var::rdata::rdata_CE3A34;
    word64 = ecx;
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    enter(c, entry - 0x64, game::exe::fn::other::sprintf, game::exe::fn::other::BSP_NativeString_FromInt + 0x39);  // _sprintf
    eax = entry - 0x40;
    word48 = ebx;
    word44 = ebx;
    edx = eax + 1;
    goto at426100;
at426100:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at426100;
    eax -= edx;
    word5C = 1;
    word60 = eax;
    ecx = entry - 0x48;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_FromInt + 0x67);  // NativeString_Resize
    edi = word44;
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = word48;
    if (zero) goto at426135;
    edx = ebp + 1;
    word5C = edx;
    eax = entry - 0x40;
    word60 = eax;
    word64 = edi;
    enter(c, entry - 0x64, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_FromInt + 0x82);  // _memcpy
at426135:
    ecx = entry - 0x48;
    { const u32 left = esi, right = ecx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    if (zero) goto at42615F;
    word5C = 1;
    word60 = ebp;
    ecx = esi;
    enter(c, entry - 0x60, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_FromInt + 0x9B);  // NativeString_Resize
    if (ebp == ebx) goto at42615F;
    eax = memory<u32>(esi);
    edx = memory<u32>(esi + 4);
    word5C = eax;
    word60 = edi;
    word64 = edx;
    enter(c, entry - 0x64, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_FromInt + 0xAC);  // _memcpy
at42615F:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = 0xFFFFFFFFu;
    if (zero) goto at42617E;
    word5C = 1;
    ebp += 1;
    word60 = ebp;
    word64 = edi;
    enter(c, entry - 0x64, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_NativeString_FromInt + 0xC7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x64, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_NativeString_FromInt + 0xCE);  // SizedStoragePool_ReturnBlock
at42617E:
    ecx = wordC;
    edi = word58;
    eax = esi;
    esi = word54;
    ebp = word50;
    ebx = word4C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

// 4261A0
// to be polished: plain form, because: plain form asked for
void enter_4261A0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg2 = memory<u32>(entry + 8), &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    u32 &wordC = memory<u32>(entry - 0xC), &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18);
    u32 &word1C = memory<u32>(entry - 0x1C), &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28);
    u32 &word2C = memory<u32>(entry - 0x2C);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::other::EHHandler_00c5e849;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    ebx = 0;
    word18 = ebp;
    word1C = esi;
    word10 = ebx;
    esi = arg1;
    word20 = edi;
    edi = ecx;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    if (zero) goto at4261F6;
    eax = memory<u32>(edi);
    word24 = 1;
    word28 = eax;
    ecx = esi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_Concat + 0x3F);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at4261F6;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word24 = eax;
    eax = memory<u32>(edi + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_Concat + 0x53);  // _memcpy
at4261F6:
    ebp = arg2;
    edi = memory<u32>(ebp);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebx;
    word10 = 1;
    if (zero) goto at42622F;
    ebx = memory<u32>(esi);
    word24 = 1;
    edx = ebx + edi;
    word28 = edx;
    ecx = esi;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_NativeString_Concat + 0x7C);  // NativeString_Resize
    eax = memory<u32>(ebp + 4);
    ecx = memory<u32>(esi + 4);
    word24 = edi;
    word28 = eax;
    ecx += ebx;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_NativeString_Concat + 0x8C);  // _memcpy
at42622F:
    ecx = wordC;
    edi = word20;
    eax = esi;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 0xC; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::other::BSP_NativeString_DataOrEmpty), "auto_mixed", "NativeString_DataOrEmpty", enter_419CA0},
    {s32(game::exe::fn::other::BSP_NativeString_Resize), "auto_mixed", "NativeString_Resize", enter_41DD40},
    {s32(game::exe::fn::other::BSP_NativeString_FromInt), "auto_mixed", "NativeString_FromInt", enter_4260B0},
    {s32(game::exe::fn::other::BSP_NativeString_Concat), "auto_mixed", "NativeString_Concat", enter_4261A0},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_00419CA0 = &::game::xshared419ca0o::enter_419CA0; extern "C" void k3_00419CA0(x32::Cpu& c) { k3a_00419CA0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0041DD40 = &::game::xshared419ca0o::enter_41DD40; extern "C" void k3_0041DD40(x32::Cpu& c) { k3a_0041DD40(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004260B0 = &::game::xshared419ca0o::enter_4260B0; extern "C" void k3_004260B0(x32::Cpu& c) { k3a_004260B0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_004261A0 = &::game::xshared419ca0o::enter_4261A0; extern "C" void k3_004261A0(x32::Cpu& c) { k3a_004261A0(c); }   // K3 direct target (batch 6: adapter of this module)
