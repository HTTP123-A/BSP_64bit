// xmenu5012f0o_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu5012f0o_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "../auto/plain_support.h"

namespace game::xmenu5012f0o {
namespace {
// 5012F0
// to be polished: plain form, because: plain form asked for
void enter_5012F0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_TacticalLibraryScreen_BuildAchievementsList);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x128u;
    push(c, ebx);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(esi + 0xB8);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, edi);
    push(c, 1);
    memory<u32>(esp + 0x28) = esi;
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x39);
    ebx = 0;
    memory<u32>(esp + 0x10) = ebx;
    goto at501335;
at501331:
    esi = memory<u32>(esp + 0x24);
at501335:
    eax = memory<u32>(esp + 0x10);
    ecx = memory<u32>(eax * 4 + game::exe::var::data::data_E084D8);
    push(c, ecx);
    edx = esp + 0x34;
    push(c, game::exe::var::rdata::rdata_CEB484);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::sprintf, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x60);  // _sprintf
    ecx = memory<u32>(esi + 0xAC);
    esp += 0xCu;
    push(c, ebx);
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x6F);  // GuiWidget_CloneSubtree
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    esi = eax;
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x86);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebx) goto at501394;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::MenuItem_Text);  // "MenuItem_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0xA1);  // _memcpy
    esp += 0xCu;
at501394:
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x144) = ebx;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0xB9);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x13C) = 0xFFFFFFFFu;
    if (zero) goto at5013D5;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0xDE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0xE5);  // SizedStoragePool_ReturnBlock
at5013D5:
    eax = memory<u32>(esp + 0x10);
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0xF3);  // NativeString_FromInt
    edx = memory<u32>(esi);
    edx = memory<u32>(edx + 0x2C);
    eax = esp + 0x28;
    push(c, eax);
    ecx = esi;
    memory<u32>(esp + 0x140) = 1;
    enter(c, esp, edx, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x10C);
    eax = esp + 0x30;
    memory<u8>(esi + 0x77) = u8(u8(ebx));
    memory<u32>(esp + 0x1C) = ebx;
    memory<u32>(esp + 0x20) = ebx;
    edx = eax + 1;
    edi = edi;
at501410:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at501410;
    eax -= edx;
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x137);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at501445;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    edx = esp + 0x34;
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x152);  // _memcpy
    esp += 0xCu;
at501445:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_D7A260));
    push(c, 1);
    push(c, ecx);
    eax = esp + 0x24;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    ecx = edi;
    memory<u8>(esp + 0x148) = u8(2);
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x175);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x13C) = u8(1);
    if (zero) goto at50148C;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x195);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x19C);  // SizedStoragePool_ReturnBlock
at50148C:
    edx = memory<u32>(edi);
    eax = memory<u32>(edx + 0x34);
    push(c, 1);
    ecx = edi;
    enter(c, esp, eax, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x1A7);
    ecx = memory<u32>(esp + 0x24);
    ecx = memory<u32>(ecx + 0xB8);
    push(c, ebx);
    push(c, ebx);
    push(c, esi);
    enter(c, esp, game::exe::fn::guiListbox::insertRow, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x1B9);  // GuiListbox_InsertRow
    eax = memory<u32>(esp + 0x2C);
    { const u32 left = eax, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x13C) = 0xFFFFFFFFu;
    if (zero) goto at5014D3;
    ecx = memory<u32>(esp + 0x28);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x1DC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x1E3);  // SizedStoragePool_ReturnBlock
at5014D3:
    eax = memory<u32>(esp + 0x10);
    eax += 1;
    { const u32 left = eax, right = 6, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x10) = eax;
    if (less) goto at501331;
    edx = memory<u32>(esp + 0x24);
    ecx = memory<u32>(edx + 0xB8);
    push(c, 1);
    push(c, 1);
    enter(c, esp, game::exe::fn::render::BSP_GuiListbox_ResetHighlight, game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList + 0x20A);  // GuiListbox_ResetHighlight
    ecx = memory<u32>(esp + 0x134);
    edi = pop(c);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}

// 509FB0
// to be polished: plain form, because: plain form asked for
void enter_509FB0(Cpu& c) {
    using namespace plain;
    u32 &ecx = c.ecx, &edx = c.edx;
    const u32 entry = c.esp;
    edx = memory<u32>(game::exe::var::menus::main);
    ecx = memory<u32>(edx + 0x70);
    { leaveTo(c, entry, game::exe::fn::models::BSP_TacticalLibraryPreview_OnModelLoaded); return; }  // TacticalLibraryPreview_OnModelLoaded
}

