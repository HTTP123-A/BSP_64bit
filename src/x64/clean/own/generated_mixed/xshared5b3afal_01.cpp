// xshared5b3afal_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared5b3afal_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared5b3afal {
namespace {
// 5B3AFA
// to be polished: plain form, because: plain form asked for
void enter_5B3AFA(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x8);
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x1D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B3B35;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::distance_A_Icon);  // "distance_A_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x38);  // _memcpy
    esp += 0xCu;
at5B3B35:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0xCu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x55);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xC8) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B3B78;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x77);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x7E);  // SizedStoragePool_ReturnBlock
at5B3B78:
    ecx = memory<u32>(esi + 0xC8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x8C);
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0xA1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B3BB9;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::distance_B_Icon);  // "distance_B_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0xBC);  // _memcpy
    esp += 0xCu;
at5B3BB9:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0xDu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0xD9);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xCC) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B3BFC;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0xFB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x102);  // SizedStoragePool_ReturnBlock
at5B3BFC:
    ecx = memory<u32>(esi + 0xCC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x110);
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x125);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B3C3D;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::map_corner_Icon);  // "map_corner_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x140);  // _memcpy
    esp += 0xCu;
at5B3C3D:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0xEu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x15D);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xD0) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B3C80;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x17F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x186);  // SizedStoragePool_ReturnBlock
at5B3C80:
    ecx = memory<u32>(esi + 0xD0);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x194);
    ebp = memory<u32>(esi + 0xDC);
    { const u32 left = memory<u32>(esi + 0xD8), right = ebp, result = u32(left - right); carry = left < right; zero = result == 0; }
    edi = esi + 0xD4;
    if (carry || zero) goto at5B3CA7;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5B3AFA + 0x1AD);  // LIBCRT_unmatched_00bf6713
at5B3CA7:
    eax = memory<u32>(edi + 4);
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x1C) = eax;
    if (carry || zero) goto at5B3CB8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5B3AFA + 0x1BE);  // LIBCRT_unmatched_00bf6713
at5B3CB8:
    eax = memory<u32>(esp + 0x1C);
    push(c, ebp);
    push(c, edi);
    push(c, eax);
    push(c, edi);
    ecx = esp + 0x34;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_5A0AC0, game::exe::fn::shared::fn_5B3AFA + 0x1D2);
    push(c, ebx);
    push(c, 0xBu);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::fn_5A5A80, game::exe::fn::shared::fn_5B3AFA + 0x1DC);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x1F1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at5B3D09;
    edx = memory<u32>(esp + 0x14);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::popup_FrameBox);  // "popup_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x20C);  // _memcpy
    esp += 0xCu;
at5B3D09:
    eax = memory<u32>(edi + 4);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = 0xFu;
    if (zero) goto at5B3D22;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B3D27;
at5B3D22:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5B3AFA + 0x22D);  // LIBCRT_unmatched_00bf6713
at5B3D27:
    ecx = memory<u32>(esi + 0x94);
    ebp = memory<u32>(edi + 4);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x242);  // GuiWidget_FindChildByName
    memory<u32>(ebp) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = 0xFFFFFFFFu;
    if (zero) goto at5B3D66;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x265);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x26C);  // SizedStoragePool_ReturnBlock
at5B3D66:
    eax = memory<u32>(edi + 4);
    if (eax == ebx) goto at5B3D77;
    ecx = memory<u32>(edi + 8);
    ecx -= eax;
    { const u32 old = u32(s32(ecx)); const u32 result = u32(u32(s32(ecx) >> 2)); ecx = result; zero = result == 0; }
    if (!zero) goto at5B3D7C;
at5B3D77:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::shared::fn_5B3AFA + 0x282);  // LIBCRT_unmatched_00bf6713
at5B3D7C:
    edx = memory<u32>(edi + 4);
    ecx = memory<u32>(edx);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x28F);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x2A4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B3DBC;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::select_Icon);  // "select_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x2BF);  // _memcpy
    esp += 0xCu;
at5B3DBC:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0x10u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x2DC);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xE4) = eax;
    eax = memory<u32>(esp + 0x20);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B3E02;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x301);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x308);  // SizedStoragePool_ReturnBlock
