// xshared7ad030t_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared7ad030t_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared7ad030t {
namespace {
// 7AD030
// to be polished: plain form, because: plain form asked for
void enter_7AD030(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &esi = c.esi, &edi = c.edi;
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8);
    word4 = esi;
    esi = ecx;
    ecx = memory<u32>(esi + 8);
    { const u32 result = u32(ecx); zero = result == 0; }
    word8 = edi;
    edi = arg1;
    if (zero) goto at7AD04B;
    eax = memory<u32>(esi + 0xC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (edi < eax) goto at7AD05B;
at7AD04B:
    enter(c, entry - 8, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_7AD030 + 0x20);  // LIBCRT_unmatched_00bf6713
    eax = memory<u32>(esi + 8);
    eax = memory<u32>(eax + edi * 4);
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
at7AD05B:
    eax = memory<u32>(ecx + edi * 4);
    edi = word8;
    esi = word4;
    c.esp = entry + 8; return;
}

// 8D5150
// to be polished: plain form, because: plain form asked for
void enter_8D5150(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    bool zero = false;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_Settings_BuildOptionsPath);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x118u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    push(c, 1);
    push(c, 5);
    eax = esp + 0x2C;
    ebx = 0;
    push(c, eax);
    push(c, ebx);
    memory<u32>(esp + 0x140) = ebx;
    memory<u32>(esp + 0x30) = ebx;
    enter(c, esp, memory<u32>(game::exe::var::imports::specialFolder), game::exe::fn::mission::optionsPath + 0x3C);
    push(c, 1);
    push(c, 0x17u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::mission::optionsPath + 0x51);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at8D51BF;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Battlestations_Pacific);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::mission::optionsPath + 0x6C);  // _memcpy
    esp += 0xCu;
at8D51BF:
    eax = esp + 0x24;
    memory<u32>(esp + 0x130) = 1;
    memory<u32>(esp + 0x10) = ebx;
    memory<u32>(esp + 0x14) = ebx;
    edx = eax + 1;
    esp = esp;
at8D51E0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at8D51E0;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x18;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::mission::optionsPath + 0xA7);  // NativeString_Resize
    esi = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x10);
    if (zero) goto at8D5215;
    edx = edi + 1;
    push(c, edx);
    eax = esp + 0x28;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::mission::optionsPath + 0xC2);  // _memcpy
    esp += 0xCu;
at8D5215:
    ebp = memory<u32>(esp + 0x138);
    ecx = esp + 0x18;
    push(c, ecx);
    push(c, ebp);
    ecx = esp + 0x18;
    memory<u8>(esp + 0x138) = u8(2);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::mission::optionsPath + 0xE3);  // NativeString_Concat
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x20) = 1;
    memory<u8>(esp + 0x130) = u8(1);
    if (zero) goto at8D525A;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::mission::optionsPath + 0x103);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::mission::optionsPath + 0x10A);  // SizedStoragePool_ReturnBlock
at8D525A:
    ecx = memory<u32>(esp + 0x1C);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x130) = u8(0);
    if (zero) goto at8D5281;
    eax = memory<u32>(esp + 0x18);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::mission::optionsPath + 0x12A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::mission::optionsPath + 0x131);  // SizedStoragePool_ReturnBlock
at8D5281:
    eax = memory<u32>(ebp + 4);
    if (eax != ebx) goto at8D528D;
    eax = game::exe::var::mission::emptyLanguageText;
at8D528D:
    push(c, ebx);
    push(c, eax);
    enter(c, esp, memory<u32>(game::exe::var::imports::createDirectory), game::exe::fn::mission::optionsPath + 0x145);
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x18;
    memory<u32>(esp + 0x18) = ebx;
    memory<u32>(esp + 0x1C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::mission::optionsPath + 0x15A);  // NativeString_Resize
    esi = memory<u32>(esp + 0x14);
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x10);
    if (zero) goto at8D52C8;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::options_txt_D15AE0);
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::mission::optionsPath + 0x175);  // _memcpy
    esp += 0xCu;
at8D52C8:
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x130) = 3;
    if (zero) goto at8D52F9;
    ebx = memory<u32>(ebp);
    push(c, 1);
    eax = ebx + edi;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::mission::optionsPath + 0x197);  // NativeString_Resize
    ecx = memory<u32>(ebp + 4);
    push(c, edi);
    ecx += ebx;
    push(c, esi);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::mission::optionsPath + 0x1A4);  // _memcpy
    esp += 0xCu;
    ebx = 0;
at8D52F9:
    { const u32 left = esi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x130) = u8(0);
    if (zero) goto at8D5318;
    push(c, 1);
    edi += 1;
    push(c, edi);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::mission::optionsPath + 0x1C1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::mission::optionsPath + 0x1C8);  // SizedStoragePool_ReturnBlock
at8D5318:
    ecx = memory<u32>(esp + 0x128);
    edi = pop(c);
    esi = pop(c);
    eax = ebp;
    ebp = pop(c);
    ebx = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esp += 0x124u;
    c.esp = esp + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_7AD030), "auto_mixed", "sub_7AD030", enter_7AD030},
    {s32(game::exe::fn::mission::optionsPath), "auto_mixed", "Settings_BuildOptionsPath", enter_8D5150},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_007AD030 = &::game::xshared7ad030t::enter_7AD030; extern "C" void k3_007AD030(x32::Cpu& c) { k3a_007AD030(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_008D5150 = &::game::xshared7ad030t::enter_8D5150; extern "C" void k3_008D5150(x32::Cpu& c) { k3a_008D5150(c); }   // K3 direct target (batch 6: adapter of this module)
