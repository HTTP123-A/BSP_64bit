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
    push(c, game::exe::fn::eh::BSP_HudSupportManager_RefreshInfoPanel);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_RebuildLists, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x50);  // HudSupportManager_RebuildLists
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x9A);  // LIBCRT_unmatched_00bf6713
at66B75A:
    ebx = memory<u32>(ebx);
    ebp += 1;
    if (s32(ebp) < s32(memory<u32>(esi + 0x2C4))) goto at66B750;
    memory<u32>(esp + 0x2C) = ebx;
at66B76B:
    if (ebx != memory<u32>(edi + 4)) goto at66B775;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xB5);  // LIBCRT_unmatched_00bf6713
at66B775:
    if (memory<u8>(ebx + 0x14) == 0) goto at66BA4E;
    if (ebx != memory<u32>(edi + 4)) goto at66B789;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xC9);  // LIBCRT_unmatched_00bf6713
at66B789:
    ebp = memory<u32>(ebx + 0x18);
    eax = memory<u32>(ebp);
    edx = memory<u32>(eax + 0x5C);
    push(c, 6);
    ecx = ebp;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xD8);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ebp);
    ecx = ebp;
    if (zero) goto at66B871;
    edx = memory<u32>(eax + 0x10);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xEC);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xF8);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xFF);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x430);
    edi = esi + 0x42C;
    memory<u32>(esp + 0x14) = eax;
    eax = memory<u32>(ebp + 0x538);
    eax += 0x70u;
    push(c, eax);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x125);  // STL_IntMap_Find
    ebx = eax;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at66B7F1;
    if (eax == edi) goto at66B7F6;
at66B7F1:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x136);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x15E);  // STL_Map_Subscript_006171B0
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
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x18E);
    ecx = memory<u32>(esi + 0xF0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x19D);
    ecx = memory<u32>(esi + 0xF4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x1AC);
    goto at66BCB5;
at66B871:
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x18u);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x1B8);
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
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x1D2);
    ecx = memory<u32>(esi + 0x170);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x1DE);  // GuiText_SetLocalisedCString
    ecx = esi;
    memory<u8>(esi + 0x70) = u8(1);
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x1E9);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x430);
    ebp = esi + 0x42C;
    memory<u32>(esp + 0x14) = eax;
    eax = memory<u32>(edi + 0x538);
    eax += 0x70u;
    push(c, eax);
    ecx = esp + 0x48;
    push(c, ecx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x20F);  // STL_IntMap_Find
    ebx = eax;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at66B8DB;
    if (eax == ebp) goto at66B8E0;
at66B8DB:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x220);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x248);  // STL_Map_Subscript_006171B0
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x272);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x281);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x290);
    eax = memory<u32>(edi + 0xC54);
    if (eax == 0) goto at66BA1B;
    ecx = memory<u32>(edi + 0x538);
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x2AA);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x2BA);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ebp = memory<u32>(eax + 0x7C);
    eax = memory<u32>(edi + 0xC54);
    ecx = memory<u32>(edi + 0x538);
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x2D8);  // class_loadout_record_009552e0
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x2E8);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x32C);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x346);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x366);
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x398);  // LIBCRT_unmatched_00bf6713
at66BA58:
    edi = memory<u32>(ebx + 8);
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x18);
    push(c, 6);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x3A6);
    ecx = memory<u32>(esi + 0x170);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(edi + 0x54);
    push(c, 1);
    push(c, eax);
    if (zero) goto at66BB23;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x3BF);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x3C6);  // HudSupportManager_LayoutNameLabel
    ecx = memory<u32>(esi + 0x430);
    ebp = esi + 0x42C;
    edi += 0x70u;
    push(c, edi);
    edx = esp + 0x48;
    memory<u32>(esp + 0x18) = ecx;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x3E6);  // STL_IntMap_Find
    ebx = eax;
    eax = memory<u32>(ebx);
    if (eax == 0) goto at66BAB2;
    if (eax == ebp) goto at66BAB7;
at66BAB2:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x3F7);  // LIBCRT_unmatched_00bf6713
at66BAB7:
    eax = memory<u32>(esp + 0x14);
    { const u32 left = memory<u32>(ebx + 4), right = eax, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0x1CC);
    if (zero) goto at66BAEC;
    ebx = memory<u32>(ecx);
    push(c, edi);
    ecx = ebp;
    ebx += 0x88u;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x416);  // STL_Map_Subscript_006171B0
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x440);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x44F);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x45E);
    goto at66BCB5;
