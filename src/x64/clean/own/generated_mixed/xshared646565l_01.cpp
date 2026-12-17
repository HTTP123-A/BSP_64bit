// xshared646565l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared646565l_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xshared646565l {
namespace {
// 65D220
// to be polished: plain form, because: plain form asked for
void enter_65D220(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_HudSupportManager_RebindSlots);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x8Cu;
    push(c, ebx);
    push(c, ebp);
    ebx = ecx;
    ecx = memory<u32>(ebx + 0x138);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, esi);
    push(c, edi);
    push(c, 1);
    memory<u32>(esp + 0x64) = ebx;
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x3A);
    { const u32 bits = memory<u32>(ebx + 0x2A8); x0 = {}; x0.u[0] = bits; }
    memory<u32>(esp + 0x14) = x0.u[0];
    esi = ebx + 0x9C;
    memory<u32>(esp + 0x7C) = 4;
    edi = 0;
    goto at65D282;
at65D280:
    ebx = ecx;
at65D282:
    ecx = memory<u32>(ebx + 0x138);
    push(c, edi);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x6E);  // GuiWidget_CloneSubtree
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x38;
    memory<u32>(esi - 0x20) = eax;
    memory<u32>(esp + 0x38) = edi;
    memory<u32>(esp + 0x3C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x86);  // NativeString_Resize
    eax = memory<u32>(esp + 0x34);
    if (eax == edi) goto at65D2C4;
    ecx = memory<u32>(esp + 0x30);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_L_Icon);  // "icon_L_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0xA1);  // _memcpy
    esp += 0xCu;
at65D2C4:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x34;
    push(c, edx);
    memory<u32>(esp + 0xAC) = edi;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0xBA);  // GuiWidget_FindChildByName
    memory<u32>(esi - 0x10) = eax;
    eax = memory<u32>(esp + 0x34);
    ebp |= 0xFFFFFFFFu;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D306;
    ecx = memory<u32>(esp + 0x30);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0xDF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0xE6);  // SizedStoragePool_ReturnBlock
at65D306:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x74;
    memory<u32>(esp + 0x74) = edi;
    memory<u32>(esp + 0x78) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0xFB);  // NativeString_Resize
    eax = memory<u32>(esp + 0x70);
    if (eax == edi) goto at65D339;
    ecx = memory<u32>(esp + 0x6C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::circle_HL_Icon);  // "circle_HL_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x116);  // _memcpy
    esp += 0xCu;
at65D339:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x70;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 1;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x133);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x30) = eax;
    eax = memory<u32>(esp + 0x70);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D37C;
    ecx = memory<u32>(esp + 0x6C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x155);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x15C);  // SizedStoragePool_ReturnBlock
at65D37C:
    ecx = memory<u32>(esi + 0x30);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x167);
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x48;
    memory<u32>(esp + 0x48) = edi;
    memory<u32>(esp + 0x4C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x17C);  // NativeString_Resize
    eax = memory<u32>(esp + 0x44);
    if (eax == edi) goto at65D3BA;
    ecx = memory<u32>(esp + 0x40);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::circle_small_01_Group);  // "circle_small_01_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x197);  // _memcpy
    esp += 0xCu;
at65D3BA:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x44;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 2;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x1B4);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x6C) = eax;
    eax = memory<u32>(esp + 0x44);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D3FD;
    ecx = memory<u32>(esp + 0x40);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x1D6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x1DD);  // SizedStoragePool_ReturnBlock
at65D3FD:
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x6C) = edi;
    memory<u32>(esp + 0x70) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x1F2);  // NativeString_Resize
    eax = memory<u32>(esp + 0x68);
    if (eax == edi) goto at65D430;
    ecx = memory<u32>(esp + 0x64);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::circle_small_02_Group);  // "circle_small_02_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x20D);  // _memcpy
    esp += 0xCu;
at65D430:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x68;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 3;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x22A);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x7C) = eax;
    eax = memory<u32>(esp + 0x68);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D473;
    ecx = memory<u32>(esp + 0x64);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x24C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x253);  // SizedStoragePool_ReturnBlock
at65D473:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x58;
    memory<u32>(esp + 0x58) = edi;
    memory<u32>(esp + 0x5C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x268);  // NativeString_Resize
    eax = memory<u32>(esp + 0x54);
    if (eax == edi) goto at65D4A6;
    ecx = memory<u32>(esp + 0x50);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::number_Text);  // "number_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x283);  // _memcpy
    esp += 0xCu;
at65D4A6:
    ecx = memory<u32>(esi - 0x10);
    push(c, 1);
    edx = esp + 0x54;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 4;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x2A0);  // GuiWidget_FindChildByName
    memory<u32>(esi) = eax;
    eax = memory<u32>(esp + 0x54);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D4E8;
    ecx = memory<u32>(esp + 0x50);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x2C1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x2C8);  // SizedStoragePool_ReturnBlock
