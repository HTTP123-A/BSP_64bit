// xmenu603120o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu603120o_calls.h"
#include "../auto/plain_support.h"
#include "own/menu/objective_pages.h"   // 25.12: objectives of more than one line, rows and frame follow

namespace game::xmenu603120o {
namespace {
// 603120
// to be polished: plain form, because: plain form asked for
void enter_603120(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    const Fpu fpu{c};
    bool zero = false;
    const u32 entry = c.esp;
    u32 &word4 = memory<u32>(entry - 4), &word8 = memory<u32>(entry - 8), &wordC = memory<u32>(entry - 0xC), &word30 = memory<u32>(entry - 0x30);
    u32 &word34 = memory<u32>(entry - 0x34), &word38 = memory<u32>(entry - 0x38), &word3C = memory<u32>(entry - 0x3C), &word40 = memory<u32>(entry - 0x40);
    u32 &word44 = memory<u32>(entry - 0x44), &word48 = memory<u32>(entry - 0x48), &word4C = memory<u32>(entry - 0x4C), &word50 = memory<u32>(entry - 0x50);
    u32 &word54 = memory<u32>(entry - 0x54), &word58 = memory<u32>(entry - 0x58), &word5C = memory<u32>(entry - 0x5C), &word60 = memory<u32>(entry - 0x60);
    u32 &word64 = memory<u32>(entry - 0x64), &word68 = memory<u32>(entry - 0x68), &word6C = memory<u32>(entry - 0x6C), &word70 = memory<u32>(entry - 0x70);
    u32 &word74 = memory<u32>(entry - 0x74);
    word4 = 0xFFFFFFFFu;
    word8 = game::exe::fn::eh::BSP_HudPauseScreen_Enter;
    eax = memory<u32>(x32::g_fs);
    wordC = eax;
    memory<u32>(x32::g_fs) = (entry - 0xC);
    word5C = ebx;
    word60 = ebp;
    word64 = esi;
    word68 = edi;
    word6C = 1;
    esi = ecx;
    ebx = 0;
    word70 = 0xDu;
    ecx = entry - 0x50;
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x35);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at603173;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = game::exe::var::text::ingame_paused;  // "ingame.paused"
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x50);  // _memcpy
at603173:
    edx = entry - 0x50;
    word6C = edx;
    word70 = ebx;
    edx = 0;
    ecx = 0;
    word4 = ebx;
    enter(c, entry - 0x70, game::exe::fn::app::BSP_FrontEndFrame_Select, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x66);  // FrontEndFrame_Select
    ecx = word4C;
    ebp |= 0xFFFFFFFFu;
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at6031AC;
    eax = word50;
    word6C = 1;
    eax += 1;
    word70 = eax;
    word74 = ecx;
    enter(c, entry - 0x74, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x85);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x8C);  // SizedStoragePool_ReturnBlock
at6031AC:
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0x64);
    if (memory<u8>(ecx + 0x81) != 0) goto at6031C6;
    if (memory<u8>(ecx + 0x82) == 0) goto at6031CB;
at6031C6:
    enter(c, entry - 0x68, game::exe::fn::hud::BSP_HudOrderScreen_Close, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0xAB);  // HudOrderScreen_Close
at6031CB:
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0x78);
    if (memory<u8>(ecx + 0x156) != 0) goto at6031E6;
    if (memory<u8>(ecx + 0x157) == 0) goto at6031EB;
at6031E6:
    enter(c, entry - 0x68, game::exe::fn::ships::BSP_HudShipScreen_CloseOrderMenu, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0xCB);  // HudShipScreen_CloseOrderMenu
at6031EB:
    edx = memory<u32>(game::exe::var::view);
    eax = memory<u32>(edx + 0x60);
    word6C = 1;
    word70 = 0xCu;
    ecx = entry - 0x50;
    memory<u8>(eax + 4) = u8(0);
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0xED);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at60322B;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = game::exe::var::text::Main_Listbox;  // "Main_Listbox"
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x108);  // _memcpy
at60322B:
    ecx = memory<u32>(esi + 0x14);
    word6C = 1;
    edx = entry - 0x50;
    word70 = edx;
    word4 = 1;
    enter(c, entry - 0x70, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x122);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x13C) = eax;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at60326B;
    ecx = word50;
    word6C = 1;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x144);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x14B);  // SizedStoragePool_ReturnBlock