at66BB23:
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x468);  // GuiText_SetLocalisedCString
    ecx = esi;
    memory<u8>(esi + 0x70) = u8(1);
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x473);  // HudSupportManager_LayoutNameLabel
    ecx = memory<u32>(esi + 0x430);
    ebp = esi + 0x42C;
    eax = edi + 0x70;
    push(c, eax);
    edx = esp + 0x48;
    memory<u32>(esp + 0x18) = ecx;
    push(c, edx);
    ecx = ebp;
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x493);  // STL_IntMap_Find
    memory<u32>(esp + 0x18) = eax;
    eax = memory<u32>(eax);
    if (eax == 0) goto at66BB61;
    if (eax == ebp) goto at66BB66;
at66BB61:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x4A6);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x4CF);  // STL_Map_Subscript_006171B0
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x503);
    ecx = memory<u32>(esi + 0xF0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x512);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x521);
    if (ebx != memory<u32>(esi + 0x3E4)) goto at66BBEE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x52E);  // LIBCRT_unmatched_00bf6713
at66BBEE:
    if (memory<u32>(ebx + 0xC) == 0) goto at66BC88;
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::menu::fn_658FB0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x541);
    ecx = memory<u32>(eax + 4);
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x54C);  // class_loadout_record_009552e0
    edx = memory<u32>(eax + 4);
    eax = memory<u32>(edx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x55C);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ebx = memory<u32>(eax + 0x7C);
    ecx = esp + 0x28;
    enter(c, esp, game::exe::fn::menu::fn_658FB0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x571);
    edx = memory<u32>(eax + 4);
    push(c, edx);
    ecx = edi;
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x57C);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x58C);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x5D3);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x5F5);
at66BCB5:
    if (memory<u32>(esi + 0x1F4) == 0) goto at66CC21;
    if (memory<u32>(esi + 0x300) != 0) goto at66BCD0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x610);  // LIBCRT_unmatched_00bf6713
at66BCD0:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BCE6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x626);  // LIBCRT_unmatched_00bf6713
at66BCE6:
    eax = memory<u32>(esi + 0x304);
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x638);
    if (u8(eax) != 0) goto at66BF6E;
    if (memory<u32>(esi + 0x300) != 0) goto at66BD0E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x64E);  // LIBCRT_unmatched_00bf6713
at66BD0E:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BD24;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x664);  // LIBCRT_unmatched_00bf6713
at66BD24:
    eax = memory<u32>(esi + 0x304);
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 9);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x676);
    if (u8(eax) != 0) goto at66BF6E;
    if (memory<u32>(esi + 0x300) != 0) goto at66BD4C;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x68C);  // LIBCRT_unmatched_00bf6713
at66BD4C:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BD62;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x6A2);  // LIBCRT_unmatched_00bf6713
at66BD62:
    ecx = memory<u32>(esi + 0x324);
    eax = memory<u32>(esi + 0x304);
    push(c, ecx);
    ecx = memory<u32>(eax + 8);
    eax += 8;
    edx = esp + 0x84;
    push(c, edx);
    enter(c, esp, game::exe::fn::menu::fn_846FD0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x6C2);
    ebp = memory<u32>(esp + 0x88);
    { const u32 result = u32(ebp); zero = result == 0; }
    memory<u32>(esp + 0xDC) = 0;
    if (zero) goto at66BF41;
    eax = memory<u32>(ebp + 0x54);
    ecx = memory<u32>(esi + 0x170);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x6ED);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x6F4);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x1CC);
    edi = memory<u32>(eax);
    ecx = ebp + 0x70;
    push(c, ecx);
    ecx = esi + 0x42C;
    edi += 0x88u;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x711);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u16>(eax);
    eax = memory<u32>(edi);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x727);
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x18);
    push(c, 0xFu);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x733);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0xF0);
    if (zero) goto at66BF27;
    memory<u8>(esi + 0x70) = u8(1);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x74E);
    ecx = memory<u32>(esi + 0xF4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x75D);
    eax = memory<u32>(esp + 0x8C);
    if (eax == 0) goto at66BEF3;
    ecx = memory<u32>(esp + 0x88);
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x779);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x789);  // DeviceClass_ResolveAndActivate
    ecx = memory<u32>(eax + 0x74);
    edx = memory<u32>(esp + 0x8C);
    eax += 0x74u;
    eax = memory<u32>(ecx + 0x34);
    ecx = memory<u32>(esp + 0x88);
    edi = memory<u32>(eax + 0x7C);
    push(c, edx);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x7A9);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x7B9);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x7FD);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x817);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 3);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x831);
    goto at66BF41;
