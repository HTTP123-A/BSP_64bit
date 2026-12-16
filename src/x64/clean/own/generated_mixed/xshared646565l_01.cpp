// xshared646565l_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xshared646565l_calls.h"
#include "../auto/plain_support.h"

namespace game::xshared646565l {
namespace {
// 646565
// to be polished: plain form, because: plain form asked for
void enter_646565(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0xA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x11);  // SizedStoragePool_ReturnBlock
    ecx = memory<u32>(esi + 0x100);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_646565 + 0x1F);
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x34);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at6465B7;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::GUI_unit);  // "GUI_unit"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x4F);  // _memcpy
    esp += 0xCu;
at6465B7:
    memory<u32>(esp + 0x4C) = 3;
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::shared::fn_646565 + 0x5F);  // GuiManager_GetOrCreate
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::weaponGroups::loadPage, game::exe::fn::shared::fn_646565 + 0x6E);  // GuiManager_LoadPage
    memory<u32>(esi + 0x2C) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at6465F9;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x8D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x94);  // SizedStoragePool_ReturnBlock
at6465F9:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0xA9);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at64662C;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::unit_name_Text);  // "unit_name_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0xC4);  // _memcpy
    esp += 0xCu;
at64662C:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 4;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0xDE);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x34) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646669;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0xFD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x104);  // SizedStoragePool_ReturnBlock
at646669:
    eax = memory<u32>(esi + 0x34);
    memory<u8>(eax + 0xFC) = u8(u8(ebx));
    ecx = memory<u32>(esi + 0x34);
    eax = esp + 0x28;
    push(c, eax);
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::shared::fn_646565 + 0x11A);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(esp + 0x28));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC390));
    ecx = esp + 0x34;
    push(c, ecx);
    ecx = memory<u32>(esi + 0x34);
    memory<float>(esp + 0x14) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x30));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC8F8));
    memory<float>(esp + 0x18) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    memory<float>(esp + 0x1C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x14));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x18));
    memory<float>(esp + 0x3C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x1C));
    memory<float>(esp + 0x40) = float(fpu.pop());
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::shared::fn_646565 + 0x169);  // GuiWidget_SetResolvedPosition
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x17E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646701;
    edx = memory<u32>(esp + 0x18);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::FlagJP_Icon);  // "FlagJP_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x199);  // _memcpy
    esp += 0xCu;
at646701:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    eax = esp + 0x1C;
    push(c, eax);
    memory<u32>(esp + 0x54) = 5;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x1B3);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x64) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at64673E;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x1D2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x1D9);  // SizedStoragePool_ReturnBlock
at64673E:
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x1EE);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646771;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::FlagUS_Icon);  // "FlagUS_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x209);  // _memcpy
    esp += 0xCu;
at646771:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 6;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x223);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x68) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at6467AE;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x242);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x249);  // SizedStoragePool_ReturnBlock
at6467AE:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x25E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at6467E1;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::unit_payload_Icon);  // "unit_payload_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x279);  // _memcpy
    esp += 0xCu;
at6467E1:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 7;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x293);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x50) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at64681E;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x2B2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x2B9);  // SizedStoragePool_ReturnBlock
at64681E:
    push(c, 1);
    push(c, 0x13u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x2CE);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646851;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::unit_HP_damage_Icon);  // "unit_HP_damage_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x2E9);  // _memcpy
    esp += 0xCu;
at646851:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 8;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x303);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x7C) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at64688E;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x322);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x329);  // SizedStoragePool_ReturnBlock
at64688E:
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x33E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at6468C1;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::unit_HP_healthy_Icon);  // "unit_HP_healthy_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x359);  // _memcpy
    esp += 0xCu;
at6468C1:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 9;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x373);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x80) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646901;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x395);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x39C);  // SizedStoragePool_ReturnBlock
at646901:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x3B1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646934;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::unit_command_Icon);  // "unit_command_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x3CC);  // _memcpy
    esp += 0xCu;
at646934:
    ecx = memory<u32>(esi + 0x2C);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xAu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x3E6);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x84) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646974;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x408);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x40F);  // SizedStoragePool_ReturnBlock
