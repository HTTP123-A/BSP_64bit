// xmenu66b6c0c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu66b6c0c_calls.h"
#include "../auto/plain_support.h"

namespace game::xmenu66b6c0c {
namespace {
// 66B6C0
// to be polished: plain form, because: plain form asked for
void enter_66B6C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, 0xC7BC34u);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0xC4u;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    memory<u32>(esp + 0x24) = 0;
    eax = memory<u32>(esi + 0x5C);
    { const u32 result = u32(eax); zero = result == 0; }
    push(c, edi);
    if (!zero) goto at66C206;
    memory<u8>(esi + 0x70) = u8(u8(eax));
    eax = memory<u32>(esi + 0x34C);
    if (eax == 0) goto at66BCB5;
    enter(c, esp, 0x66A8A0u, 0x66B710u);  // HudSupportManager_RebuildLists
    eax = memory<u32>(esi + 0x3E8);
    if (eax == 0) goto at66BCB5;
    { const u32 left = memory<u32>(esi + 0x2C4), right = eax, result = u32(left - right); carry = left < right; }
    ecx = memory<u32>(esi + 0x3E4);
    ebx = memory<u32>(ecx);
    edi = esi + 0x3E0;
    memory<u32>(esp + 0x2C) = ebx;
    memory<u32>(esp + 0x28) = edi;
    if (carry) goto at66B745;
    eax += 0xFFFFFFFFu;
    memory<u32>(esi + 0x2C4) = eax;
at66B745:
    ebp = 0;
    if (s32(memory<u32>(esi + 0x2C4)) <= s32(ebp)) goto at66B76B;
at66B750:
    if (ebx != memory<u32>(edi + 4)) goto at66B75A;
    enter(c, esp, 0xBF6713u, 0x66B75Au);  // LIBCRT_unmatched_00bf6713
at66B75A:
    ebx = memory<u32>(ebx);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x2C4))) goto at66B750;
    memory<u32>(esp + 0x2C) = ebx;
at66B76B:
    if (ebx != memory<u32>(edi + 4)) goto at66B775;
    enter(c, esp, 0xBF6713u, 0x66B775u);  // LIBCRT_unmatched_00bf6713
at66B775:
    if (memory<u8>(ebx + 0x14) == 0) goto at66BA4E;
    if (ebx != memory<u32>(edi + 4)) goto at66B789;
    enter(c, esp, 0xBF6713u, 0x66B789u);  // LIBCRT_unmatched_00bf6713
at66B789:
    ebp = memory<u32>(ebx + 0x18);
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x5C);
    push(c, 6);
    ecx = ebp;
    enter(c, esp, edx, 0x66B798u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ebp);
    ecx = ebp;
    if (zero) goto at66B871;
    edx = memory<u32>(eax + 0x10);
    push(c, 1);
    enter(c, esp, edx, 0x66B7ACu);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x66B7B8u);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x66B7BFu);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x430);
    edi = esi + 0x42C;
    memory<u32>(esp + 0x14) = eax;
    eax = memory<u32>(ebp + 0x538);
    eax += 0x70u;
    push(c, eax);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x614060u, 0x66B7E5u);  // STL_IntMap_Find
    ebx = eax;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at66B7F1;
    if (eax == edi) goto at66B7F6;
at66B7F1:
    enter(c, esp, 0xBF6713u, 0x66B7F6u);  // LIBCRT_unmatched_00bf6713
at66B7F6:
    edx = memory<u32>(esp + 0x14);
    if (memory<u32>(ebx + 4) == edx) goto at66B834;
    ebp = memory<u32>(ebp + 0x538);
    eax = memory<u32>(esi + 0x1CC);
    ebx = memory<u32>(eax);
    ebp += 0x70u;
    push(c, ebp);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66B81Eu);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u32>(ebx);
    push(c, ecx);
    ecx = memory<u16>(eax);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    goto at66B84C;
at66B834:
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66B84C:
    enter(c, esp, edx, 0x66B84Eu);
    ecx = memory<u32>(esi + 0xF0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x66B85Du);
    ecx = memory<u32>(esi + 0xF4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x66B86Cu);
    goto at66BCB5;
at66B871:
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x18u);
    enter(c, esp, edx, 0x66B878u);
    if (u8(eax) == 0) goto at66B884;
    edi = memory<u32>(ebp + 0x3D0);
    goto at66B886;
at66B884:
    edi = ebp;
at66B886:
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x10);
    push(c, 1);
    ecx = ebp;
    enter(c, esp, edx, 0x66B892u);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x66B89Eu);  // GuiText_SetLocalisedCString
    ecx = esi;
    memory<u8>(esi + 0x70) = u8(1);
    enter(c, esp, 0x65BBC0u, 0x66B8A9u);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x430);
    ebp = esi + 0x42C;
    memory<u32>(esp + 0x14) = eax;
    eax = memory<u32>(edi + 0x538);
    eax += 0x70u;
    push(c, eax);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, 0x614060u, 0x66B8CFu);  // STL_IntMap_Find
    ebx = eax;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at66B8DB;
    if (eax == ebp) goto at66B8E0;