at65D4E8:
    ecx = memory<u32>(esi);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x2D2);
    ecx = memory<u32>(esi + 0x6C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x2DD);
    ecx = memory<u32>(esi + 0x7C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x2E8);
    fpu.push(memory<float>(ebx + 0x2A4));
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x14));
    ecx = memory<u32>(esi - 0x20);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    memory<float>(esp + 0x10) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x308);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x6C);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x2A4));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x328);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi + 0x7C);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x2A4));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x348);
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esi - 0x10);
    fpu[0] = fpu.sub(fpu[0], memory<float>(ebx + 0x2A4));
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x368);
    ecx = memory<u32>(ebx + 0x138);
    push(c, edi);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x374);  // GuiWidget_CloneSubtree
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x20;
    memory<u32>(esi + 0x10) = eax;
    memory<u32>(esp + 0x20) = edi;
    memory<u32>(esp + 0x24) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x38C);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == edi) goto at65D5CA;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::circle_small_01_Group);  // "circle_small_01_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x3A7);  // _memcpy
    esp += 0xCu;
at65D5CA:
    ecx = memory<u32>(esi + 0x10);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 5;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x3C4);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x3CE);
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D614;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x3ED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x3F4);  // SizedStoragePool_ReturnBlock
at65D614:
    push(c, 1);
    push(c, 0x15u);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = edi;
    memory<u32>(esp + 0x2C) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x409);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == edi) goto at65D647;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::circle_small_02_Group);  // "circle_small_02_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x424);  // _memcpy
    esp += 0xCu;
at65D647:
    ecx = memory<u32>(esi + 0x10);
    push(c, 1);
    edx = esp + 0x24;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 6;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x441);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x44B);
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D691;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x46A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x471);  // SizedStoragePool_ReturnBlock
at65D691:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x30;
    memory<u32>(esp + 0x30) = edi;
    memory<u32>(esp + 0x34) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x486);  // NativeString_Resize
    eax = memory<u32>(esp + 0x2C);
    if (eax == edi) goto at65D6C4;
    ecx = memory<u32>(esp + 0x28);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::icon_L_Icon);  // "icon_L_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x4A1);  // _memcpy
    esp += 0xCu;
at65D6C4:
    ecx = memory<u32>(esi + 0x10);
    push(c, 1);
    edx = esp + 0x2C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 7;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x4BE);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x20) = eax;
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D707;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x4E0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x4E7);  // SizedStoragePool_ReturnBlock
at65D707:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x40;
    memory<u32>(esp + 0x40) = edi;
    memory<u32>(esp + 0x44) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x4FC);  // NativeString_Resize
    eax = memory<u32>(esp + 0x3C);
    if (eax == edi) goto at65D73A;
    ecx = memory<u32>(esp + 0x38);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::number_Text);  // "number_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x517);  // _memcpy
    esp += 0xCu;
at65D73A:
    ecx = memory<u32>(esi + 0x20);
    push(c, 1);
    edx = esp + 0x3C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 8;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x534);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x53E);
    eax = memory<u32>(esp + 0x3C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D784;
    ecx = memory<u32>(esp + 0x38);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x55D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x564);  // SizedStoragePool_ReturnBlock
at65D784:
    fpu.push(memory<float>(ebx + 0x2A4));
    ecx = memory<u32>(esi + 0x10);
    fpu[0] = fpu.add(fpu[0], memory<float>(esp + 0x14));
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x584);
    fpu.push(memory<float>(ebx + 0x2A4));
    ecx = memory<u32>(esi + 0x20);
    edx = memory<u32>(ecx);
    fpu[0] = -fpu[0];
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x14));
    eax = memory<u32>(edx + 0x44);
    push(c, ecx);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x5A6);
    ecx = memory<u32>(esi + 0x20);
    fpu.push(1.0);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x88);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    push(c, edi);
    push(c, 3);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x5BC);
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x50;
    memory<u32>(esp + 0x50) = edi;
    memory<u32>(esp + 0x54) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x5D1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x4C);
    if (eax == edi) goto at65D80F;
    ecx = memory<u32>(esp + 0x48);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::circle_HL_Icon);  // "circle_HL_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x5EC);  // _memcpy
    esp += 0xCu;
at65D80F:
    ecx = memory<u32>(esi + 0x10);
    push(c, 1);
    edx = esp + 0x4C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 9;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x609);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x40) = eax;
    eax = memory<u32>(esp + 0x4C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D852;
    ecx = memory<u32>(esp + 0x48);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x62B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x632);  // SizedStoragePool_ReturnBlock