// 50C760
// to be polished: plain form, because: plain form asked for
void enter_50C760(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0], &x1 = c.x[1];
    bool carry = false, zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_TacticalLibraryScreen_LoadTutorialLib);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x60Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ebx = 0;
    push(c, edi);
    ecx = esp + 0x150;
    memory<u32>(esp + 0x3C) = esi;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::mission::constructScripts, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x3D);  // LuaStateOwner_Construct
    push(c, 4);
    ecx = esp + 0x154;
    memory<u32>(esp + 0x628) = ebx;
    enter(c, esp, game::exe::fn::mission::openScripts, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x52);  // LuaStateOwner_Open
    push(c, 1);
    push(c, 0x22u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x28) = ebx;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x67);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebx) goto at50C7E5;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Scripts_datatables_TutorialLib_lua);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x82);  // _memcpy
    esp += 0xCu;
at50C7E5:
    push(c, ebx);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esp + 0x158;
    memory<u8>(esp + 0x62C) = u8(1);
    enter(c, esp, game::exe::fn::mission::runFile, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x9F);  // LuaStateOwner_RunScriptWithOverrides
    ecx = memory<u32>(esp + 0x20);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x624) = u8(u8(ebx));
    if (zero) goto at50C825;
    eax = memory<u32>(esp + 0x1C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0xBE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0xC5);  // SizedStoragePool_ReturnBlock
at50C825:
    eax = esp + 0x128;
    push(c, eax);
    ecx = esp + 0x154;
    enter(c, esp, game::exe::fn::lua::globals, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0xD9);  // LuaStateOwner_GetGlobals
    push(c, game::exe::var::text::TutorialLib);  // "TutorialLib"
    ecx = esp + 0x104;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x62C) = u8(2);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0xF5);  // LuaObject_GetByName
    ecx = esp + 0x128;
    memory<u8>(esp + 0x624) = u8(4);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x109);  // LuaObject_Destruct
    ecx = esp + 0x114;
    enter(c, esp, game::exe::fn::luaObject::construct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x115);  // LuaObject_Construct
    esi += 0x358u;
    memory<u8>(esp + 0x624) = u8(5);
    memory<u32>(esp + 0x24) = ebx;
    memory<u32>(esp + 0x38) = esi;
at50C88B:
    eax = memory<u32>(esp + 0x24);
    eax += 1;
    push(c, eax);
    edx = esp + 0x70;
    push(c, edx);
    ecx = esp + 0x108;
    memory<u32>(esp + 0x24) = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x148);  // LuaObject_GetByIndex
    push(c, game::exe::var::text::GroupName);  // "GroupName"
    eax = esp + 0x44;
    push(c, eax);
    ecx = esp + 0x74;
    memory<u8>(esp + 0x62C) = u8(6);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x163);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(7);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x172);  // LuaObject_GetString
    ebp = eax;
    { const u32 left = ebp, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x18) = ebp;
    if (zero) goto at50C8EF;
    edx = eax + 1;
at50C8E0:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at50C8E0;
    eax -= edx;
    edi = eax;
    goto at50C8F1;
at50C8EF:
    edi = 0;
at50C8F1:
    ecx = memory<u32>(esi);
    if (edi == ecx) goto at50C958;
    if (edi != ebx) goto at50C91C;
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50C915;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x1AE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x1B5);  // SizedStoragePool_ReturnBlock
at50C915:
    memory<u32>(esi + 4) = ebx;
    memory<u32>(esi) = ebx;
    goto at50C958;
at50C91C:
    ebp = edi + 1;
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x1C4);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, ebp);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x1CE);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(esi);
    ebp = eax;
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50C94C;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x1E5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x1EC);  // SizedStoragePool_ReturnBlock
at50C94C:
    memory<u32>(esi + 4) = ebp;
    memory<u32>(esi) = edi;
    memory<u8>(edi + ebp) = u8(u8(ebx));
    ebp = memory<u32>(esp + 0x18);
at50C958:
    eax = memory<u32>(esi + 4);
    if (eax == ebx) goto at50C96C;
    ecx = memory<u32>(esi);
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x209);  // _memcpy
    esp += 0xCu;