at66B8DB:
    enter(c, esp, 0xBF6713u, 0x66B8E0u);  // LIBCRT_unmatched_00bf6713
at66B8E0:
    edx = memory<u32>(esp + 0x14);
    { const u32 left = memory<u32>(ebx + 4), right = edx, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x1CC);
    if (zero) goto at66B91E;
    eax = memory<u32>(edi + 0x538);
    ebx = memory<u32>(ecx);
    eax += 0x70u;
    push(c, eax);
    ecx = ebp;
    ebx += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66B908u);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u16>(eax);
    eax = memory<u32>(ebx);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edx);
    goto at66B930;
at66B91E:
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66B930:
    enter(c, esp, eax, 0x66B932u);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66B941u);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x66B950u);
    eax = memory<u32>(edi + 0xC54);
    if (eax == 0) goto at66BA1B;
    ecx = memory<u32>(edi + 0x538);
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x66B96Au);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x66B97Au);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ebp = memory<u32>(eax + 0x7C);
    eax = memory<u32>(edi + 0xC54);
    ecx = memory<u32>(edi + 0x538);
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x66B998u);  // class_loadout_record_009552e0
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x66B9A8u);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    edx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x30) = edx;
    ecx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x34) = ecx;
    edx = memory<u32>(eax + 0x98);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x38) = edx;
    eax = memory<u32>(eax + 0x9C);
    push(c, ecx);
    memory<u32>(esp + 0x40) = eax;
    push(c, ebp);
at66B9DF:
    ecx = memory<u32>(esi + 0x158);
    push(c, 3);
    enter(c, esp, 0xAB2690u, 0x66B9ECu);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, eax, 0x66BA06u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 3);
    goto at66BCAB;
at66BA1B:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x17u);
    ecx = edi;
    enter(c, esp, eax, 0x66BA26u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(edx + 0x88);
    push(c, 0);
    if (zero) goto at66BA47;
    push(c, 1);
    goto at66BCB3;
at66BA47:
    push(c, 0);
    goto at66BCB3;
at66BA4E:
    if (ebx != memory<u32>(edi + 4)) goto at66BA58;
    enter(c, esp, 0xBF6713u, 0x66BA58u);  // LIBCRT_unmatched_00bf6713
at66BA58:
    edi = memory<u32>(ebx + 8);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    push(c, 6);
    ecx = edi;
    enter(c, esp, eax, 0x66BA66u);
    ecx = memory<u32>(esi + 0x170);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(edi + 0x54);
    push(c, 1);
    push(c, eax);
    if (zero) goto at66BB23;
    enter(c, esp, 0xABBE50u, 0x66BA7Fu);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x66BA86u);  // HudSupportManager_LayoutNameLabel
    ecx = memory<u32>(esi + 0x430);
    ebp = esi + 0x42C;
    edi += 0x70u;
    push(c, edi);
    edx = esp + 0x48;
    memory<u32>(esp + 0x18) = ecx;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, 0x614060u, 0x66BAA6u);  // STL_IntMap_Find
    ebx = eax;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at66BAB2;
    if (eax == ebp) goto at66BAB7;
at66BAB2:
    enter(c, esp, 0xBF6713u, 0x66BAB7u);  // LIBCRT_unmatched_00bf6713
at66BAB7:
    eax = memory<u32>(esp + 0x14);
    { const u32 left = memory<u32>(ebx + 4), right = eax, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x1CC);
    if (zero) goto at66BAEC;
    ebx = memory<u32>(ecx);
    push(c, edi);
    ecx = ebp;
    ebx += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66BAD6u);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u16>(eax);
    eax = memory<u32>(ebx);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edx);
    goto at66BAFE;
at66BAEC:
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66BAFE:
    enter(c, esp, eax, 0x66BB00u);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x66BB0Fu);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66BB1Eu);
    goto at66BCB5;
at66BB23:
    enter(c, esp, 0xABBE50u, 0x66BB28u);  // GuiText_SetLocalisedCString
    ecx = esi;
    memory<u8>(esi + 0x70) = u8(1);
    enter(c, esp, 0x65BBC0u, 0x66BB33u);  // HudSupportManager_LayoutNameLabel
    ecx = memory<u32>(esi + 0x430);
    ebp = esi + 0x42C;
    eax = edi + 0x70;
    push(c, eax);
    edx = esp + 0x48;
    memory<u32>(esp + 0x18) = ecx;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, 0x614060u, 0x66BB53u);  // STL_IntMap_Find
    memory<u32>(esp + 0x18) = eax;
    eax = memory<u32>(eax);
    if (eax == 0) goto at66BB61;
    if (eax == ebp) goto at66BB66;
at66BB61:
    enter(c, esp, 0xBF6713u, 0x66BB66u);  // LIBCRT_unmatched_00bf6713