at5B3E02:
    ecx = memory<u32>(esi + 0xE4);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x316);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x32B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B3E43;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::target_Icon);  // "target_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x346);  // _memcpy
    esp += 0xCu;
at5B3E43:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0x11u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x363);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xE8) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B3E86;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x385);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x38C);  // SizedStoragePool_ReturnBlock
at5B3E86:
    ecx = memory<u32>(esi + 0xE8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x39A);
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x3AF);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B3EC7;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::mission_HL_Icon);  // "mission_HL_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x3CA);  // _memcpy
    esp += 0xCu;
at5B3EC7:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0x12u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x3E7);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xEC) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B3F0A;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x409);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x410);  // SizedStoragePool_ReturnBlock
at5B3F0A:
    ecx = memory<u32>(esi + 0xEC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x41E);
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x433);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B3F4B;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::filter_panel_Icon);  // "filter_panel_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x44E);  // _memcpy
    esp += 0xCu;
at5B3F4B:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0x13u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x46B);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x100) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B3F8E;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x48D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x494);  // SizedStoragePool_ReturnBlock
at5B3F8E:
    ecx = memory<u32>(esi + 0x100);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x4A2);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x4B7);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B3FCF;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::filter_item_Icon);  // "filter_item_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x4D2);  // _memcpy
    esp += 0xCu;
at5B3FCF:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0x14u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x4EF);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x104) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B4012;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x511);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x518);  // SizedStoragePool_ReturnBlock
at5B4012:
    ecx = memory<u32>(esi + 0x104);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x526);
    push(c, 1);
    push(c, 0x12u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x53B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B4053;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::filter_panel2_Icon);  // "filter_panel2_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x556);  // _memcpy
    esp += 0xCu;
at5B4053:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0x15u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x573);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x120) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B4096;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x595);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x59C);  // SizedStoragePool_ReturnBlock
at5B4096:
    ecx = memory<u32>(esi + 0x120);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x5AA);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x5BF);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B40D7;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::filter_Text);  // "filter_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x5DA);  // _memcpy
    esp += 0xCu;
at5B40D7:
    ecx = memory<u32>(esi + 0x94);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0x16u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x5F7);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x124) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B411A;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x619);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x620);  // SizedStoragePool_ReturnBlock
at5B411A:
    ecx = memory<u32>(esi + 0x124);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x62E);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x643);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B415B;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::map_class_Icon);  // "map_class_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x65E);  // _memcpy
    esp += 0xCu;
at5B415B:
    ecx = memory<u32>(esi + 0x90);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x44) = 0x17u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_5B3AFA + 0x67B);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0xAC) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B419E;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x69D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x6A4);  // SizedStoragePool_ReturnBlock
at5B419E:
    ecx = memory<u32>(esi + 0xAC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x6B2);
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x40);
    enter(c, esp, game::exe::fn::hud::BSP_InGameHud_GetControlledUnit, game::exe::fn::shared::fn_5B3AFA + 0x6BF);  // InGameHud_GetControlledUnit
    if (eax == 0) goto at5B420B;
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x40);
    enter(c, esp, game::exe::fn::hud::BSP_InGameHud_GetControlledUnit, game::exe::fn::shared::fn_5B3AFA + 0x6D1);  // InGameHud_GetControlledUnit
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0xC4);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x6E2);
    fpu.push(memory<float>(eax));
    memory<float>(esi + 0x54C) = float(fpu.pop());
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x40);
    enter(c, esp, game::exe::fn::hud::BSP_InGameHud_GetControlledUnit, game::exe::fn::shared::fn_5B3AFA + 0x6F7);  // InGameHud_GetControlledUnit
    edx = memory<u32>(eax);
    edx = memory<u32>(edx + 0xC4);
    ecx = esp + 0x24;
    push(c, ecx);
    ecx = eax;
    enter(c, esp, edx, game::exe::fn::shared::fn_5B3AFA + 0x708);
    fpu.push(memory<float>(eax + 8));
    memory<float>(esi + 0x550) = float(fpu.pop());