at50C96C:
    ecx = esp + 0x40;
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x21D);  // LuaObject_Destruct
    push(c, 1);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x22D);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(8);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x23C);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esp + 0x40;
    memory<u8>(esp + 0x13) = u8((zero) ? 1 : 0);
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x254);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x13) == u8(ebx)) goto at50CDE5;
    memory<u32>(esp + 0x18) = 1;
at50C9C6:
    x0 = {};
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x1 = {}; x1.u[0] = bits; }
    memory<u32>(esp + 0x80) = ebx;
    memory<u32>(esp + 0x84) = x0.u[0];
    memory<u32>(esp + 0x88) = x0.u[0];
    memory<u32>(esp + 0x8C) = x1.u[0];
    memory<u32>(esp + 0x90) = x1.u[0];
    memory<u32>(esp + 0x94) = ebx;
    memory<u32>(esp + 0x98) = x0.u[0];
    memory<u32>(esp + 0x9C) = x0.u[0];
    memory<u32>(esp + 0xA0) = x1.u[0];
    memory<u32>(esp + 0xA4) = x1.u[0];
    memory<u32>(esp + 0xA8) = ebx;
    memory<u32>(esp + 0xAC) = ebx;
    memory<u32>(esp + 0xB0) = ebx;
    memory<u32>(esp + 0xB4) = ebx;
    memory<u32>(esp + 0xB8) = ebx;
    memory<u32>(esp + 0xBC) = ebx;
    memory<u32>(esp + 0xCC) = ebx;
    memory<u32>(esp + 0xD0) = ebx;
    memory<u32>(esp + 0xD4) = ebx;
    memory<u32>(esp + 0xD8) = ebx;
    memory<u32>(esp + 0xDC) = ebx;
    memory<u32>(esp + 0xE0) = ebx;
    memory<u32>(esp + 0xE4) = ebx;
    memory<u32>(esp + 0xE8) = ebx;
    edi = memory<u32>(esp + 0x3C);
    edx = esp + 0x80;
    edi += 0x404u;
    push(c, edx);
    ecx = edi;
    memory<u8>(esp + 0x628) = u8(9);
    enter(c, esp, game::exe::fn::other::fn_50AD00, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x34A);
    ecx = esp + 0x80;
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_TacticalLibraryEntry_Destruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x35E);  // TacticalLibraryEntry_Destruct
    esi = memory<u32>(edi + 8);
    if (memory<u32>(edi + 4) <= esi) goto at50CACB;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x36B);  // LIBCRT_unmatched_00bf6713
at50CACB:
    eax = esi - 0x6C;
    { const u32 left = eax, right = memory<u32>(edi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x2C) = esi;
    if (!carry && !zero) goto at50CADC;
    if (eax >= memory<u32>(edi + 4)) goto at50CAE1;
at50CADC:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x381);  // LIBCRT_unmatched_00bf6713
at50CAE1:
    esi += u32(-108);
    if (esi < memory<u32>(edi + 8)) goto at50CAEE;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x38E);  // LIBCRT_unmatched_00bf6713
at50CAEE:
    eax = memory<u32>(esp + 0x18);
    push(c, eax);
    ecx = esp + 0x5C;
    push(c, ecx);
    ecx = esp + 0x74;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x3A1);  // LuaObject_GetByIndex
    esp -= 0x14u;
    edx = esp + 0x6C;
    ecx = esp;
    memory<u32>(esp + 0x3C) = esp;
    push(c, edx);
    memory<u8>(esp + 0x63C) = u8(0xAu);
    edi = esi + 0x28;
    ebp = game::exe::var::text::Name;  // "Name"
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x3C4);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringField_004fdf20, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x3CD);  // LuaObject_ReadStringField_004fdf20
    eax = esp + 0x58;
    push(c, eax);
    ecx = esp + 0x44;
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x3DB);  // LuaObject_CopyConstruct
    push(c, game::exe::var::text::Index);  // "Index"
    ecx = esp + 0xF0;
    push(c, ecx);
    ecx = esp + 0x48;
    memory<u8>(esp + 0x62C) = u8(0xBu);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x3F9);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(0xCu);
    enter(c, esp, game::exe::fn::scriptArgs::toInteger, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x408);  // LuaObject_GetInteger
    ecx = esp + 0xEC;
    memory<u32>(esi + 0x48) = eax;
    memory<u8>(esp + 0x624) = u8(0xBu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x41F);  // LuaObject_Destruct
    ecx = esp + 0x40;
    memory<u8>(esp + 0x624) = u8(0xAu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x430);  // LuaObject_Destruct
    memory<u32>(esp + 0x30) = ebx;
    memory<u32>(esp + 0x34) = ebx;
    esp -= 0x14u;
    edx = esp + 0x6C;
    ecx = esp;
    memory<u32>(esp + 0x3C) = esp;
    push(c, edx);
    memory<u8>(esp + 0x63C) = u8(0xDu);
    edi = esp + 0x48;
    ebp = game::exe::var::text::Movie;  // "Movie"
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x45C);  // LuaObject_CopyConstruct
    edx = edi;
    ecx = ebp;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringField_004fe130, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x465);  // LuaObject_ReadStringField_004fe130
    edi = esi + 0x30;
    eax = esp + 0x30;
    if (edi == eax) goto at50CBF6;
    ebp = memory<u32>(esp + 0x30);
    push(c, 1);
    push(c, ebp);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x47E);  // NativeString_Resize
    if (ebp == ebx) goto at50CBF6;
    eax = memory<u32>(edi);
    ecx = memory<u32>(esp + 0x34);
    edx = memory<u32>(edi + 4);
    push(c, eax);
    push(c, ecx);
    push(c, edx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x493);  // _memcpy
    esp += 0xCu;