at66BB66:
    eax = memory<u32>(esp + 0x14);
    ecx = memory<u32>(esp + 0x18);
    if (memory<u32>(ecx + 4) == eax) goto at66BBA9;
    edx = memory<u32>(esi + 0x1CC);
    eax = memory<u32>(edx);
    eax += 0x88u;
    memory<u32>(esp + 0x18) = eax;
    eax = edi + 0x70;
    push(c, eax);
    ecx = ebp;
    enter(c, esp, 0x6171B0u, 0x66BB8Fu);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    eax = memory<u16>(eax);
    edx = memory<u32>(esp + 0x18);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, eax);
    eax = memory<u32>(edx);
    goto at66BBC1;
at66BBA9:
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66BBC1:
    enter(c, esp, eax, 0x66BBC3u);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66BBD2u);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x66BBE1u);
    if (ebx != memory<u32>(esi + 0x3E4)) goto at66BBEE;
    enter(c, esp, 0xBF6713u, 0x66BBEEu);  // LIBCRT_unmatched_00bf6713
at66BBEE:
    if (memory<u32>(ebx + 0xC) == 0) goto at66BC88;
    ecx = esp + 0x28;
    enter(c, esp, 0x658FB0u, 0x66BC01u);
    ecx = memory<u32>(eax + 4);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, 0x9552E0u, 0x66BC0Cu);  // class_loadout_record_009552e0
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x66BC1Cu);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ebx = memory<u32>(eax + 0x7C);
    ecx = esp + 0x28;
    enter(c, esp, 0x658FB0u, 0x66BC31u);
    edx = memory<u32>(eax + 4);
    push(c, edx);
    ecx = edi;
    enter(c, esp, 0x9552E0u, 0x66BC3Cu);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x66BC4Cu);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ecx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x30) = ecx;
    edx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x34) = edx;
    ecx = memory<u32>(eax + 0x98);
    memory<u32>(esp + 0x38) = ecx;
    edx = memory<u32>(eax + 0x9C);
    eax = esp + 0x30;
    push(c, eax);
    memory<u32>(esp + 0x40) = edx;
    push(c, ebx);
    goto at66B9DF;
at66BC88:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    ecx = edi;
    enter(c, esp, eax, 0x66BC93u);
    fpu.push(1.0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0x158);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    if (zero) goto at66BCA9;
    push(c, 1);
    goto at66BCAB;
at66BCA9:
    push(c, 0);
at66BCAB:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
at66BCB3:
    enter(c, esp, eax, 0x66BCB5u);
at66BCB5:
    if (memory<u32>(esi + 0x1F4) == 0) goto at66CC21;
    if (memory<u32>(esi + 0x300) != 0) goto at66BCD0;
    enter(c, esp, 0xBF6713u, 0x66BCD0u);  // LIBCRT_unmatched_00bf6713
at66BCD0:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BCE6;
    enter(c, esp, 0xBF6713u, 0x66BCE6u);  // LIBCRT_unmatched_00bf6713
at66BCE6:
    eax = memory<u32>(esi + 0x304);
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x66BCF8u);
    if (u8(eax) != 0) goto at66BF6E;
    if (memory<u32>(esi + 0x300) != 0) goto at66BD0E;
    enter(c, esp, 0xBF6713u, 0x66BD0Eu);  // LIBCRT_unmatched_00bf6713
at66BD0E:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BD24;
    enter(c, esp, 0xBF6713u, 0x66BD24u);  // LIBCRT_unmatched_00bf6713
at66BD24:
    eax = memory<u32>(esi + 0x304);
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, 0x66BD36u);
    if (u8(eax) != 0) goto at66BF6E;
    if (memory<u32>(esi + 0x300) != 0) goto at66BD4C;
    enter(c, esp, 0xBF6713u, 0x66BD4Cu);  // LIBCRT_unmatched_00bf6713
at66BD4C:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BD62;
    enter(c, esp, 0xBF6713u, 0x66BD62u);  // LIBCRT_unmatched_00bf6713
at66BD62:
    ecx = memory<u32>(esi + 0x324);
    eax = memory<u32>(esi + 0x304);
    push(c, ecx);
    ecx = memory<u32>(eax + 8);
    eax += 8;
    edx = esp + 0x84;
    push(c, edx);
    enter(c, esp, 0x846FD0u, 0x66BD82u);
    ebp = memory<u32>(esp + 0x88);
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0xDC) = 0;
    if (zero) goto at66BF41;
    eax = memory<u32>(ebp + 0x54);
    ecx = memory<u32>(esi + 0x170);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x66BDADu);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x66BDB4u);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x1CC);
    edi = memory<u32>(eax);
    ecx = ebp + 0x70;
    push(c, ecx);
    ecx = esi + 0x42C;
    edi += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66BDD1u);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u16>(eax);
    eax = memory<u32>(edi);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edx);
    enter(c, esp, eax, 0x66BDE7u);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    ecx = ebp;
    enter(c, esp, eax, 0x66BDF3u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xF0);
    if (zero) goto at66BF27;
    memory<u8>(esi + 0x70) = u8(1);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66BE0Eu);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x66BE1Du);
    eax = memory<u32>(esp + 0x8C);
    if (eax == 0) goto at66BEF3;
    ecx = memory<u32>(esp + 0x88);
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x66BE39u);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x66BE49u);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esp + 0x8C);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esp + 0x88);
    edi = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, 0x9552E0u, 0x66BE69u);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x66BE79u);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ecx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x44) = ecx;
    edx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x48) = edx;
    ecx = memory<u32>(eax + 0x98);
    memory<u32>(esp + 0x4C) = ecx;
    edx = memory<u32>(eax + 0x9C);
    ecx = memory<u32>(esi + 0x158);
    eax = esp + 0x44;
    push(c, eax);
    push(c, edi);
    push(c, 3);
    memory<u32>(esp + 0x5C) = edx;
    enter(c, esp, 0xAB2690u, 0x66BEBDu);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, eax, 0x66BED7u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 3);
    enter(c, esp, eax, 0x66BEF1u);
    goto at66BF41;