at5B420B:
    fpu.push(memory<float>(esi + 0x54C));
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CE3800); x0 = {}; x0.u[0] = bits; }
    memory<float>(esi + 0x554) = float(fpu.pop());
    esp -= 8;
    fpu.push(memory<float>(esi + 0x550));
    eax = esp;
    memory<float>(esi + 0x558) = float(fpu.pop());
    memory<u32>(esp + 0x24) = esp;
    memory<u32>(eax) = x0.u[0];
    memory<u32>(eax + 4) = x0.u[0];
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::shared::fn_5B3AFA + 0x748);  // GuiManager_GetOrCreate
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiManager_SetCursorPosition, game::exe::fn::shared::fn_5B3AFA + 0x74F);  // GuiManager_SetCursorPosition
    eax = memory<u32>(game::exe::var::theGame);
    memory<u8>(eax + 0x19C4) = u8(1);
    ecx = esi;
    memory<u32>(esi + 0x520) = ebx;
    memory<u32>(esi + 0x530) = ebx;
    memory<u32>(esi + 0x52C) = ebx;
    memory<u32>(esi + 0x538) = ebx;
    memory<u32>(esi + 0x534) = ebx;
    memory<u8>(esi + 0x528) = u8(u8(ebx));
    memory<u32>(esi + 0x524) = ebx;
    enter(c, esp, game::exe::fn::hud::BSP_HudMapScreen_LoadBackground, game::exe::fn::shared::fn_5B3AFA + 0x78C);  // HudMapScreen_LoadBackground
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xC8);
    enter(c, esp, game::exe::fn::hud::BSP_HudCounters_HideUnderScreen54, game::exe::fn::shared::fn_5B3AFA + 0x79D);  // HudCounters_HideUnderScreen54
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::shared::fn_5B3AFA + 0x7A2);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_AwardTracker_FinishActiveHint, game::exe::fn::shared::fn_5B3AFA + 0x7A9);  // AwardTracker_FinishActiveHint
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0xA8);
    enter(c, esp, game::exe::fn::hudHintsScreen::dismiss, game::exe::fn::shared::fn_5B3AFA + 0x7BA);  // HudHintsScreen_Dismiss
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x7CF);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at5B42E7;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::MAP1STUSE);  // "MAP1STUSE"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x7EA);  // _memcpy
    esp += 0xCu;
at5B42E7:
    memory<u32>(esp + 0x3C) = 0x18u;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::shared::fn_5B3AFA + 0x7FA);  // AwardTracker_GetSingleton
    edx = esp + 0x1C;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::hasHintBeenShown, game::exe::fn::shared::fn_5B3AFA + 0x806);  // AwardTracker_HasHintBeenShown
    memory<u8>(esp + 0x13) = u8(u8(eax));
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B4327;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x826);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x82D);  // SizedStoragePool_ReturnBlock
at5B4327:
    { const u8 left = memory<u8>(esp + 0x13), right = u8(ebx), result = u8(left - right); zero = result == 0; }
    ecx = esp + 0x24;
    if (zero) goto at5B436E;
    push(c, game::exe::var::text::MAPPERMANENT);  // "MAPPERMANENT"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_5B3AFA + 0x841);  // NativeString_Assign
    push(c, ebx);
    eax = esp + 0x28;
    push(c, eax);
    memory<u32>(esp + 0x44) = 0x19u;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::shared::fn_5B3AFA + 0x854);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::shared::fn_5B3AFA + 0x85B);  // AwardTracker_TriggerHint
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B43B5;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    goto at5B43A9;
at5B436E:
    push(c, game::exe::var::text::MAP1STUSE);  // "MAP1STUSE"
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::shared::fn_5B3AFA + 0x87E);  // NativeString_Assign
    push(c, ebx);
    ecx = esp + 0x28;
    push(c, ecx);
    memory<u32>(esp + 0x44) = 0x1Au;
    enter(c, esp, game::exe::fn::hud::awards, game::exe::fn::shared::fn_5B3AFA + 0x891);  // AwardTracker_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::awardTracker::triggerHint, game::exe::fn::shared::fn_5B3AFA + 0x898);  // AwardTracker_TriggerHint
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = edi;
    if (zero) goto at5B43B5;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
at5B43A9:
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x8B4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x8BB);  // SizedStoragePool_ReturnBlock
at5B43B5:
    ecx = memory<u32>(game::exe::var::hotScene::detailOptions);
    enter(c, esp, game::exe::fn::render::BSP_TerrainRenderObject_GetField3C_Provisional, game::exe::fn::shared::fn_5B3AFA + 0x8C6);  // TerrainRenderObject_GetField3C_Provisional
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esi + 0x56C) = eax;
    if (zero) goto at5B455B;
    edi = memory<u32>(eax + 0xC);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1C) = edi;
    if (zero) goto at5B4528;
    ecx = ecx;