at50CBF6:
    push(c, game::exe::var::text::LuaCommand);  // "LuaCommand"
    eax = esp + 0x140;
    push(c, eax);
    ecx = esp + 0x60;
    memory<u8>(esi + 0x44) = u8(1);
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x4B0);  // LuaObject_GetByName
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(0xEu);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x4BF);  // LuaObject_IsNil
    if (u8(eax) == 0) goto at50CC2E;
    ebp = game::exe::var::strings::empty;
    memory<u32>(esp + 0x28) = ebp;
    goto at50CC5E;
at50CC2E:
    push(c, game::exe::var::text::LuaCommand);  // "LuaCommand"
    ecx = esp + 0xF0;
    push(c, ecx);
    ecx = esp + 0x60;
    enter(c, esp, game::exe::fn::lua::byName, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x4E4);  // LuaObject_GetByName
    memory<u32>(esp + 0x14) |= 1;
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(0xFu);
    enter(c, esp, game::exe::fn::lua::text, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x4F8);  // LuaObject_GetString
    memory<u32>(esp + 0x28) = eax;
    ebp = eax;
at50CC5E:
    if (ebp == ebx) goto at50CC76;
    eax = ebp;
    edx = eax + 1;
at50CC67:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != u8(ebx)) goto at50CC67;
    eax -= edx;
    edi = eax;
    goto at50CC78;
at50CC76:
    edi = 0;
at50CC78:
    ecx = memory<u32>(esi + 0x38);
    if (edi == ecx) goto at50CCE3;
    if (edi != ebx) goto at50CCA5;
    eax = memory<u32>(esi + 0x3C);
    if (eax == ebx) goto at50CC9D;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x536);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x53D);  // SizedStoragePool_ReturnBlock
at50CC9D:
    memory<u32>(esi + 0x3C) = ebx;
    memory<u32>(esi + 0x38) = ebx;
    goto at50CCE3;
at50CCA5:
    ebp = edi + 1;
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x54D);  // SizedStoragePool_GetSingleton
    push(c, 1);
    push(c, ebp);
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x557);  // SizedStoragePool_AllocateBlock
    ecx = memory<u32>(esi + 0x38);
    ebp = eax;
    eax = memory<u32>(esi + 0x3C);
    if (eax == ebx) goto at50CCD6;
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x56F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x576);  // SizedStoragePool_ReturnBlock
at50CCD6:
    memory<u32>(esi + 0x3C) = ebp;
    memory<u32>(esi + 0x38) = edi;
    memory<u8>(edi + ebp) = u8(u8(ebx));
    ebp = memory<u32>(esp + 0x28);
at50CCE3:
    eax = memory<u32>(esi + 0x3C);
    if (eax == ebx) goto at50CCF8;
    ecx = memory<u32>(esi + 0x38);
    push(c, ecx);
    push(c, ebp);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x595);  // _memcpy
    esp += 0xCu;