at66BEF3:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    ecx = ebp;
    enter(c, esp, eax, 0x66BEFFu);
    fpu.push(1.0);
    esi = memory<u32>(esi + 0x158);
    edx = memory<u32>(esi);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(edx + 0x88);
    ecx = esi;
    push(c, 0);
    if (zero) goto at66BF21;
    push(c, 1);
    enter(c, esp, eax, 0x66BF1Fu);
    goto at66BF41;
at66BF21:
    push(c, 0);
    enter(c, esp, eax, 0x66BF25u);
    goto at66BF41;
at66BF27:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x66BF30u);
    esi = memory<u32>(esi + 0xF4);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, eax, 0x66BF41u);
at66BF41:
    ecx = esp + 0x80;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, 0x65BB00u, 0x66BF58u);  // UnitSlotEntry_Destroy
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66BF6E:
    if (memory<u32>(esi + 0x300) != 0) goto at66BF7C;
    enter(c, esp, 0xBF6713u, 0x66BF7Cu);  // LIBCRT_unmatched_00bf6713
at66BF7C:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BF92;
    enter(c, esp, 0xBF6713u, 0x66BF92u);  // LIBCRT_unmatched_00bf6713
at66BF92:
    eax = memory<u32>(esi + 0x304);
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, 0x66BFA4u);
    if (u8(eax) == 0) goto at66BFE2;
    if (memory<u32>(esi + 0x300) != 0) goto at66BFB6;
    enter(c, esp, 0xBF6713u, 0x66BFB6u);  // LIBCRT_unmatched_00bf6713
at66BFB6:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BFCC;
    enter(c, esp, 0xBF6713u, 0x66BFCCu);  // LIBCRT_unmatched_00bf6713
at66BFCC:
    eax = memory<u32>(esi + 0x304);
    eax += 8;
    eax = memory<u32>(eax);
    if (eax == 0) goto at66C01C;
    eax += 0x72Cu;
    goto at66C01E;
at66BFE2:
    if (memory<u32>(esi + 0x300) != 0) goto at66BFF0;
    enter(c, esp, 0xBF6713u, 0x66BFF0u);  // LIBCRT_unmatched_00bf6713
at66BFF0:
    eax = memory<u32>(esi + 0x300);
    ecx = memory<u32>(esi + 0x304);
    if (ecx != memory<u32>(eax + 4)) goto at66C006;
    enter(c, esp, 0xBF6713u, 0x66C006u);  // LIBCRT_unmatched_00bf6713
at66C006:
    eax = memory<u32>(esi + 0x304);
    eax += 8;
    eax = memory<u32>(eax);
    if (eax == 0) goto at66C01C;
    eax += 0x1188u;
    goto at66C01E;
at66C01C:
    eax = 0;