at5B43E0:
    ecx = edi;
    enter(c, esp, game::exe::fn::node::nameOf, game::exe::fn::shared::fn_5B3AFA + 0x8ED);  // Node_GetNameHeader
    eax = memory<u32>(eax + 4);
    if (eax == ebx) goto at5B4519;
    push(c, game::exe::var::text::Terrain_Visibility_Group);  // "Terrain Visibility Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::shared::fn_5B3AFA + 0x903);  // __stricmp
    esp += 8;
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == u8(ebx)) goto at5B4519;
    edi = memory<u32>(edi + 0x34);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x14) = edi;
    if (zero) goto at5B44D7;
    esp = esp;
at5B4420:
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebx;
    memory<u32>(esp + 0x30) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_5B3AFA + 0x93B);  // NativeString_Resize
    edi = memory<u32>(esp + 0x28);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x24);
    if (zero) goto at5B4453;
    edx = ebp + 1;
    push(c, edx);
    push(c, game::exe::var::text::BushGroup);  // "BushGroup"
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_5B3AFA + 0x956);  // _memcpy
    esp += 0xCu;
at5B4453:
    ecx = memory<u32>(esp + 0x14);
    memory<u32>(esp + 0x3C) = 0x1Bu;
    enter(c, esp, game::exe::fn::node::nameOf, game::exe::fn::shared::fn_5B3AFA + 0x96A);  // Node_GetNameHeader
    if (memory<u32>(eax) != ebx) goto at5B4470;
    eax = ebp;
    { const u32 old = eax, result = u32(0 - old); eax = result; carry = old != 0; }
    eax = carry ? 0xFFFFFFFFu : 0;
    goto at5B4488;
at5B4470:
    if (ebp != ebx) goto at5B447B;
    eax = 1;
    goto at5B4488;
at5B447B:
    eax = memory<u32>(eax + 4);
    push(c, edi);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::shared::fn_5B3AFA + 0x98B);  // __stricmp
    esp += 8;
at5B4488:
    memory<u8>(esp + 0x13) = u8((eax != ebx) ? 1 : 0);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x3C) = 0xFFFFFFFFu;
    if (zero) goto at5B44AE;
    push(c, 1);
    ebp += 1;
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_5B3AFA + 0x9AD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_5B3AFA + 0x9B4);  // SizedStoragePool_ReturnBlock
at5B44AE:
    if (memory<u8>(esp + 0x13) == u8(ebx)) goto at5B44C4;
    fpu.push(0.0);
    push(c, ebx);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = memory<u32>(esp + 0x1C);
    enter(c, esp, game::exe::fn::node::setVisibility, game::exe::fn::shared::fn_5B3AFA + 0x9CA);  // SceneNode_SetVisibilityFactor
at5B44C4:
    ecx = memory<u32>(esp + 0x14);
    eax = memory<u32>(ecx + 0x3C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x14) = eax;
    if (!zero) goto at5B4420;
at5B44D7:
    eax = memory<u32>(esi + 0x578);
    { const u32 left = memory<u32>(esi + 0x574), right = eax, result = u32(left - right); zero = result == 0; }
    edi = esi + 0x570;
    if (!zero) goto at5B44FF;
    eax += eax;
    if (s32(eax) > 1) goto at5B44F7;
    eax = 1;
at5B44F7:
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_PointerArray_Reserve, game::exe::fn::shared::fn_5B3AFA + 0xA05);  // PointerArray_Reserve
at5B44FF:
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(edi);
    eax = eax + edx * 4;
    if (eax == ebx) goto at5B4511;
    ecx = memory<u32>(esp + 0x1C);
    memory<u32>(eax) = ecx;
at5B4511:
    memory<u32>(edi + 4) += 1;
    edi = memory<u32>(esp + 0x1C);
at5B4519:
    edi = memory<u32>(edi + 0x3C);
    { const u32 left = edi, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x1C) = edi;
    if (!zero) goto at5B43E0;