at50CCF8:
    { const u8 result = u8(memory<u8>(esp + 0x14) & 1); zero = result == 0; }
    memory<u32>(esp + 0x624) = 0xEu;
    if (zero) goto at50CD1B;
    memory<u32>(esp + 0x14) &= 0xFFFFFFFEu;
    ecx = esp + 0xEC;
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x5BB);  // LuaObject_Destruct
at50CD1B:
    ecx = esp + 0x13C;
    memory<u8>(esp + 0x624) = u8(0xDu);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x5CF);  // LuaObject_Destruct
    edx = memory<u32>(esp + 0x24);
    esp -= 0x14u;
    eax = esp + 0x6C;
    ecx = esp;
    memory<u32>(esp + 0x3C) = esp;
    memory<u32>(esi + 0x40) = edx;
    memory<u8>(esi + 0x44) = u8(1);
    push(c, eax);
    esi += 0x5Cu;
    edi = game::exe::var::text::Description;  // "Description"
    enter(c, esp, game::exe::fn::luaObject::copyConstruct, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x5F5);  // LuaObject_CopyConstruct
    edx = esi;
    ecx = edi;
    enter(c, esp, game::exe::fn::script::BSP_LuaObject_ReadStringField_004fe080, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x5FE);  // LuaObject_ReadStringField_004fe080
    ecx = memory<u32>(esp + 0x34);
    { const u32 left = ecx, right = ebx, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x624) = u8(0xAu);
    if (zero) goto at50CD85;
    eax = memory<u32>(esp + 0x30);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x61E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x625);  // SizedStoragePool_ReturnBlock
at50CD85:
    ecx = esp + 0x58;
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x636);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x18);
    eax += 1;
    push(c, eax);
    ecx = esp + 0x44;
    push(c, ecx);
    ecx = esp + 0x74;
    memory<u32>(esp + 0x20) = eax;
    enter(c, esp, game::exe::fn::lua::byIndex, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x650);  // LuaObject_GetByIndex
    ecx = eax;
    memory<u8>(esp + 0x624) = u8(8);
    enter(c, esp, game::exe::fn::planes::luaIsNil, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x65F);  // LuaObject_IsNil
    { const u8 result = u8(u8(eax)); zero = result == 0; }
    ecx = esp + 0x40;
    memory<u8>(esp + 0x13) = u8((zero) ? 1 : 0);
    memory<u8>(esp + 0x624) = u8(6);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x677);  // LuaObject_Destruct
    if (memory<u8>(esp + 0x13) != u8(ebx)) goto at50C9C6;
    esi = memory<u32>(esp + 0x38);
at50CDE5:
    ecx = esp + 0x6C;
    memory<u8>(esp + 0x624) = u8(5);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x696);  // LuaObject_Destruct
    eax = memory<u32>(esp + 0x1C);
    esi += 8;
    { const u32 left = eax, right = 0xDu, result = u32(left - right); less = int64_t(s32(left)) - s32(right) < 0; }
    memory<u32>(esp + 0x24) = eax;
    memory<u32>(esp + 0x38) = esi;
    if (less) goto at50C88B;
    ecx = esp + 0x114;
    memory<u8>(esp + 0x624) = u8(4);
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x6C2);  // LuaObject_Destruct
    ecx = esp + 0x100;
    memory<u8>(esp + 0x624) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::lua::end, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x6D5);  // LuaObject_Destruct
    ecx = esp + 0x150;
    memory<u32>(esp + 0x624) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::mission::endScripts, game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib + 0x6EC);  // LuaStateOwner_Close_00b669a0
    ecx = memory<u32>(esp + 0x61C);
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
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_BuildAchievementsList), "auto_menu", "TacticalLibraryScreen_BuildAchievementsList", enter_5012F0},
    {s32(game::exe::fn::shared::fn_509FB0), "auto_menu", "sub_509FB0", enter_509FB0},
    {s32(game::exe::fn::other::BSP_TacticalLibraryScreen_LoadTutorialLib), "auto_menu", "TacticalLibraryScreen_LoadTutorialLib", enter_50C760},
};
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_005012F0 = &::game::xmenu5012f0o::enter_5012F0; extern "C" void k3_005012F0(x32::Cpu& c) { k3a_005012F0(c); }   // K3 direct target (batch 6: adapter of this module)
extern "C" const x32::Fn k3a_0050C760 = &::game::xmenu5012f0o::enter_50C760; extern "C" void k3_0050C760(x32::Cpu& c) { k3a_0050C760(c); }   // K3 direct target (batch 6: adapter of this module)