at65D852:
    ecx = memory<u32>(esi + 0x40);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x63D);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x60;
    memory<u32>(esp + 0x60) = edi;
    memory<u32>(esp + 0x64) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x652);  // NativeString_Resize
    eax = memory<u32>(esp + 0x5C);
    if (eax == edi) goto at65D890;
    ecx = memory<u32>(esp + 0x58);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::number_Text);  // "number_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x66D);  // _memcpy
    esp += 0xCu;
at65D890:
    ecx = memory<u32>(esi + 0x20);
    push(c, 1);
    edx = esp + 0x5C;
    push(c, edx);
    memory<u32>(esp + 0xAC) = 0xAu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x68A);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x694);
    eax = memory<u32>(esp + 0x5C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = ebp;
    if (zero) goto at65D8DA;
    ecx = memory<u32>(esp + 0x58);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x6B3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x6BA);  // SizedStoragePool_ReturnBlock
at65D8DA:
    ebx = 0;
at65D8DC:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x7C;
    memory<u32>(esp + 0x7C) = edi;
    memory<u32>(esp + 0x80) = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x6D4);  // NativeString_Resize
    ebp = memory<u32>(esp + 0x78);
    if (ebp == edi) goto at65D912;
    ecx = memory<u32>(esp + 0x74);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Section);  // "_Section"
    push(c, ebp);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x6EF);  // _memcpy
    esp += 0xCu;
at65D912:
    push(c, ebx);
    ecx = esp + 0x94;
    memory<u32>(esp + 0xA8) = 0xBu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x70A);  // NativeString_FromInt
    push(c, eax);
    edx = game::exe::var::text::circle_full;  // "circle_full_"
    ecx = esp + 0x8C;
    memory<u8>(esp + 0xA8) = u8(0xCu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x724);  // NativeString_ConstructPrefixedHeader
    edx = esp + 0x74;
    push(c, edx);
    ecx = esp + 0x84;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0xAC) = u8(0xDu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x740);  // NativeString_Concat
    eax = memory<u32>(esp + 0x8C);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xA4) = u8(0xFu);
    if (zero) goto at65D98D;
    ecx = memory<u32>(esp + 0x88);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x766);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x76D);  // SizedStoragePool_ReturnBlock
at65D98D:
    ecx = memory<u32>(esp + 0x94);
    { const u32 left = ecx, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xA4) = u8(0x10u);
    if (zero) goto at65D9BA;
    eax = memory<u32>(esp + 0x90);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x793);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x79A);  // SizedStoragePool_ReturnBlock
at65D9BA:
    { const u32 left = ebp, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0xA4) = u8(0x11u);
    if (zero) goto at65D9DD;
    eax = memory<u32>(esp + 0x74);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ebp);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x7B6);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x7BD);  // SizedStoragePool_ReturnBlock
at65D9DD:
    ecx = memory<u32>(esi - 0x20);
    push(c, 1);
    edx = esp + 0x84;
    push(c, edx);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x7CF);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x7D9);
    push(c, 1);
    ecx = esp + 0x84;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x10);
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x7EB);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, edi);
    enter(c, esp, eax, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x7F5);
    eax = memory<u32>(esp + 0x84);
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = 0xFFFFFFFFu;
    if (zero) goto at65DA45;
    ecx = memory<u32>(esp + 0x80);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x81E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x825);  // SizedStoragePool_ReturnBlock
at65DA45:
    ebx += 1;
    if (s32(ebx) < 4) goto at65D8DC;
    fpu.push(memory<float>(esp + 0x14));
    ecx = memory<u32>(esp + 0x60);
    fpu[0] = fpu.add(fpu[0], memory<float>(ecx + 0x2A8));
    esi += 4;
    { const u32 left = memory<u32>(esp + 0x7C), right = 1, result = u32(left - right); memory<u32>(esp + 0x7C) = result; zero = result == 0; }
    memory<float>(esp + 0x14) = float(fpu.pop());
    if (!zero) goto at65D280;
    edx = ecx;
    ecx = memory<u32>(edx + 0x138);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    enter(c, esp, edx, game::exe::fn::hud::BSP_HudSupportManager_RebindSlots + 0x861);
    ecx = memory<u32>(esp + 0x9C);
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
    {s32(game::exe::fn::hud::BSP_HudSupportManager_RebindSlots), "auto_mixed", "HudSupportManager_RebindSlots", enter_65D220},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_0065D220 = &::game::xshared646565l::enter_65D220; extern "C" void k3_0065D220(x32::Cpu& c) { k3a_0065D220(c); }   // K3 direct target (batch 6: adapter of this module)