at5B4528:
    edi = 0;
    if (s32(memory<u32>(esi + 0x574)) <= s32(ebx)) goto at5B454F;
at5B4532:
    edx = memory<u32>(esi + 0xC);
    eax = memory<u32>(esi + 0x570);
    ecx = memory<u32>(eax + edi * 4);
    push(c, edx);
    enter(c, esp, game::exe::fn::ship::initModel, game::exe::fn::shared::fn_5B3AFA + 0xA4A);  // Node_PropagateRootRegistration
    edi += 1;
    if (s32(edi) < s32(memory<u32>(esi + 0x574))) goto at5B4532;
at5B454F:
    push(c, ebx);
    ecx = esi + 0x570;
    enter(c, esp, game::exe::fn::other::BSP_PointerArray_Resize, game::exe::fn::shared::fn_5B3AFA + 0xA61);  // PointerArray_Resize
at5B455B:
    x0 = {};
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(esi + 0x12C) = x0.u[0];
    memory<u32>(esi + 0x58C) = x0.u[0];
    memory<u32>(esi + 0x590) = x0.u[0];
    memory<u32>(esi + 0x594) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    memory<u8>(esi + 0x598) = u8(1);
    memory<u32>(esi + 0x59C) = ebx;
    memory<u32>(esi + 0x60C) = x0.u[0];
    memory<u32>(esi + 0x610) = ebx;
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 5C81F0
// to be polished: plain form, because: plain form asked for
void enter_5C81F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &arg1 = memory<u32>(entry + 4), &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC);
    u32 &word10 = memory<u32>(entry - 0x10), &word14 = memory<u32>(entry - 0x14), &word18 = memory<u32>(entry - 0x18), &word1C = memory<u32>(entry - 0x1C);
    u32 &word20 = memory<u32>(entry - 0x20), &word24 = memory<u32>(entry - 0x24), &word28 = memory<u32>(entry - 0x28), &word2C = memory<u32>(entry - 0x2C);
    u32 &word30 = memory<u32>(entry - 0x30), &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_MissionRecord_CopyConstruct_Provisional;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word10 = ecx;
    word14 = ebx;
    word18 = ebp;
    word1C = esi;
    esi = ecx;
    word20 = edi;
    edi = arg1;
    ebx = 0;
    { const u32 left = esi, right = edi, result = u32(left - right); zero = result == 0; }
    word10 = esi;
    memory<u32>(esi) = ebx;
    memory<u32>(esi + 4) = ebx;
    if (zero) goto at5C8240;
    eax = memory<u32>(edi);
    word24 = 1;
    word28 = eax;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x39);  // NativeString_Resize
    if (memory<u32>(edi) == ebx) goto at5C8240;
    eax = memory<u32>(esi);
    ecx = memory<u32>(esi + 4);
    word24 = eax;
    eax = memory<u32>(edi + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x4D);  // _memcpy
at5C8240:
    word4 = ebx;
    ebx = esi + 8;
    ebp = edi + 8;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8281;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x78);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8281;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x8E);  // _memcpy
at5C8281:
    ebx = esi + 0x10;
    ebp = edi + 0x10;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(1);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C82C3;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0xBA);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C82C3;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebx + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0xD0);  // _memcpy
at5C82C3:
    ebx = esi + 0x18;
    ebp = edi + 0x18;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(2);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8305;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0xFC);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8305;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebx + 4);
    word24 = eax;
    eax = memory<u32>(ebp + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x112);  // _memcpy
at5C8305:
    ebx = esi + 0x20;
    ebp = edi + 0x20;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(3);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8347;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x13E);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8347;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x154);  // _memcpy
at5C8347:
    ebx = esi + 0x28;
    ebp = edi + 0x28;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(4);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8389;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x180);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8389;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebx + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x196);  // _memcpy
at5C8389:
    ebx = esi + 0x30;
    ebp = edi + 0x30;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(5);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C83CB;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x1C2);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C83CB;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebx + 4);
    word24 = eax;
    eax = memory<u32>(ebp + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x1D8);  // _memcpy
at5C83CB:
    ebx = esi + 0x38;
    ebp = edi + 0x38;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(6);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C840D;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x204);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C840D;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x21A);  // _memcpy
at5C840D:
    ebx = esi + 0x40;
    ebp = edi + 0x40;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(7);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C844F;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x246);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C844F;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebx + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x25C);  // _memcpy