at66BEF3:
    edx = memory<u32>(ebp);
    eax = memory<u32>(edx + 0x18);
    push(c, 0x17u);
    ecx = ebp;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x83F);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x85F);
    goto at66BF41;
at66BF21:
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x865);
    goto at66BF41;
at66BF27:
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x870);
    esi = memory<u32>(esi + 0xF4);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x881);
at66BF41:
    ecx = esp + 0x80;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_UnitSlotEntry_Destroy, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x898);  // UnitSlotEntry_Destroy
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x8BC);  // LIBCRT_unmatched_00bf6713
at66BF7C:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BF92;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x8D2);  // LIBCRT_unmatched_00bf6713
at66BF92:
    eax = memory<u32>(esi + 0x304);
    ecx = memory<u32>(eax + 8);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x5C);
    push(c, 0x45u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x8E4);
    if (u8(eax) == 0) goto at66BFE2;
    if (memory<u32>(esi + 0x300) != 0) goto at66BFB6;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x8F6);  // LIBCRT_unmatched_00bf6713
at66BFB6:
    ecx = memory<u32>(esi + 0x300);
    edx = memory<u32>(esi + 0x304);
    if (edx != memory<u32>(ecx + 4)) goto at66BFCC;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x90C);  // LIBCRT_unmatched_00bf6713
at66BFCC:
    eax = memory<u32>(esi + 0x304);
    eax += 8;
    eax = memory<u32>(eax);
    if (eax == 0) goto at66C01C;
    eax += 0x72Cu;
    goto at66C01E;
at66BFE2:
    if (memory<u32>(esi + 0x300) != 0) goto at66BFF0;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x930);  // LIBCRT_unmatched_00bf6713
at66BFF0:
    eax = memory<u32>(esi + 0x300);
    ecx = memory<u32>(esi + 0x304);
    if (ecx != memory<u32>(eax + 4)) goto at66C006;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x946);  // LIBCRT_unmatched_00bf6713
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
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x982);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x989);  // HudSupportManager_LayoutNameLabel
    eax = memory<u32>(esi + 0x1CC);
    ebp = memory<u32>(eax);
    ebx += 0x70u;
    push(c, ebx);
    ecx = esi + 0x42C;
    ebp += 0x88u;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x9A6);  // STL_Map_Subscript_006171B0
    fpu.push(1.0);
    edx = memory<u32>(ebp);
    push(c, ecx);
    ecx = memory<u16>(eax);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, ecx);
    ecx = memory<u32>(esi + 0x1CC);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x9BD);
    { const u32 left = memory<u32>(edi + 0x10), right = 0xFFFFFFFFu, result = u32(left - right); zero = result == 0; }
    ecx = memory<u32>(esi + 0xF0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    if (!zero) goto at66C0B9;
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x9D2);
    esi = memory<u32>(esi + 0xF4);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x9E3);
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
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0x9FD);
    ecx = memory<u32>(esi + 0xF4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xA0C);
    eax = memory<u32>(edi + 0x10);
    if (eax == 0) goto at66C1A8;
    ecx = memory<u32>(edi + 4);
    push(c, eax);
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xA20);  // class_loadout_record_009552e0
    eax = memory<u32>(eax + 4);
    ecx = memory<u32>(eax + 8);
    ecx = memory<u32>(ecx + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xA30);  // DeviceClass_ResolveAndActivate
    edx = memory<u32>(eax + 0x74);
    eax += 0x74u;
    eax = memory<u32>(edx + 0x34);
    ebx = memory<u32>(eax + 0x7C);
    eax = memory<u32>(edi + 0x10);
    edi = memory<u32>(edi + 4);
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::rack::loadoutOf, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xA4A);  // class_loadout_record_009552e0
    ecx = memory<u32>(eax + 4);
    eax = memory<u32>(ecx + 8);
    ecx = memory<u32>(eax + 4);
    setLow(edx, 0);
    enter(c, esp, game::exe::fn::gun::loadedClass, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xA5A);  // DeviceClass_ResolveAndActivate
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
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTextureAndUV, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xA9E);  // GUI_SetStateTextureAndUV
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xAB8);
    fpu.push(1.0);
    ecx = memory<u32>(esi + 0x158);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, 0);
    push(c, 3);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xAD2);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xAF6);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xB16);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xB30);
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
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xB70);  // LIBCRT_unmatched_00bf6713
at66C230:
    ecx = memory<u32>(edi);
    edx = memory<u32>(edi + 4);
    if (edx != memory<u32>(ecx + 4)) goto at66C23F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xB7F);  // LIBCRT_unmatched_00bf6713