at60326B:
    word6C = 1;
    word70 = 0xEu;
    ecx = entry - 0x50;
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x160);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at60329E;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = game::exe::var::text::felki_bal_Icon;  // "felki_bal_Icon"
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x17B);  // _memcpy
at60329E:
    ecx = memory<u32>(esi + 0x13C);
    word6C = 1;
    edx = entry - 0x50;
    word70 = edx;
    word4 = 2;
    enter(c, entry - 0x70, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x198);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x5C) = eax;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at6032DE;
    ecx = word50;
    word6C = 1;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x1B7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x1BE);  // SizedStoragePool_ReturnBlock
at6032DE:
    word6C = 1;
    word70 = 0xFu;
    ecx = entry - 0x50;
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x1D3);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at603311;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = game::exe::var::text::felki_jobb_Icon;  // "felki_jobb_Icon"
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x1EE);  // _memcpy
at603311:
    ecx = memory<u32>(esi + 0x13C);
    word6C = 1;
    edx = entry - 0x50;
    word70 = edx;
    word4 = 3;
    enter(c, entry - 0x70, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x20B);  // GuiWidget_FindChildByName
    memory<u32>(esi + 0x60) = eax;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at603351;
    ecx = word50;
    word6C = 1;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x22A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x231);  // SizedStoragePool_ReturnBlock
at603351:
    ecx = memory<u32>(esi + 0x5C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    word6C = ebx;
    enter(c, entry - 0x6C, edx, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x23C);
    ecx = memory<u32>(esi + 0x60);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    word6C = ebx;
    enter(c, entry - 0x6C, edx, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x247);
    ecx = memory<u32>(esi + 0x18);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    word6C = ebx;
    enter(c, entry - 0x6C, edx, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x252);
    ecx = memory<u32>(esi + 0x13C);
    enter(c, entry - 0x68, game::exe::fn::hud::BSP_GuiListbox_ClearItems, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x25D);  // GuiListbox_ClearItems
    word6C = 1;
    word70 = 0x10u;
    ecx = entry - 0x50;
    word50 = ebx;
    word4C = ebx;
    enter(c, entry - 0x70, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x272);  // NativeString_Resize
    eax = word4C;
    if (eax == ebx) goto at6033B0;
    ecx = word50;
    ecx += 1;
    word6C = ecx;
    word70 = game::exe::var::text::MainListbox_Text;  // "MainListbox_Text"
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x28D);  // _memcpy
at6033B0:
    ecx = memory<u32>(esi + 0x13C);
    word6C = 1;
    edx = entry - 0x50;
    word70 = edx;
    word4 = 4;
    enter(c, entry - 0x70, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x2AA);  // GuiWidget_FindChildByName
    edi = eax;
    eax = word4C;
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    word4 = ebp;
    if (zero) goto at6033EF;
    ecx = word50;
    word6C = 1;
    ecx += 1;
    word70 = ecx;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x2C8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, entry - 0x74, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x2CF);  // SizedStoragePool_ReturnBlock
at6033EF:
    eax = memory<u32>(edi);
    edx = memory<u32>(eax + 0x34);
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, edx, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x2D9);
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x2E1);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x140) = eax;
    ecx = memory<u32>(game::exe::var::data::data_E08C40);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x2F7);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x140);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x30B);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x313);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x15C) = eax;
    ecx = memory<u32>(game::exe::var::data::data_E08C44);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x329);  // GuiText_SetLocalisedCString
    enter(c, entry - 0x68, game::exe::fn::hud::awards, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x32E);  // AwardTracker_GetSingleton
    ecx = memory<u32>(esi + 0x15C);
    edx = memory<u32>(ecx);
    { const u32 left = memory<u32>(eax + 0x9C), right = ebx, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(edx + 0x7C);
    if (zero) goto at603464;
    word6C = ebx;
    goto at603466;
at603464:
    word6C = 1;
at603466:
    enter(c, entry - 0x6C, eax, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x348);
    ecx = memory<u32>(esi + 0x15C);
    word6C = ebx;
    word70 = ebx;
    word74 = ecx;
    ecx = memory<u32>(esi + 0x13C);
    enter(c, entry - 0x74, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x35C);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x364);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x14C) = eax;
    edx = memory<u32>(game::exe::var::data::data_E08C48);
    word6C = 1;
    word70 = edx;
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x37A);  // GuiText_SetLocalisedCString
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x218C) != 0) goto at6034B4;
    if (memory<u32>(eax + 0x1FE4) != ebx) goto at6034B4;
    word6C = 1;
    goto at6034B5;