at646974:
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x424);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at6469A7;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::GUI_selector);  // "GUI_selector"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x43F);  // _memcpy
    esp += 0xCu;
at6469A7:
    memory<u32>(esp + 0x4C) = 0xBu;
    enter(c, esp, game::exe::fn::gui::managerOf, game::exe::fn::shared::fn_646565 + 0x44F);  // GuiManager_GetOrCreate
    push(c, ebx);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = eax;
    enter(c, esp, game::exe::fn::weaponGroups::loadPage, game::exe::fn::shared::fn_646565 + 0x45E);  // GuiManager_LoadPage
    memory<u32>(esi + 0x28) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at6469E9;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x47D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x484);  // SizedStoragePool_ReturnBlock
at6469E9:
    ecx = memory<u32>(esi + 0x28);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebx);
    enter(c, esp, edx, game::exe::fn::shared::fn_646565 + 0x48F);
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x4A4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646A27;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Units_Group);  // "Units_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x4BF);  // _memcpy
    esp += 0xCu;
at646A27:
    ecx = memory<u32>(esi + 0x28);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xCu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x4D9);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x30) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646A64;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x4F8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x4FF);  // SizedStoragePool_ReturnBlock
at646A64:
    push(c, 1);
    push(c, 0x13u);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x514);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646A97;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::ClosedUnitHUD_Group);  // "ClosedUnitHUD_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x52F);  // _memcpy
    esp += 0xCu;
at646A97:
    ecx = memory<u32>(esi + 0x30);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xDu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x549);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x40) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646AD4;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x568);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x56F);  // SizedStoragePool_ReturnBlock
at646AD4:
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x584);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646B07;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Medal_Icon);  // "Medal_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x59F);  // _memcpy
    esp += 0xCu;
at646B07:
    ecx = memory<u32>(esi + 0x40);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xEu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x5B9);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5C) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646B44;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x5D8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x5DF);  // SizedStoragePool_ReturnBlock
at646B44:
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x20;
    memory<u32>(esp + 0x20) = ebx;
    memory<u32>(esp + 0x24) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x5F4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebx) goto at646B77;
    ecx = memory<u32>(esp + 0x18);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Medal_Text);  // "Medal_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x60F);  // _memcpy
    esp += 0xCu;
at646B77:
    ecx = memory<u32>(esi + 0x40);
    push(c, 1);
    edx = esp + 0x1C;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0xFu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x629);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x60) = eax;
    eax = memory<u32>(esp + 0x1C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646BB4;
    ecx = memory<u32>(esp + 0x18);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x648);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x64F);  // SizedStoragePool_ReturnBlock
at646BB4:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x28;
    memory<u32>(esp + 0x28) = ebx;
    memory<u32>(esp + 0x2C) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::shared::fn_646565 + 0x664);  // NativeString_Resize
    eax = memory<u32>(esp + 0x24);
    if (eax == ebx) goto at646BE7;
    ecx = memory<u32>(esp + 0x20);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::WeaponInfo_Text);  // "WeaponInfo_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::shared::fn_646565 + 0x67F);  // _memcpy
    esp += 0xCu;
at646BE7:
    ecx = memory<u32>(esi + 0x28);
    push(c, 1);
    edx = esp + 0x24;
    push(c, edx);
    memory<u32>(esp + 0x54) = 0x10u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::shared::fn_646565 + 0x699);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x3C) = eax;
    eax = memory<u32>(esp + 0x24);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x4C) = edi;
    if (zero) goto at646C24;
    ecx = memory<u32>(esp + 0x20);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::shared::fn_646565 + 0x6B8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::shared::fn_646565 + 0x6BF);  // SizedStoragePool_ReturnBlock
at646C24:
    ecx = memory<u32>(esi + 0x40);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 1);
    enter(c, esp, edx, game::exe::fn::shared::fn_646565 + 0x6CB);
    ecx = memory<u32>(esp + 0x44);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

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
    {s32(game::exe::fn::shared::fn_646565), "auto_mixed", "sub_646565", enter_646565},
    {s32(game::exe::fn::hud::BSP_HudSupportManager_RebindSlots), "auto_mixed", "HudSupportManager_RebindSlots", enter_65D220},
};
const bool installed = install(rows);
}  // namespace
}