at66C23F:
    eax = memory<u32>(edi + 4);
    eax += 0xCu;
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xB8F);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    if (ecx != memory<u32>(eax + 4)) goto at66C25E;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xB9E);  // LIBCRT_unmatched_00bf6713
at66C25E:
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xBA7);
    if (memory<u32>(edi) != 0) goto at66C271;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xBB1);  // LIBCRT_unmatched_00bf6713
at66C271:
    eax = memory<u32>(edi);
    ecx = memory<u32>(edi + 4);
    if (ecx != memory<u32>(eax + 4)) goto at66C280;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xBC0);  // LIBCRT_unmatched_00bf6713
at66C280:
    ebx = memory<u32>(edi + 4);
    edx = memory<u32>(ebx + 8);
    ebx += 8;
    eax = ebx + 4;
    push(c, eax);
    ecx = esp + 0x38;
    memory<u32>(esp + 0x34) = edx;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xBDA);
    ecx = memory<u32>(ebx + 0x10);
    ebx = memory<u32>(esp + 0x30);
    memory<u32>(esp + 0x40) = ecx;
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xBEE);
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
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xC0E);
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
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xC2B);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xC38);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x1C) = ecx;
    ebx = 1;
    ecx = esp + 0x18;
    memory<u32>(esp + 0xDC) = 1;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xC62);
    edx = memory<u32>(eax);
    if (memory<u32>(edx + 0x3C) == 0) goto at66C37F;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658B50, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xC71);
    eax += 4;
    push(c, eax);
    ecx = esp + 0x34;
    enter(c, esp, game::exe::fn::menu::fn_5AAAF0, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xC7E);
    ecx = memory<u32>(eax + 4);
    ecx = memory<u32>(ecx);
    memory<u32>(esp + 0x1C) = ecx;
    ebx = 3;
    ecx = esp + 0x18;
    memory<u32>(esp + 0xDC) = 2;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x18) = eax;
    enter(c, esp, game::exe::fn::menu::fn_59FB60, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xCA8);
    edx = memory<u32>(eax);
    ecx = memory<u32>(edx + 0x3C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xCB6);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    memory<u8>(esp + 0x23) = u8(1);
    if (!zero) goto at66C384;
at66C37F:
    memory<u8>(esp + 0x23) = u8(0);
at66C384:
    if ((u8(ebx) & 2) == 0) goto at66C395;
    ecx = esp + 0x30;
    ebx &= 0xFFFFFFFDu;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xCD5);
at66C395:
    { const u8 result = u8(u8(ebx) & 1); zero = result == 0; }
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    if (zero) goto at66C3AE;
    ecx = esp + 0x54;
    enter(c, esp, game::exe::fn::other::fn_5A0B80, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xCEE);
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
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xD11);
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
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xD2B);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xD5C);  // HudSupportManager_SyncCursorIterators
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetCatalogEntryAtIndex, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xD63);  // HudSupportManager_GetCatalogEntryAtIndex
    { const u32 left = memory<u32>(esi + 0x164), right = 0, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x3A4) = eax;
    if (!zero) goto at66C440;
    ecx = esi;
    memory<u8>(esi + 0x2B0) = u8(1);
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_BuildLoadoutRing, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xD80);  // HudSupportManager_BuildLoadoutRing
at66C440:
    eax = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(eax + 0x54);
    ecx = memory<u32>(esi + 0x170);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xD97);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel + 0xD9E);  // HudSupportManager_LayoutNameLabel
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
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::shared::fn_66C46A + 0x23);  // STL_IntMap_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::fn_611C80, game::exe::fn::shared::fn_66C46A + 0x2A);
    if (u8(eax) == 0) goto at66C4CD;
    eax = memory<u32>(esi + 0x3A4);
    edx = memory<u32>(esi + 0x1CC);
    ebx = memory<u32>(edx);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::shared::fn_66C46A + 0x4D);  // STL_Map_Subscript_006171B0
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
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x7D);
    ecx = memory<u32>(esi + 0x3A4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x18);
    push(c, 6);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x8C);
    ecx = memory<u32>(esi + 0xF0);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    if (zero) goto at66C50D;
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x9F);
    push(c, 0);
    goto at66C513;