at66C01E:
    edi = memory<u32>(esi + 0x324);
    ecx = memory<u32>(esi + 0x170);
    edi = edi * 0x58u;
    edi += memory<u32>(eax + 0x4C);
    push(c, 1);
    ebx = memory<u32>(edi + 4);
    memory<u8>(esi + 0x70) = u8(1);
    edx = memory<u32>(ebx + 0x54);
    push(c, edx);
    enter(c, esp, 0xABBE50u, 0x66C042u);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x66C049u);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x1CC);
    ebp = memory<u32>(eax);
    ebx += 0x70u;
    push(c, ebx);
    ecx = esi + 0x42C;
    ebp += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66C066u);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u32>(ebp);
    push(c, ecx);
    ecx = memory<u16>(eax);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    enter(c, esp, edx, 0x66C07Du);
    { const u32 left = memory<u32>(edi + 0x10), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xF0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    if (!zero) goto at66C0B9;
    push(c, 1);
    enter(c, esp, edx, 0x66C092u);
    esi = memory<u32>(esi + 0xF4);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, 0x66C0A3u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C0B9:
    push(c, 0);
    enter(c, esp, edx, 0x66C0BDu);
    ecx = memory<u32>(esi + 0xF4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x66C0CCu);
    eax = memory<u32>(edi + 0x10);
    if (eax == 0) goto at66C1A8;
    ecx = memory<u32>(edi + 4);
    push(c, eax);
    enter(c, esp, 0x9552E0u, 0x66C0E0u);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x66C0F0u);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ebx = memory<u32>(eax + 0x7C);
    eax = memory<u32>(edi + 0x10);
    edi = memory<u32>(edi + 4);
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x9552E0u, 0x66C10Au);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, 0x443490u, 0x66C11Au);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    edx = memory<u32>(eax + 0x90);
    memory<u32>(esp + 0x30) = edx;
    ecx = memory<u32>(eax + 0x94);
    memory<u32>(esp + 0x34) = ecx;
    edx = memory<u32>(eax + 0x98);
    ecx = esp + 0x30;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x158);
    memory<u32>(esp + 0x3C) = edx;
    eax = memory<u32>(eax + 0x9C);
    push(c, ebx);
    push(c, 3);
    memory<u32>(esp + 0x48) = eax;
    enter(c, esp, 0xAB2690u, 0x66C15Eu);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, eax, 0x66C178u);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 3);
    enter(c, esp, eax, 0x66C192u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C1A8:
    edi = memory<u32>(edi + 4);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    ecx = edi;
    enter(c, esp, eax, 0x66C1B6u);
    fpu.push(1.0);
    esi = memory<u32>(esi + 0x158);
    edx = memory<u32>(esi);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(edx + 0x88);
    ecx = esi;
    push(c, 0);
    if (zero) goto at66C1EC;
    push(c, 1);
    enter(c, esp, eax, 0x66C1D6u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C1EC:
    push(c, 0);
    enter(c, esp, eax, 0x66C1F0u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C206:
    if (eax != 1) goto at66C401;
    if (memory<u32>(esi + 0x34C) == 0) goto at66CC21;
    { const u32 left = memory<u32>(esi + 0x350), right = 0, result = u32(left - right); zero = result == 0; }
    edi = esi + 0x350;
    if (!zero) goto at66C230;
    enter(c, esp, 0xBF6713u, 0x66C230u);  // LIBCRT_unmatched_00bf6713
at66C230:
    ecx = memory<u32>(edi);
    edx = memory<u32>(edi + 4);
    if (edx != memory<u32>(ecx + 4)) goto at66C23F;
    enter(c, esp, 0xBF6713u, 0x66C23Fu);  // LIBCRT_unmatched_00bf6713
at66C23F:
    eax = memory<u32>(edi + 4);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, 0x5AAAF0u, 0x66C24Fu);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    if (ecx != memory<u32>(eax + 4)) goto at66C25E;
    enter(c, esp, 0xBF6713u, 0x66C25Eu);  // LIBCRT_unmatched_00bf6713
at66C25E:
    ecx = esp + 0x30;
    enter(c, esp, 0x5A0B80u, 0x66C267u);
    if (memory<u32>(edi) != 0) goto at66C271;
    enter(c, esp, 0xBF6713u, 0x66C271u);  // LIBCRT_unmatched_00bf6713
at66C271:
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    if (ecx != memory<u32>(eax + 4)) goto at66C280;
    enter(c, esp, 0xBF6713u, 0x66C280u);  // LIBCRT_unmatched_00bf6713
at66C280:
    ebx = memory<u32>(edi + 4);
    edx = memory<u32>(ebx + 8);
    ebx += 8;
    eax = ebx + 4;
    push(c, eax);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x34) = edx;
    enter(c, esp, 0x5AAAF0u, 0x66C29Au);
    ecx = memory<u32>(ebx + 0x10);
    ebx = memory<u32>(esp + 0x30);
    memory<u32>(esp + 0x40) = ecx;
    ecx = esp + 0x34;
    enter(c, esp, 0x5A0B80u, 0x66C2AEu);
    if (ebx == 0) goto at66C2E4;
    esi = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x66C2CEu);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C2E4:
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x66C2EBu);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x58;
    enter(c, esp, 0x5AAAF0u, 0x66C2F8u);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x1C) = ecx;
    ebx = 1;
    ecx = esp + 0x18;
    memory<u32>(esp + 0xDC) = 1;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, 0x59FB60u, 0x66C322u);
    edx = memory<u32>(eax);
    if (memory<u32>(edx + 0x3C) == 0) goto at66C37F;
    ecx = edi;
    enter(c, esp, 0x658B50u, 0x66C331u);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, 0x5AAAF0u, 0x66C33Eu);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x1C) = ecx;
    ebx = 3;
    ecx = esp + 0x18;
    memory<u32>(esp + 0xDC) = 2;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, 0x59FB60u, 0x66C368u);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x66C376u);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x23) = u8(1);
    if (!zero) goto at66C384;
at66C37F:
    memory<u8>(esp + 0x23) = u8(0);
at66C384:
    if ((u8(ebx) & 2) == 0) goto at66C395;
    ecx = esp + 0x30;
    ebx &= 0xFFFFFFFDu;
    enter(c, esp, 0x5A0B80u, 0x66C395u);
at66C395:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    if (zero) goto at66C3AE;
    ecx = esp + 0x54;
    enter(c, esp, 0x5A0B80u, 0x66C3AEu);