at6034B4:
    word6C = ebx;
at6034B5:
    ecx = memory<u32>(esi + 0x14C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x7C);
    enter(c, entry - 0x6C, edx, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x3A2);
    eax = memory<u32>(esi + 0x14C);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = eax;
    enter(c, entry - 0x74, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x3B6);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x3BE);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x148) = eax;
    ecx = memory<u32>(game::exe::var::data::data_E08C4C);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x3D4);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x148);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x3E8);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x3F0);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x150) = eax;
    ecx = memory<u32>(game::exe::var::data::data_E08C50);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x406);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x150);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x41A);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x422);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x154) = eax;
    ecx = memory<u32>(game::exe::var::data::data_E08C54);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x438);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x154);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x44C);  // GuiListbox_InsertRow
    word6C = ebx;
    ecx = edi;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x454);  // GuiWidget_CloneSubtree
    memory<u32>(esi + 0x158) = eax;
    ecx = memory<u32>(game::exe::var::data::data_E08C58);
    word6C = 1;
    word70 = ecx;
    ecx = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x46A);  // GuiText_SetLocalisedCString
    edx = memory<u32>(esi + 0x158);
    ecx = memory<u32>(esi + 0x13C);
    word6C = ebx;
    word70 = ebx;
    word74 = edx;
    enter(c, entry - 0x74, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x47E);  // GuiListbox_InsertRow
    ecx = memory<u32>(esi + 0x13C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x60);
    word6C = 1;
    enter(c, entry - 0x6C, edx, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x48D);
    eax = memory<u32>(game::exe::var::data::data_E19660);
    ecx = memory<u32>(esi + 0x13C);
    word6C = eax;
    enter(c, entry - 0x6C, game::exe::fn::listbox::selectRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x49E);  // GuiListbox_SelectIndex
    ecx = esi + 8;
    word6C = ecx;
    ecx = memory<u32>(esi + 0x13C);
    enter(c, entry - 0x6C, game::exe::fn::hud::BSP_GuiListbox_SetListener, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x4AD);  // GuiListbox_SetListener
    ecx = memory<u32>(esi + 0x13C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x80);
    word6C = 1;
    enter(c, entry - 0x6C, eax, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x4BF);
    ecx = memory<u32>(esi + 0x13C);
    word6C = 1;
    word70 = 1;
    enter(c, entry - 0x70, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x4CE);  // GuiListbox_ResetHighlight
    ecx = memory<u32>(esi + 0x15C);
    fpu.push(memory<float>(ecx + 0x114));
    edx = entry - 0x24;
    fpu[0] = fpu.div(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEC380));
    word6C = edx;
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.mul(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A280));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_CEE6C8));
    part<float>(word58, 0) = float(fpu.pop());
    fpu.push(part<float>(word58, 0));
    part<float>(word30, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::widget::place, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x512);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(esi + 0x5C);
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A318));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    eax = entry - 0x48;
    fpu[0] = fpu.sub(fpu[0], part<float>(word30, 0));
    word6C = eax;
    part<float>(word48, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    part<float>(word44, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word40, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x553);  // GuiWidget_SetResolvedPosition
    fpu.push(part<float>(word58, 0));
    ecx = entry - 0x18;
    word6C = ecx;
    part<float>(word30, 0) = float(fpu.pop());
    ecx = memory<u32>(esi + 0x15C);
    enter(c, entry - 0x6C, game::exe::fn::widget::place, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x56B);  // GuiWidget_GetResolvedPosition
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A318));
    ecx = memory<u32>(esi + 0x60);
    edx = entry - 0x3C;
    word6C = edx;
    part<float>(word50, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax + 8));
    fpu[0] = fpu.add(fpu[0], memory<double>(game::exe::var::rdata::rdata_D7A258));
    part<float>(word54, 0) = float(fpu.pop());
    fpu.push(memory<float>(eax));
    fpu[0] = fpu.add(fpu[0], part<float>(word30, 0));
    part<float>(word3C, 0) = float(fpu.pop());
    fpu.push(part<float>(word50, 0));
    part<float>(word38, 0) = float(fpu.pop());
    fpu.push(part<float>(word54, 0));
    part<float>(word34, 0) = float(fpu.pop());
    enter(c, entry - 0x6C, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x5AC);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(game::exe::var::helpBar);
    memory<u8>(eax + 4) = u8(1);
    ecx = memory<u32>(esi + 0x30);
    enter(c, entry - 0x68, game::exe::fn::hud::BSP_GuiListbox_ClearItems, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x5BD);  // GuiListbox_ClearItems
    ecx = memory<u32>(esi + 0x34);
    enter(c, entry - 0x68, game::exe::fn::hud::BSP_GuiListbox_ClearItems, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x5C5);  // GuiListbox_ClearItems
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18EC);
    ecx = memory<u32>(eax + ecx * 4 + 0x21A4);
    enter(c, entry - 0x68, game::exe::fn::menu::fn_8DA180, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x5DC);
    ebp = eax;
    edx = memory<u32>(ebp + 4);
    ebx = memory<u32>(edx);