at66C50D:
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0xA7);
    push(c, 1);
at66C513:
    ecx = memory<u32>(esi + 0xF4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0xB6);
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    enter(c, esp, game::exe::fn::mission::supportPoints, game::exe::fn::shared::fn_66C46A + 0xC6);  // player_support_points_00946f00
    memory<float>(esp + 0x24) = float(fpu.pop());
    ecx = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(ecx + 0x18EC);
    enter(c, esp, game::exe::fn::units::highestPoints, game::exe::fn::shared::fn_66C46A + 0xDB);  // team_support_points_cap_00942130
    memory<float>(esp + 0x28) = float(fpu.pop());
    edx = memory<u32>(esi + 0x3A4);
    edi = memory<u32>(edx + 0x124);
    ecx = memory<u32>(game::exe::var::theGame);
    memory<u32>(esp + 0x18) = edi;
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0xFA);  // Game_GetEffectiveGameMode
    if (eax == 0) goto at66C67C;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0x10D);  // Game_GetEffectiveGameMode
    if (eax == 1) goto at66C67C;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0x121);  // Game_GetEffectiveGameMode
    if (eax == 2) goto at66C67C;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0x135);  // Game_GetEffectiveGameMode
    if (eax == 3) goto at66C67C;
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::session::gameMode, game::exe::fn::shared::fn_66C46A + 0x149);  // Game_GetEffectiveGameMode
    if (eax == 8) goto at66C67C;
    if (memory<u8>(esi + 0x66) != 0) goto at66C686;
    push(c, game::exe::var::text::ingame_sm_support);  // "ingame.sm_support"
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_66C46A + 0x16A);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0xE4) = 0xAu;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_66C46A + 0x183);  // GuiText_SetLocalisedSource
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x197);  // NativeString_DestroyStorage
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x1A2);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x1AC); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x18) = x1.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    eax = memory<u32>(ecx);
    eax = memory<u32>(eax + 0x58);
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x1CD);
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x1DC);
    ecx = memory<u32>(esi + 0x188);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x1EB);
    esi = memory<u32>(esi + 0x184);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x1FC);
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
    push(c, game::exe::var::text::ingame_sm_support);  // "ingame.sm_support"
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_66C46A + 0x22A);  // NativeString_Assign
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u32>(esp + 0xE4) = 3;
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_66C46A + 0x243);  // GuiText_SetLocalisedSource
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x257);  // NativeString_DestroyStorage
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x262);  // GuiWidget_GetSize
    { const u32 bits = memory<u32>(eax + 4); x0 = {}; x0.u[0] = bits; }
    { const u32 bits = memory<u32>(esi + 0x1AC); x1 = {}; x1.u[0] = bits; }
    ecx = memory<u32>(esi + 0x184);
    memory<u32>(esp + 0x18) = x1.u[0];
    memory<u32>(esp + 0x1C) = x0.u[0];
    edx = memory<u32>(ecx);
    edx = memory<u32>(edx + 0x58);
    eax = esp + 0x18;
    push(c, eax);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x28D);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x29C);
    ecx = memory<u32>(esi + 0x188);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x2AB);
    esi = memory<u32>(esi + 0x184);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x2BC);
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
    push(c, game::exe::var::text::ingame_sm_cost);  // " / |ingame.sm_cost|.: "
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_66C46A + 0x2E0);  // NativeString_Assign
    push(c, edi);
    ecx = esp + 0x34;
    memory<u32>(esp + 0xE0) = 4;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_66C46A + 0x2F5);  // NativeString_FromInt
    edi = eax;
    eax = truncated(memory<float>(esp + 0x24));
    push(c, eax);
    ecx = esp + 0x58;
    memory<u8>(esp + 0xE0) = u8(5);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::shared::fn_66C46A + 0x30F);  // NativeString_FromInt
    push(c, eax);
    edx = game::exe::var::text::ingame_sm_cp;  // "ingame.sm_cp|.: "
    ecx = esp + 0x7C;
    memory<u8>(esp + 0xE0) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::shared::fn_66C46A + 0x326);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x10;
    push(c, ecx);
    edx = esp + 0x64;
    setLow(ebx, 7);
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_66C46A + 0x340);  // NativeString_Concat
    push(c, edi);
    ecx = esp + 0x74;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xE4) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::shared::fn_66C46A + 0x355);  // NativeString_Concat
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xE4) = u8(9);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_66C46A + 0x36B);  // GuiText_SetLocalisedSource
    ecx = esp + 0x70;
    memory<u8>(esp + 0xDC) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x37C);  // NativeString_DestroyStorage
    ecx = esp + 0x60;
    memory<u8>(esp + 0xDC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x38C);  // NativeString_DestroyStorage
    ecx = esp + 0x78;
    memory<u8>(esp + 0xDC) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x39D);  // NativeString_DestroyStorage
    ecx = esp + 0x54;
    memory<u8>(esp + 0xDC) = u8(5);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x3AE);  // NativeString_DestroyStorage
    ecx = esp + 0x30;
    memory<u8>(esp + 0xDC) = u8(4);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x3BF);  // NativeString_DestroyStorage
    ecx = esp + 0x10;
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x3D3);  // NativeString_DestroyStorage
    fpu.push(memory<s32>(esp + 0x18));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    fpu.push(memory<float>(esp + 0x24));
    { const double left = fpu[0], right = fpu[1]; carry = !(left >= right); } fpu.drop();
     fpu.drop();
    if (carry) goto at66C914;
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x3F8);  // GuiWidget_GetSize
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
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x427);
    ecx = memory<u32>(esi + 0x188);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x432);  // GuiWidget_GetSize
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
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x465);
    ecx = memory<u32>(esi + 0x180);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 0);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x474);
    ecx = memory<u32>(esi + 0x184);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x483);
    esi = memory<u32>(esi + 0x188);
    edx = memory<u32>(esi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = esi;
    enter(c, esp, eax, game::exe::fn::shared::fn_66C46A + 0x494);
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
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::shared::fn_66C46A + 0x4BE);  // GuiWidget_GetSize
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
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x4ED);
    ecx = memory<u32>(esi + 0x180);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x4FC);