at66C3AE:
    { const u8 left = memory<u8>(esp + 0x23), right = 0, result = u8(left - right); zero = result == 0; }
    fpu.push(1.0);
    esi = memory<u32>(esi + 0x1CC);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esi;
    push(c, 0);
    if (zero) goto at66C3E7;
    push(c, 0);
    enter(c, esp, edx, 0x66C3D1u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C3E7:
    push(c, 1);
    enter(c, esp, edx, 0x66C3EBu);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C401:
    if (eax != 2) goto at66CC21;
    if (memory<u32>(esi + 0x34C) == 0) goto at66C99C;
    enter(c, esp, 0x65A2B0u, 0x66C41Cu);  // HudSupportManager_SyncCursorIterators
    ecx = esi;
    enter(c, esp, 0x65AB40u, 0x66C423u);  // HudSupportManager_GetCatalogEntryAtIndex
    { const u32 left = memory<u32>(esi + 0x164), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x3A4) = eax;
    if (!zero) goto at66C440;
    ecx = esi;
    memory<u8>(esi + 0x2B0) = u8(1);
    enter(c, esp, 0x665F30u, 0x66C440u);  // HudSupportManager_BuildLoadoutRing
at66C440:
    eax = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(eax + 0x54);
    ecx = memory<u32>(esi + 0x170);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x66C457u);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x66C45Eu);  // HudSupportManager_LayoutNameLabel
    ecx = memory<u32>(esi + 0x430);
    eax = memory<u32>(esi + 0x3A4);
    edi = esi + 0x42C;
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x20) = ecx;
    eax += 0x70u;
    push(c, eax);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0x24) = edi;
    enter(c, esp, 0x614060u, 0x66C48Du);  // STL_IntMap_Find
    ecx = eax;
    enter(c, esp, 0x611C80u, 0x66C494u);
    if (u8(eax) == 0) goto at66C4CD;
    eax = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(esi + 0x1CC);
    ebx = memory<u32>(edx);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66C4B7u);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u32>(ebx);
    push(c, ecx);
    ecx = memory<u16>(eax);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    goto at66C4E5;
at66C4CD:
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66C4E5:
    enter(c, esp, edx, 0x66C4E7u);
    ecx = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, 6);
    enter(c, esp, edx, 0x66C4F6u);
    ecx = memory<u32>(esi + 0xF0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    if (zero) goto at66C50D;
    push(c, 1);
    enter(c, esp, edx, 0x66C509u);
    push(c, 0);
    goto at66C513;
at66C50D:
    push(c, 0);
    enter(c, esp, edx, 0x66C511u);
    push(c, 1);
at66C513:
    ecx = memory<u32>(esi + 0xF4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    enter(c, esp, edx, 0x66C520u);
    eax = memory<u32>(0xE188A8u);
    ecx = memory<u32>(eax + 0x18EC);
    enter(c, esp, 0x946F00u, 0x66C530u);  // player_support_points_00946f00
    memory<float>(esp + 0x24) = float(fpu.pop());
    ecx = memory<u32>(0xE188A8u);
    ecx = memory<u32>(ecx + 0x18EC);
    enter(c, esp, 0x942130u, 0x66C545u);  // team_support_points_cap_00942130
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = memory<u32>(esi + 0x3A4);
    edi = memory<u32>(edx + 0x124);
    ecx = memory<u32>(0xE188A8u);
    memory<u32>(esp + 0x18) = edi;
    enter(c, esp, 0x4BCA50u, 0x66C564u);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at66C67C;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66C577u);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at66C67C;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66C58Bu);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at66C67C;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66C59Fu);  // Game_GetEffectiveGameMode
    if (eax == 3) goto at66C67C;
    ecx = memory<u32>(0xE188A8u);
    enter(c, esp, 0x4BCA50u, 0x66C5B3u);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at66C67C;
    if (memory<u8>(esi + 0x66) != 0) goto at66C686;
    push(c, 0xCF69F8u);  // "ingame.sm_support"
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x66C5D4u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0xE4) = 0xAu;
    enter(c, esp, 0xABAED0u, 0x66C5EDu);  // GuiText_SetLocalisedSource
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x66C601u);  // NativeString_DestroyStorage
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C60Cu);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x1AC); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x18) = x1.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, eax, 0x66C637u);
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66C646u);
    ecx = memory<u32>(esi + 0x188);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66C655u);
    esi = memory<u32>(esi + 0x184);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x66C666u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C67C:
    if (memory<u8>(esi + 0x66) == 0) goto at66C73C;