at603703:
    if (ebx == memory<u32>(ebp + 4)) goto at6037AF;
    edi = memory<u32>(ebx + 8);
    ecx = edi;
    enter(c, entry - 0x68, game::exe::fn::script::BSP_Objective_IsActive, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x5F6);  // Objective_IsActive
    if (u8(eax) == 0) goto at60379E;
    eax = memory<u32>(edi + 0x18);
    if (eax != 0) goto at60375D;
    ecx = memory<u32>(esi + 0x30);
    if (s32(memory<u32>(ecx + 0x104)) >= 3) goto at60375D;
    ecx = memory<u32>(esi + 0x50);
    word6C = eax;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x61A);  // GuiWidget_CloneSubtree
    word6C = 1;
    edi += 0xCu;
    word70 = edi;
    ecx = eax;
    memory<u32>(esi + 0x160) = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x62D);  // GuiText_SetLocalisedSource
    edx = memory<u32>(esi + 0x160);
    ecx = memory<u32>(esi + 0x30);
    word6C = 0;
    word70 = 0;
    word74 = edx;
    goto at603799;
at60375D:
    if (eax != 1) goto at60379E;
    eax = memory<u32>(esi + 0x34);
    if (s32(memory<u32>(eax + 0x104)) >= 3) goto at60379E;
    ecx = memory<u32>(esi + 0x50);
    word6C = 0;
    enter(c, entry - 0x6C, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x658);  // GuiWidget_CloneSubtree
    word6C = 1;
    edi += 0xCu;
    word70 = edi;
    ecx = eax;
    memory<u32>(esi + 0x160) = eax;
    enter(c, entry - 0x70, game::exe::fn::widget::setTextSource, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x66B);  // GuiText_SetLocalisedSource
    ecx = memory<u32>(esi + 0x160);
    word6C = 0;
    word70 = 0;
    word74 = ecx;
    ecx = memory<u32>(esi + 0x34);
at603799:
    enter(c, entry - 0x74, game::exe::fn::guiListbox::insertRow, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x67E);  // GuiListbox_InsertRow
at60379E:
    if (ebx != memory<u32>(ebp + 4)) goto at6037A8;
    enter(c, entry - 0x68, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x688);  // LIBCRT_unmatched_00bf6713
at6037A8:
    ebx = memory<u32>(ebx);
    goto at603703;
at6037AF:
    ecx = memory<u32>(esi + 0x1C);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    word6C = 1;
    enter(c, entry - 0x6C, eax, game::exe::fn::hud::BSP_HudPauseScreen_Enter + 0x69B);
    ecx = wordC;
    edi = word68;
    esi = word64;
    ebp = word60;
    ebx = word5C;
    memory<u32>(x32::g_fs) = ecx;
    c.esp = entry + 4; return;
}

// the game's function, then the rows of objectives get the lines they need. The caller sees the registers the game's function left
void enterAndFit(Cpu& c) {
    const u32 screen = c.ecx;
    enter_603120(c);
    const Cpu left = c;
    ::menu::objective_pages::fitPauseMenu(screen);
    c = left;
}

x32::Rep rows[] = {
    {s32(game::exe::fn::hud::BSP_HudPauseScreen_Enter), "auto_menu", "HudPauseScreen_Enter", enterAndFit},
};
const bool installed = install(rows);
}  // namespace
}