at5C844F:
    ebx = esi + 0x48;
    ebp = edi + 0x48;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(8);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8491;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x288);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8491;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebx + 4);
    word24 = eax;
    eax = memory<u32>(ebp + 4);
    word28 = eax;
    word2C = ecx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x29E);  // _memcpy
at5C8491:
    ebx = esi + 0x50;
    ebp = edi + 0x50;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(9);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C84D3;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x2CA);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C84D3;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x2E0);  // _memcpy
at5C84D3:
    ebx = esi + 0x58;
    ebp = edi + 0x58;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xAu);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C8515;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x30C);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C8515;
    eax = memory<u32>(ebx);
    ecx = memory<u32>(ebp + 4);
    edx = memory<u32>(ebx + 4);
    word24 = eax;
    word28 = ecx;
    word2C = edx;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x322);  // _memcpy
at5C8515:
    eax = memory<u32>(edi + 0x60);
    memory<u32>(esi + 0x60) = eax;
    ecx = memory<u32>(edi + 0x64);
    memory<u32>(esi + 0x64) = ecx;
    edx = memory<u32>(edi + 0x68);
    memory<u32>(esi + 0x68) = edx;
    fpu.push(memory<float>(edi + 0x6C));
    memory<float>(esi + 0x6C) = float(fpu.pop());
    eax = edi + 0x78;
    fpu.push(memory<float>(edi + 0x70));
    word24 = eax;
    memory<float>(esi + 0x70) = float(fpu.pop());
    ecx = esi + 0x78;
    fpu.push(memory<float>(edi + 0x74));
    part<u8>(word4, 0) = u8(0xBu);
    memory<float>(esi + 0x74) = float(fpu.pop());
    enter(c, entry - 0x24, game::exe::fn::other::STL_CheckedNativeStringVector_CopyConstruct_0055, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x35A);  // STL_CheckedNativeStringVector_CopyConstruct_00557BC0
    ecx = edi + 0x88;
    word24 = ecx;
    ecx = esi + 0x88;
    part<u8>(word4, 0) = u8(0xCu);
    enter(c, entry - 0x24, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x371);  // STL_CheckedDwordVector_CopyConstruct_004F6210
    ebx = esi + 0x98;
    ebp = edi + 0x98;
    { const u32 left = ebx, right = ebp, result = u32(left - right); zero = result == 0; }
    part<u8>(word4, 0) = u8(0xDu);
    memory<u32>(ebx) = 0;
    memory<u32>(ebx + 4) = 0;
    if (zero) goto at5C85A9;
    eax = memory<u32>(ebp);
    word24 = 1;
    word28 = eax;
    ecx = ebx;
    enter(c, entry - 0x28, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x3A0);  // NativeString_Resize
    if (memory<u32>(ebp) == 0) goto at5C85A9;
    eax = memory<u32>(ebx);
    edx = memory<u32>(ebp + 4);
    word24 = eax;
    eax = memory<u32>(ebx + 4);
    word28 = edx;
    word2C = eax;
    enter(c, entry - 0x2C, game::exe::fn::other::memcpy, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x3B6);  // _memcpy
at5C85A9:
    memory<u32>(esi + 0xA0) = 0;
    eax = memory<u32>(edi + 0xA0);
    if (eax == 0) goto at5C85CD;
    memory<u32>(esi + 0xA0) = eax;
    eax += 4;
    word24 = eax;
    enter(c, entry - 0x24, memory<u32>(game::exe::var::imports::interlockedIncrement), game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x3DD);