at66C686:
    push(c, 0xCF69F8u);  // "ingame.sm_support"
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x66C694u);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0xE4) = 3;
    enter(c, esp, 0xABAED0u, 0x66C6ADu);  // GuiText_SetLocalisedSource
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x66C6C1u);  // NativeString_DestroyStorage
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C6CCu);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x1AC); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x18) = x1.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x18;
    push(c, eax);
    enter(c, esp, edx, 0x66C6F7u);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x66C706u);
    ecx = memory<u32>(esi + 0x188);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x66C715u);
    esi = memory<u32>(esi + 0x184);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, 0x66C726u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C73C:
    push(c, 0xCF69E0u);  // " / |ingame.sm_cost|.: "
    ecx = esp + 0x14;
    enter(c, esp, 0x41E870u, 0x66C74Au);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x34;
    memory<u32>(esp + 0xE0) = 4;
    enter(c, esp, 0x4260B0u, 0x66C75Fu);  // NativeString_FromInt
    edi = eax;
    eax = truncated(memory<float>(esp + 0x24));
    push(c, eax);
    ecx = esp + 0x58;
    memory<u8>(esp + 0xE0) = u8(5);
    enter(c, esp, 0x4260B0u, 0x66C779u);  // NativeString_FromInt
    push(c, eax);
    edx = 0xCF69CCu;  // "ingame.sm_cp|.: "
    ecx = esp + 0x7C;
    memory<u8>(esp + 0xE0) = u8(6);
    enter(c, esp, 0x43C130u, 0x66C790u);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10;
    push(c, ecx);
    edx = esp + 0x64;
    setLow(ebx, 7);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(u8(ebx));
    enter(c, esp, 0x4261A0u, 0x66C7AAu);  // NativeString_Concat
    push(c, edi);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(8);
    enter(c, esp, 0x4261A0u, 0x66C7BFu);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xE4) = u8(9);
    enter(c, esp, 0xABAED0u, 0x66C7D5u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x70;
    memory<u8>(esp + 0xDC) = u8(8);
    enter(c, esp, 0x41DD20u, 0x66C7E6u);  // NativeString_DestroyStorage
    ecx = esp + 0x60;
    memory<u8>(esp + 0xDC) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x66C7F6u);  // NativeString_DestroyStorage
    ecx = esp + 0x78;
    memory<u8>(esp + 0xDC) = u8(6);
    enter(c, esp, 0x41DD20u, 0x66C807u);  // NativeString_DestroyStorage
    ecx = esp + 0x54;
    memory<u8>(esp + 0xDC) = u8(5);
    enter(c, esp, 0x41DD20u, 0x66C818u);  // NativeString_DestroyStorage
    ecx = esp + 0x30;
    memory<u8>(esp + 0xDC) = u8(4);
    enter(c, esp, 0x41DD20u, 0x66C829u);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x66C83Du);  // NativeString_DestroyStorage
    fpu.push(memory<s32>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at66C914;
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C862u);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x28));
    eax = esp + 0x10;
    push(c, eax);
    memory<float>(esp + 0x14) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x66C891u);
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C89Cu);  // GuiWidget_GetSize
    fpu.push(memory<float>(esp + 0x24));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x18));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x188);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.mul(fpu[0], memory<float>(esi + 0x1AC));
    edx = esp + 0x10;
    push(c, edx);
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x2C));
    memory<float>(esp + 0x14) = float(fpu.pop());
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    enter(c, esp, eax, 0x66C8CFu);
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, 0x66C8DEu);
    ecx = memory<u32>(esi + 0x184);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, 0x66C8EDu);
    esi = memory<u32>(esi + 0x188);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, 0x66C8FEu);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C914:
    if (memory<u8>(esi + 0x2C1) != 0) goto at66C966;
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, 0xAA6740u, 0x66C928u);  // GuiWidget_GetSize
    fpu.push(memory<float>(esi + 0x1AC));
    fpu[0] = fpu.mul(fpu[0], memory<float>(esp + 0x24));
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    ecx = memory<u32>(esi + 0x180);
    memory<u32>(esp + 0x14) = x0.u[0];
    fpu[0] = fpu.div(fpu[0], memory<float>(esp + 0x28));
    eax = esp + 0x10;
    push(c, eax);
    memory<float>(esp + 0x14) = float(fpu.pop());
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    enter(c, esp, edx, 0x66C957u);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, 0x66C966u);
at66C966:
    ecx = memory<u32>(esi + 0x184);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, 0x66C975u);
    esi = memory<u32>(esi + 0x188);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, 0x66C986u);
    ecx = memory<u32>(esp + 0xD4);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at66C99C:
    if (memory<u32>(esi + 0x1F4) == 0) goto at66CC21;
    enter(c, esp, 0x65A2B0u, 0x66C9AEu);  // HudSupportManager_SyncCursorIterators
    edi = esi + 0x300;
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x66C9BBu);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, 0x66C9C6u);
    if (u8(eax) != 0) goto at66CB09;
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x66C9D5u);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, 0x66C9E0u);
    if (u8(eax) != 0) goto at66CB09;
    ecx = edi;
    enter(c, esp, 0x658A60u, 0x66C9EFu);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x46u);
    enter(c, esp, edx, 0x66C9FAu);
    if (u8(eax) == 0) goto at66CC21;
    ecx = esi;
    enter(c, esp, 0x65AB40u, 0x66CA09u);  // HudSupportManager_GetCatalogEntryAtIndex
    ecx = memory<u32>(esi + 0x170);
    memory<u32>(esi + 0x3A4) = eax;
    eax = memory<u32>(eax + 0x54);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x66CA20u);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x66CA27u);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x430);
    edx = memory<u32>(esi + 0x3A4);
    edi = esi + 0x42C;
    ecx = esp + 0x10;
    push(c, ecx);
    edx += 0x70u;
    memory<u32>(esp + 0x18) = eax;
    push(c, edx);
    eax = esp + 0x4C;
    push(c, eax);
    ecx = edi;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x614060u, 0x66CA56u);  // STL_IntMap_Find
    ecx = eax;
    enter(c, esp, 0x611C80u, 0x66CA5Du);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0x1CC);
    if (zero) goto at66CA96;
    edx = memory<u32>(esi + 0x3A4);
    ebx = memory<u32>(ecx);
    edx += 0x70u;
    push(c, edx);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66CA80u);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    eax = memory<u16>(eax);
    edx = memory<u32>(ebx);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, eax);
    goto at66CAA8;