at66C966:
    ecx = memory<u32>(esi + 0x184);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x50B);
    esi = memory<u32>(esi + 0x188);
    eax = memory<u32>(esi);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    ecx = esi;
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x51C);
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
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_SyncCursorIterators, game::exe::fn::shared::fn_66C46A + 0x544);  // HudSupportManager_SyncCursorIterators
    edi = esi + 0x300;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::shared::fn_66C46A + 0x551);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x45u);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x55C);
    if (u8(eax) != 0) goto at66CB09;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::shared::fn_66C46A + 0x56B);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 9);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x576);
    if (u8(eax) != 0) goto at66CB09;
    ecx = edi;
    enter(c, esp, game::exe::fn::menu::fn_658A60, game::exe::fn::shared::fn_66C46A + 0x585);
    ecx = memory<u32>(eax);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x5C);
    push(c, 0x46u);
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x590);
    if (u8(eax) == 0) goto at66CC21;
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetCatalogEntryAtIndex, game::exe::fn::shared::fn_66C46A + 0x59F);  // HudSupportManager_GetCatalogEntryAtIndex
    ecx = memory<u32>(esi + 0x170);
    memory<u32>(esi + 0x3A4) = eax;
    eax = memory<u32>(eax + 0x54);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::shared::fn_66C46A + 0x5B6);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::shared::fn_66C46A + 0x5BD);  // HudSupportManager_LayoutNameLabel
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
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::shared::fn_66C46A + 0x5EC);  // STL_IntMap_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::fn_611C80, game::exe::fn::shared::fn_66C46A + 0x5F3);
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = memory<u32>(esi + 0x1CC);
    if (zero) goto at66CA96;
    edx = memory<u32>(esi + 0x3A4);
    ebx = memory<u32>(ecx);
    edx += 0x70u;
    push(c, edx);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::shared::fn_66C46A + 0x616);  // STL_Map_Subscript_006171B0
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
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x640);
    push(c, game::exe::var::text::ingame_sm_stock);  // "ingame.sm_stock|.: "
    ecx = esp + 0x48;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_66C46A + 0x64E);  // NativeString_Assign
    edi = eax;
    ebx = 0xDu;
    ecx = esi;
    memory<u32>(esp + 0xDC) = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetSelectedStockCount, game::exe::fn::shared::fn_66C46A + 0x663);  // HudSupportManager_GetSelectedStockCount
    push(c, eax);
    eax = esp + 0x6C;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::shared::fn_66C46A + 0x670);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xE4) = u8(0xEu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_66C46A + 0x686);  // GuiText_SetLocalisedSource
    ecx = esp + 0x68;
    memory<u8>(esp + 0xDC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x696);  // NativeString_DestroyStorage
    ecx = esp + 0x44;
    goto at66CC11;