at5C85CD:
    ecx = memory<u32>(edi + 0xA4);
    memory<u32>(esi + 0xA4) = ecx;
    edx = memory<u32>(edi + 0xA8);
    word24 = game::exe::fn::script::BSP_MissionSideBlock_Destruct;
    memory<u32>(esi + 0xA8) = edx;
    eax = memory<u32>(edi + 0xAC);
    word28 = game::exe::fn::script::BSP_MissionSideBlock_CopyConstruct;
    memory<u32>(esi + 0xAC) = eax;
    ecx = memory<u32>(edi + 0xB0);
    word2C = 2;
    word30 = 0x154u;
    memory<u32>(esi + 0xB0) = ecx;
    edx = memory<u32>(edi + 0xB4);
    eax = edi + 0xB8;
    word34 = eax;
    ecx = esi + 0xB8;
    word38 = ecx;
    part<u8>(word4, 0) = u8(0xFu);
    memory<u32>(esi + 0xB4) = edx;
    enter(c, entry - 0x38, game::exe::fn::other::fn_BF9A96, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x442);
    setLow(edx, memory<u8>(edi + 0x360));
    memory<u8>(esi + 0x360) = u8(u8(edx));
    fpu.push(memory<float>(edi + 0x364));
    memory<float>(esi + 0x364) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x368));
    memory<float>(esi + 0x368) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x36C));
    memory<float>(esi + 0x36C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x370));
    memory<float>(esi + 0x370) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x374));
    memory<float>(esi + 0x374) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x378));
    memory<float>(esi + 0x378) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x37C));
    memory<float>(esi + 0x37C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x380));
    memory<float>(esi + 0x380) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x384));
    memory<float>(esi + 0x384) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x388));
    memory<float>(esi + 0x388) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x38C));
    memory<float>(esi + 0x38C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x390));
    memory<float>(esi + 0x390) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x394));
    memory<float>(esi + 0x394) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x398));
    memory<float>(esi + 0x398) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x39C));
    memory<float>(esi + 0x39C) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3A0));
    memory<float>(esi + 0x3A0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3A4));
    memory<float>(esi + 0x3A4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3A8));
    memory<float>(esi + 0x3A8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3AC));
    memory<float>(esi + 0x3AC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3B0));
    memory<float>(esi + 0x3B0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3B4));
    memory<float>(esi + 0x3B4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3B8));
    memory<float>(esi + 0x3B8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3BC));
    memory<float>(esi + 0x3BC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C0));
    memory<float>(esi + 0x3C0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C4));
    memory<float>(esi + 0x3C4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3C8));
    memory<float>(esi + 0x3C8) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3CC));
    memory<float>(esi + 0x3CC) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3D0));
    memory<float>(esi + 0x3D0) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3D4));
    memory<float>(esi + 0x3D4) = float(fpu.pop());
    fpu.push(memory<float>(edi + 0x3D8));
    edi += 0x428u;
    memory<float>(esi + 0x3D8) = float(fpu.pop());
    word24 = edi;
    fpu.push(memory<float>(edi - 0x4C));
    ecx = esi + 0x428;
    memory<float>(esi + 0x3DC) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x48));
    memory<float>(esi + 0x3E0) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x44));
    memory<float>(esi + 0x3E4) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x40));
    memory<float>(esi + 0x3E8) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x3C));
    memory<float>(esi + 0x3EC) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x38));
    memory<float>(esi + 0x3F0) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x34));
    memory<float>(esi + 0x3F4) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x30));
    memory<float>(esi + 0x3F8) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x2C));
    memory<float>(esi + 0x3FC) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x28));
    memory<float>(esi + 0x400) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x24));
    memory<float>(esi + 0x404) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x20));
    memory<float>(esi + 0x408) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x1C));
    memory<float>(esi + 0x40C) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x18));
    memory<float>(esi + 0x410) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x14));
    memory<float>(esi + 0x414) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0x10));
    memory<float>(esi + 0x418) = float(fpu.pop());
    fpu.push(memory<float>(edi - 0xC));
    memory<float>(esi + 0x41C) = float(fpu.pop());
    fpu.push(memory<float>(edi - 8));
    memory<float>(esi + 0x420) = float(fpu.pop());
    setLow(eax, memory<u8>(edi - 4));
    memory<u8>(esi + 0x424) = u8(u8(eax));
    enter(c, entry - 0x24, game::exe::fn::other::fn_5C69A0, game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional + 0x673);
    ecx = wordC;
    edi = word20;
    eax = esi;
    esi = word1C;
    ebp = word18;
    ebx = word14;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 8; return;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::shared::fn_5B3AFA), "auto_mixed", "sub_5B3AFA", enter_5B3AFA},
    {s32(game::exe::fn::script::BSP_MissionRecord_CopyConstruct_Provisional), "auto_mixed", "MissionRecord_CopyConstruct_Provisional", enter_5C81F0},
};
const bool installed = install(rows);
}  // namespace
}