at66CA96:
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66CAA8:
    enter(c, esp, edx, 0x66CAAAu);
    push(c, 0xCF69B8u);  // "ingame.sm_stock|.: "
    ecx = esp + 0x48;
    enter(c, esp, 0x41E870u, 0x66CAB8u);  // NativeString_Assign
    edi = eax;
    ebx = 0xDu;
    ecx = esi;
    memory<u32>(esp + 0xDC) = ebx;
    enter(c, esp, 0x65AC30u, 0x66CACDu);  // HudSupportManager_GetSelectedStockCount
    push(c, eax);
    eax = esp + 0x6C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x66CADAu);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xE4) = u8(0xEu);
    enter(c, esp, 0xABAED0u, 0x66CAF0u);  // GuiText_SetLocalisedSource
    ecx = esp + 0x68;
    memory<u8>(esp + 0xDC) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x66CB00u);  // NativeString_DestroyStorage
    ecx = esp + 0x44;
    goto at66CC11;
at66CB09:
    ecx = esi;
    enter(c, esp, 0x65AE90u, 0x66CB10u);  // HudSupportManager_GetCatalogEntry2E4AtIndex
    ecx = memory<u32>(esi + 0x170);
    memory<u32>(esi + 0x2A0) = eax;
    eax = memory<u32>(eax + 0x54);
    push(c, 1);
    push(c, eax);
    enter(c, esp, 0xABBE50u, 0x66CB27u);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, 0x65BBC0u, 0x66CB2Eu);  // HudSupportManager_LayoutNameLabel
    ecx = memory<u32>(esi + 0x430);
    eax = memory<u32>(esi + 0x2A0);
    edi = esi + 0x42C;
    edx = esp + 0x10;
    push(c, edx);
    memory<u32>(esp + 0x18) = ecx;
    eax += 0x70u;
    push(c, eax);
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = edi;
    memory<u32>(esp + 0x1C) = edi;
    enter(c, esp, 0x614060u, 0x66CB5Du);  // STL_IntMap_Find
    ecx = eax;
    enter(c, esp, 0x611C80u, 0x66CB64u);
    if (u8(eax) == 0) goto at66CB9D;
    eax = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(esi + 0x1CC);
    ebx = memory<u32>(edx);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, 0x6171B0u, 0x66CB87u);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u32>(ebx);
    push(c, ecx);
    ecx = memory<u16>(eax);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    goto at66CBB5;
at66CB9D:
    ecx = memory<u32>(esi + 0x1CC);
    fpu.push(1.0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
at66CBB5:
    enter(c, esp, edx, 0x66CBB7u);
    push(c, 0xCF69B8u);  // "ingame.sm_stock|.: "
    ecx = esp + 0x58;
    enter(c, esp, 0x41E870u, 0x66CBC5u);  // NativeString_Assign
    edi = eax;
    ebx = 0xBu;
    ecx = esi;
    memory<u32>(esp + 0xDC) = ebx;
    enter(c, esp, 0x65AC30u, 0x66CBDAu);  // HudSupportManager_GetSelectedStockCount
    push(c, eax);
    eax = esp + 0x34;
    push(c, eax);
    ecx = edi;
    enter(c, esp, 0x4263B0u, 0x66CBE7u);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xE4) = u8(0xCu);
    enter(c, esp, 0xABAED0u, 0x66CBFDu);  // GuiText_SetLocalisedSource
    ecx = esp + 0x30;
    memory<u8>(esp + 0xDC) = u8(u8(ebx));
    enter(c, esp, 0x41DD20u, 0x66CC0Du);  // NativeString_DestroyStorage
    ecx = esp + 0x54;
at66CC11:
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, 0x41DD20u, 0x66CC21u);  // NativeString_DestroyStorage
at66CC21:
    ecx = memory<u32>(esp + 0xD4);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

x32::Rep rows[] = {
    {0x66B6C0, "auto_menu", "HudSupportManager_RefreshInfoPanel", enter_66B6C0},
};
const bool installed = install(rows);
}  // namespace
}