at66CB09:
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetCatalogEntry2E4AtIndex, game::exe::fn::shared::fn_66C46A + 0x6A6);  // HudSupportManager_GetCatalogEntry2E4AtIndex
    ecx = memory<u32>(esi + 0x170);
    memory<u32>(esi + 0x2A0) = eax;
    eax = memory<u32>(eax + 0x54);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::shared::fn_66C46A + 0x6BD);  // GuiText_SetLocalisedCString
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_LayoutNameLabel, game::exe::fn::shared::fn_66C46A + 0x6C4);  // HudSupportManager_LayoutNameLabel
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
    enter(c, esp, game::exe::fn::other::STL_IntMap_Find, game::exe::fn::shared::fn_66C46A + 0x6F3);  // STL_IntMap_Find
    ecx = eax;
    enter(c, esp, game::exe::fn::menu::fn_611C80, game::exe::fn::shared::fn_66C46A + 0x6FA);
    if (u8(eax) == 0) goto at66CB9D;
    eax = memory<u32>(esi + 0x2A0);
    edx = memory<u32>(esi + 0x1CC);
    ebx = memory<u32>(edx);
    eax += 0x70u;
    push(c, eax);
    ecx = edi;
    ebx += 0x88u;
    enter(c, esp, game::exe::fn::script::STL_Map_Subscript_006171B0, game::exe::fn::shared::fn_66C46A + 0x71D);  // STL_Map_Subscript_006171B0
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
    enter(c, esp, edx, game::exe::fn::shared::fn_66C46A + 0x74D);
    push(c, game::exe::var::text::ingame_sm_stock);  // "ingame.sm_stock|.: "
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_66C46A + 0x75B);  // NativeString_Assign
    edi = eax;
    ebx = 0xBu;
    ecx = esi;
    memory<u32>(esp + 0xDC) = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_HudSupportManager_GetSelectedStockCount, game::exe::fn::shared::fn_66C46A + 0x770);  // HudSupportManager_GetSelectedStockCount
    push(c, eax);
    eax = esp + 0x34;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConcatInt, game::exe::fn::shared::fn_66C46A + 0x77D);  // NativeString_ConcatInt
    ecx = memory<u32>(esi + 0x1A8);
    push(c, 1);
    push(c, eax);
    memory<u8>(esp + 0xE4) = u8(0xCu);
    enter(c, esp, game::exe::fn::widget::setTextSource, game::exe::fn::shared::fn_66C46A + 0x793);  // GuiText_SetLocalisedSource
    ecx = esp + 0x30;
    memory<u8>(esp + 0xDC) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x7A3);  // NativeString_DestroyStorage
    ecx = esp + 0x54;
at66CC11:
    memory<u32>(esp + 0xDC) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::shared::fn_66C46A + 0x7B7);  // NativeString_DestroyStorage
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
    {s32(game::exe::fn::hud::BSP_HudSupportManager_RefreshInfoPanel), "auto_menu", "HudSupportManager_RefreshInfoPanel", enter_66B6C0},
};
const bool installed = install(rows);
}  // namespace
}
