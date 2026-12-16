// xnetwork5db050c_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5db050c_calls.h"
#include "../auto/plain_support.h"

namespace game::xnetwork5db050c {
namespace {
// 5DB050
// to be polished: plain form, because: plain form asked for
void enter_5DB050(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    x32::Xmm &x0 = c.x[0];
    const Fpu fpu{c};
    bool carry = false, zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::BSP_MultiGameLobbyScreen_BindWidgets);
    eax = memory<u32>(x32::g_fs);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x20Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    push(c, edi);
    ebx = ecx;
    push(c, 1);
    ebp = 0;
    push(c, 0xDu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x3C) = ebx;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x42);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB0B0;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::players_Group);  // "players_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x5D);  // _memcpy
    esp += 0xCu;
at5DB0B0:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x22C) = ebp;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x76);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x20);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB0F1;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x9A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA1);  // SizedStoragePool_ReturnBlock
at5DB0F1:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x30) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB6);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == ebp) goto at5DB124;
    ecx = memory<u32>(esp + 0x24);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::box_players_Text);  // "box_players_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xD1);  // _memcpy
    esp += 0xCu;
at5DB124:
    push(c, 1);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 1;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xED);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x210) = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB169;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x112);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x119);  // SizedStoragePool_ReturnBlock
at5DB169:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x30) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x12E);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == ebp) goto at5DB19C;
    ecx = memory<u32>(esp + 0x24);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::players_FrameBox);  // "players_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x149);  // _memcpy
    esp += 0xCu;
at5DB19C:
    push(c, 1);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 2;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x165);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xA4) = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB1E1;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x18A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x191);  // SizedStoragePool_ReturnBlock
at5DB1E1:
    eax = memory<u32>(ebx + 0xA4);
    push(c, 1);
    memory<u8>(eax + 0x78) = u8(1);
    ecx = memory<u32>(ebx + 0xA4);
    edi = ebx + 0xC;
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1AC);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x5C;
    memory<u32>(esp + 0x5C) = ebp;
    memory<u32>(esp + 0x60) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1C1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x58);
    if (eax == ebp) goto at5DB22F;
    ecx = memory<u32>(esp + 0x54);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::settings_Group);  // "settings_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1DC);  // _memcpy
    esp += 0xCu;
at5DB22F:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x58;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 3;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1F9);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x58);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0xA4) = esi;
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB27C;
    ecx = memory<u32>(esp + 0x54);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x225);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x22C);  // SizedStoragePool_ReturnBlock
at5DB27C:
    push(c, 1);
    push(c, 0x12u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x241);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB2AF;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::game_mode_var_Text);  // "game_mode_var_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x25C);  // _memcpy
    esp += 0xCu;
at5DB2AF:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 4;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x278);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x20C) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB2F8;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2A1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2A8);  // SizedStoragePool_ReturnBlock
at5DB2F8:
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2BD);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB32B;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::setting_template_Group);  // "setting_template_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D8);  // _memcpy
    esp += 0xCu;
at5DB32B:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 5;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2F4);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x214) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB374;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x31D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x324);  // SizedStoragePool_ReturnBlock
at5DB374:
    ecx = memory<u32>(ebx + 0x214);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x332);
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x347);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB3B5;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::settings_FrameBox);  // "settings_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x362);  // _memcpy
    esp += 0xCu;
at5DB3B5:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 6;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x37E);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x8C) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB3FE;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3A7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3AE);  // SizedStoragePool_ReturnBlock
at5DB3FE:
    ecx = memory<u32>(ebx + 0x8C);
    push(c, 1);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3BC);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3D1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB43F;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_up2_Icon);  // "scroll_up2_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3EC);  // _memcpy
    esp += 0xCu;
at5DB43F:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 7;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x408);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x98) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB488;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x431);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x438);  // SizedStoragePool_ReturnBlock
at5DB488:
    ecx = memory<u32>(ebx + 0x98);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x445);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x45A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB4C8;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_down2_Icon);  // "scroll_down2_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x475);  // _memcpy
    esp += 0xCu;
at5DB4C8:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 8;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x491);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x9C) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB511;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x4BA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x4C1);  // SizedStoragePool_ReturnBlock
at5DB511:
    ecx = memory<u32>(ebx + 0x9C);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x4CE);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x17u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x4E3);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB551;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_slider2_FrameBox);  // "scroll_slider2_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x4FE);  // _memcpy
    esp += 0xCu;
at5DB551:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 9;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x51A);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x90) = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB59A;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x543);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x54A);  // SizedStoragePool_ReturnBlock
at5DB59A:
    ecx = memory<u32>(ebx + 0x90);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x557);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x56C);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB5DA;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::setting_Clipbox);  // "setting_Clipbox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x587);  // _memcpy
    esp += 0xCu;
at5DB5DA:
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 0xAu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x5A3);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xA0) = eax;
    eax = memory<u32>(esp + 0x20);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB622;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x5CB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x5D2);  // SizedStoragePool_ReturnBlock
at5DB622:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x5E7);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB655;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::textbox_Group);  // "textbox_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x602);  // _memcpy
    esp += 0xCu;
at5DB655:
    ecx = memory<u32>(ebx + 0xA0);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0xBu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x622);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DB69A;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x643);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x64A);  // SizedStoragePool_ReturnBlock
at5DB69A:
    edi = ebx + 0x30;
    push(c, esi);
    ecx = edi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_AttachContent, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x655);  // GuiScroller_AttachContent
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x2C;
    memory<u32>(esp + 0x2C) = ebp;
    memory<u32>(esp + 0x30) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x66A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x28);
    if (eax == ebp) goto at5DB6D8;
    ecx = memory<u32>(esp + 0x24);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Settings_Listbox);  // "Settings_Listbox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x685);  // _memcpy
    esp += 0xCu;
at5DB6D8:
    push(c, 1);
    edx = esp + 0x28;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 0xCu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x6A1);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x94) = eax;
    eax = memory<u32>(esp + 0x28);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB721;
    ecx = memory<u32>(esp + 0x24);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x6CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x6D1);  // SizedStoragePool_ReturnBlock
at5DB721:
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x24;
    memory<u32>(esp + 0x24) = ebp;
    memory<u32>(esp + 0x28) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x6E6);  // NativeString_Resize
    eax = memory<u32>(esp + 0x20);
    if (eax == ebp) goto at5DB754;
    ecx = memory<u32>(esp + 0x1C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_back2_Icon);  // "scroll_back2_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x701);  // _memcpy
    esp += 0xCu;
at5DB754:
    ecx = memory<u32>(esp + 0xA4);
    push(c, 1);
    edx = esp + 0x20;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0xDu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x722);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x729);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    eax = memory<u32>(ebx + 0x9C);
    memory<double>(esp + 0xA8) = fpu.pop();
    ecx = memory<u32>(ebx + 0x98);
    push(c, eax);
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x90);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x74C);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    fpu[0] = fpu.sub(memory<double>(esp + 0xB0), fpu[0]);
    edx = memory<u32>(ebx + 0x90);
    push(c, ecx);
    ecx = edi;
    memory<float>(esp + 0x44) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x44));
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x770);  // GuiScroller_AttachScrollBar
    eax = memory<u32>(esp + 0x20);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB7EA;
    ecx = memory<u32>(esp + 0x1C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x793);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x79A);  // SizedStoragePool_ReturnBlock
at5DB7EA:
    eax = memory<u32>(game::exe::var::menus::main);
    esi = memory<u32>(eax + 0x5C);
    edi = memory<u32>(esi + 0x28);
    esi += 0x24u;
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x38) = 1;
    if (carry || zero) goto at5DB80A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x7BA);  // LIBCRT_unmatched_00bf6713
at5DB80A:
    memory<u32>(esp + 0x1C) = esi;
    memory<u32>(esp + 0x20) = edi;
at5DB812:
    ecx = memory<u32>(game::exe::var::menus::main);
    esi = memory<u32>(ecx + 0x5C);
    edi = memory<u32>(esi + 0x2C);
    esi += 0x24u;
    if (memory<u32>(esi + 4) <= edi) goto at5DB82B;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x7DB);  // LIBCRT_unmatched_00bf6713
at5DB82B:
    eax = memory<u32>(esp + 0x1C);
    if (eax == ebp) goto at5DB837;
    if (eax == esi) goto at5DB83C;
at5DB837:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x7EC);  // LIBCRT_unmatched_00bf6713
at5DB83C:
    { const u32 left = memory<u32>(esp + 0x20), right = edi, result = u32(left - right); zero = result == 0; }
    push(c, 1);
    push(c, 0xCu);
    if (zero) goto at5DC8F1;
    ecx = esp + 0x44;
    memory<u32>(esp + 0x44) = ebp;
    memory<u32>(esp + 0x48) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x80B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x40);
    if (eax == ebp) goto at5DB879;
    edx = memory<u32>(esp + 0x3C);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::map_001_Icon);  // "map_001_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x826);  // _memcpy
    esp += 0xCu;
at5DB879:
    ecx = memory<u32>(esp + 0xA4);
    push(c, ecx);
    push(c, 1);
    eax = esp + 0x44;
    push(c, eax);
    memory<u32>(esp + 0x230) = 0xEu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x848);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x84F);  // GuiWidget_CloneSubtree
    ecx = memory<u32>(ebx + 0x1F8);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    esi = ebx + 0x1F4;
    memory<u32>(esp + 0x5C) = eax;
    if (!zero) goto at5DB8B7;
    edi = 0;
    goto at5DB8BF;
at5DB8B7:
    edi = memory<u32>(esi + 8);
    edi -= ecx;
    edi = u32(s32(edi) >> 2);
at5DB8BF:
    if (ecx == ebp) goto at5DB8DC;
    edx = memory<u32>(esi + 0xC);
    edx -= ecx;
    edx = u32(s32(edx) >> 2);
    if (edi >= edx) goto at5DB8DC;
    ecx = memory<u32>(esi + 8);
    memory<u32>(ecx) = eax;
    ecx += 4;
    memory<u32>(esi + 8) = ecx;
    goto at5DB8FE;
at5DB8DC:
    edi = memory<u32>(esi + 8);
    if (ecx <= edi) goto at5DB8E8;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x898);  // LIBCRT_unmatched_00bf6713
at5DB8E8:
    ecx = esp + 0x5C;
    push(c, ecx);
    push(c, edi);
    push(c, esi);
    edx = esp + 0x210;
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::addPowerUpIcon, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x8AE);
at5DB8FE:
    ecx = memory<u32>(esp + 0x40);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DB928;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x8D1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x8D8);  // SizedStoragePool_ReturnBlock
at5DB928:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at5DB935;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x8E5);  // LIBCRT_unmatched_00bf6713
at5DB935:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = esi;
    memory<u32>(esp + 0x60) = edi;
    if (!carry && !zero) goto at5DB948;
    if (eax >= memory<u32>(esi + 4)) goto at5DB94D;
at5DB948:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x8FD);  // LIBCRT_unmatched_00bf6713
at5DB94D:
    esi = edi - 4;
    if (esi < memory<u32>(ebp + 8)) goto at5DB95A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x90A);  // LIBCRT_unmatched_00bf6713
at5DB95A:
    ebx = memory<u32>(esi);
    push(c, 1);
    ebp = 0;
    push(c, 8);
    ecx = esp + 0x6C;
    memory<u32>(esp + 0x6C) = ebp;
    memory<u32>(esp + 0x70) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x923);  // NativeString_Resize
    esi = memory<u32>(esp + 0x68);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x64);
    if (zero) goto at5DB991;
    eax = edi + 1;
    push(c, eax);
    push(c, game::exe::var::text::map_Icon);  // "map_Icon"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x93E);  // _memcpy
    esp += 0xCu;
at5DB991:
    ecx = memory<u32>(esp + 0x38);
    push(c, ecx);
    ecx = esp + 0x130;
    memory<u32>(esp + 0x228) = 0xFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x95D);  // NativeString_FromInt
    edx = esp + 0x64;
    push(c, edx);
    ecx = esp + 0xF8;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x10u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x979);  // NativeString_Concat
    edx = memory<u32>(ebx);
    push(c, eax);
    eax = memory<u32>(edx + 0x2C);
    ecx = ebx;
    memory<u8>(esp + 0x228) = u8(0x11u);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x98B);
    eax = memory<u32>(esp + 0xF8);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x10u);
    if (zero) goto at5DBA08;
    ecx = memory<u32>(esp + 0xF4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x9B1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x9B8);  // SizedStoragePool_ReturnBlock
at5DBA08:
    ecx = memory<u32>(esp + 0x130);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0xFu);
    if (zero) goto at5DBA35;
    eax = memory<u32>(esp + 0x12C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x9DE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x9E5);  // SizedStoragePool_ReturnBlock
at5DBA35:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DBA57;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA00);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA07);  // SizedStoragePool_ReturnBlock
at5DBA57:
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA1C);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DBA8A;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::map_001_Icon);  // "map_001_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA37);  // _memcpy
    esp += 0xCu;
at5DBA8A:
    ecx = memory<u32>(esp + 0xA4);
    edx = esp + 0x20C;
    push(c, edx);
    push(c, 1);
    eax = esp + 0x34;
    push(c, eax);
    memory<u32>(esp + 0x230) = 0x12u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA60);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA67);  // GuiWidget_GetResolvedPosition
    push(c, eax);
    ecx = ebx;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA6F);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DBAE9;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA92);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xA99);  // SizedStoragePool_ReturnBlock
at5DBAE9:
    push(c, 1);
    esi = 0;
    push(c, 1);
    ecx = esp + 0xA4;
    memory<u32>(esp + 0xA4) = esi;
    memory<u32>(esp + 0xA8) = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xAB9);  // NativeString_Resize
    edi = memory<u32>(esp + 0xA0);
    { const u32 left = edi, right = esi, result = u32(left - right); zero = result == 0; }
    ebp = memory<u32>(esp + 0x9C);
    if (zero) goto at5DBB2D;
    ecx = ebp + 1;
    push(c, ecx);
    push(c, game::exe::var::rdata::rdata_CE7898);
    push(c, edi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xADA);  // _memcpy
    esp += 0xCu;
at5DBB2D:
    esi = memory<u32>(esp + 0x1C);
    { const u32 result = u32(esi); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0x13u;
    if (!zero) goto at5DBB45;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xAF5);  // LIBCRT_unmatched_00bf6713
at5DBB45:
    edx = memory<u32>(esp + 0x20);
    if (edx < memory<u32>(esi + 8)) goto at5DBB53;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB03);  // LIBCRT_unmatched_00bf6713
at5DBB53:
    eax = memory<u32>(esp + 0x20);
    if (eax < memory<u32>(esi + 8)) goto at5DBB61;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB11);  // LIBCRT_unmatched_00bf6713
at5DBB61:
    esi = memory<u32>(esp + 0x20);
    push(c, 0x7FFFFFFFu);
    push(c, 0x7FFFFFFFu);
    ecx = esp + 0xA4;
    esi += 0x20u;
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB31);  // NativeString_ReverseFindHeader
    eax += 1;
    push(c, eax);
    edx = esp + 0x2C;
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB41);  // NativeString_Substring
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBBB0;
    push(c, 1);
    eax = ebp + 1;
    push(c, eax);
    push(c, edi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB59);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB60);  // SizedStoragePool_ReturnBlock
at5DBBB0:
    eax = memory<u32>(esp + 0x28);
    if (eax == 0) goto at5DBBD0;
    push(c, game::exe::var::text::scn);  // ".scn"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB73);  // _strstr
    esp += 8;
    if (eax == 0) goto at5DBBD0;
    eax -= memory<u32>(esp + 0x28);
    goto at5DBBD3;
at5DBBD0:
    eax |= 0xFFFFFFFFu;
at5DBBD3:
    push(c, eax);
    ebp = 0;
    push(c, ebp);
    eax = esp + 0xCC;
    push(c, eax);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xB98);  // NativeString_Substring
    esi = eax;
    ecx = esp + 0x24;
    { const u32 left = ecx, right = esi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x16u);
    if (zero) goto at5DBC1E;
    eax = memory<u32>(esi);
    push(c, 1);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xBB4);  // NativeString_Resize
    if (memory<u32>(esi) == ebp) goto at5DBC1E;
    edx = memory<u32>(esp + 0x24);
    eax = memory<u32>(esi + 4);
    ecx = memory<u32>(esp + 0x28);
    push(c, edx);
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xBCB);  // _memcpy
    esp += 0xCu;
at5DBC1E:
    ecx = memory<u32>(esp + 0xC8);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBC4B;
    eax = memory<u32>(esp + 0xC4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xBF4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xBFB);  // SizedStoragePool_ReturnBlock
at5DBC4B:
    push(c, 1);
    push(c, 0x17u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xC10);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DBC7E;
    edx = memory<u32>(esp + 0x14);
    edx += 1;
    push(c, edx);
    push(c, game::exe::var::text::guidefault_noalpha_mshd);  // "guidefault_noalpha.mshd"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xC2B);  // _memcpy
    esp += 0xCu;
at5DBC7E:
    eax = esp + 0x14;
    push(c, eax);
    ecx = ebx;
    memory<u8>(esp + 0x228) = u8(0x17u);
    enter(c, esp, game::exe::fn::render::BSP_GuiIcon_SetShaderName, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xC42);  // GuiIcon_SetShaderName
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBCB9;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xC62);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xC69);  // SizedStoragePool_ReturnBlock
at5DBCB9:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x7C;
    memory<u32>(esp + 0x7C) = ebp;
    memory<u32>(esp + 0x80) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xC81);  // NativeString_Resize
    esi = memory<u32>(esp + 0x78);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x74);
    if (zero) goto at5DBCEF;
    ecx = edi + 1;
    push(c, ecx);
    push(c, game::exe::var::text::C_tga);  // "_C.tga"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xC9C);  // _memcpy
    esp += 0xCu;
at5DBCEF:
    push(c, 0x14u);
    push(c, ebp);
    edx = esp + 0x15C;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x18u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xCBB);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0xD8;
    memory<u8>(esp + 0x228) = u8(0x19u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xCD5);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x74;
    push(c, ecx);
    edx = esp + 0x180;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x1Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xCF1);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1A4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1AC) = x0.u[0];
    memory<u32>(esp + 0x1B0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, ebp);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x1Bu);
    memory<u32>(esp + 0x1B8) = x0.u[0];
    memory<u32>(esp + 0x1BC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xD39);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x180);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x1Au);
    if (zero) goto at5DBDB6;
    ecx = memory<u32>(esp + 0x17C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xD5F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xD66);  // SizedStoragePool_ReturnBlock
at5DBDB6:
    ecx = memory<u32>(esp + 0xD8);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x19u);
    if (zero) goto at5DBDE3;
    eax = memory<u32>(esp + 0xD4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xD8C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xD93);  // SizedStoragePool_ReturnBlock
at5DBDE3:
    ecx = memory<u32>(esp + 0x158);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x18u);
    if (zero) goto at5DBE10;
    eax = memory<u32>(esp + 0x154);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xDB9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xDC0);  // SizedStoragePool_ReturnBlock
at5DBE10:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBE2F;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xDD8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xDDF);  // SizedStoragePool_ReturnBlock
at5DBE2F:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x9C;
    memory<u32>(esp + 0x9C) = ebp;
    memory<u32>(esp + 0xA0) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xDFD);  // NativeString_Resize
    esi = memory<u32>(esp + 0x98);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x94);
    if (zero) goto at5DBE71;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::D_tga);  // "_D.tga"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xE1E);  // _memcpy
    esp += 0xCu;
at5DBE71:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0xBC;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x1Cu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xE3D);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x178;
    memory<u8>(esp + 0x228) = u8(0x1Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xE57);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x94;
    push(c, ecx);
    edx = esp + 0xE8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x1Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xE76);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1E4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1EC) = x0.u[0];
    memory<u32>(esp + 0x1F0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x1Fu);
    memory<u32>(esp + 0x1F8) = x0.u[0];
    memory<u32>(esp + 0x1FC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xEBF);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xE8);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x1Eu);
    if (zero) goto at5DBF3C;
    ecx = memory<u32>(esp + 0xE4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xEE5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xEEC);  // SizedStoragePool_ReturnBlock
at5DBF3C:
    ecx = memory<u32>(esp + 0x178);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x1Du);
    if (zero) goto at5DBF69;
    eax = memory<u32>(esp + 0x174);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xF12);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xF19);  // SizedStoragePool_ReturnBlock
at5DBF69:
    ecx = memory<u32>(esp + 0xB8);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x1Cu);
    if (zero) goto at5DBF96;
    eax = memory<u32>(esp + 0xB4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xF3F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xF46);  // SizedStoragePool_ReturnBlock
at5DBF96:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DBFB5;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xF5E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xF65);  // SizedStoragePool_ReturnBlock
at5DBFB5:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x8C;
    memory<u32>(esp + 0x8C) = ebp;
    memory<u32>(esp + 0x90) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xF83);  // NativeString_Resize
    esi = memory<u32>(esp + 0x88);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x84);
    if (zero) goto at5DBFF7;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::E_tga);  // "_E.tga"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xFA4);  // _memcpy
    esp += 0xCu;
at5DBFF7:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0x154;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x20u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xFC3);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x108;
    memory<u8>(esp + 0x228) = u8(0x21u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xFDD);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x84;
    push(c, ecx);
    edx = esp + 0x148;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x22u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0xFFC);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1C4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1CC) = x0.u[0];
    memory<u32>(esp + 0x1D0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 2);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x23u);
    memory<u32>(esp + 0x1D8) = x0.u[0];
    memory<u32>(esp + 0x1DC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1045);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x148);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x22u);
    if (zero) goto at5DC0C2;
    ecx = memory<u32>(esp + 0x144);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x106B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1072);  // SizedStoragePool_ReturnBlock
at5DC0C2:
    ecx = memory<u32>(esp + 0x108);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x21u);
    if (zero) goto at5DC0EF;
    eax = memory<u32>(esp + 0x104);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1098);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x109F);  // SizedStoragePool_ReturnBlock
at5DC0EF:
    ecx = memory<u32>(esp + 0x150);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x20u);
    if (zero) goto at5DC11C;
    eax = memory<u32>(esp + 0x14C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x10C5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x10CC);  // SizedStoragePool_ReturnBlock
at5DC11C:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC13B;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x10E4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x10EB);  // SizedStoragePool_ReturnBlock
at5DC13B:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x54;
    memory<u32>(esp + 0x54) = ebp;
    memory<u32>(esp + 0x58) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1100);  // NativeString_Resize
    esi = memory<u32>(esp + 0x50);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x4C);
    if (zero) goto at5DC16E;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::ICH_tga);  // "_ICH.tga"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x111B);  // _memcpy
    esp += 0xCu;
at5DC16E:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0x12C;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x24u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x113A);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x160;
    memory<u8>(esp + 0x228) = u8(0x25u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1154);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x4C;
    push(c, ecx);
    edx = esp + 0x118;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x26u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1170);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x194;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x19C) = x0.u[0];
    memory<u32>(esp + 0x1A0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 3);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x27u);
    memory<u32>(esp + 0x1A8) = x0.u[0];
    memory<u32>(esp + 0x1AC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x11B9);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x118);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x26u);
    if (zero) goto at5DC236;
    ecx = memory<u32>(esp + 0x114);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x11DF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x11E6);  // SizedStoragePool_ReturnBlock
at5DC236:
    ecx = memory<u32>(esp + 0x160);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x25u);
    if (zero) goto at5DC263;
    eax = memory<u32>(esp + 0x15C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x120C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1213);  // SizedStoragePool_ReturnBlock
at5DC263:
    ecx = memory<u32>(esp + 0x128);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x24u);
    if (zero) goto at5DC290;
    eax = memory<u32>(esp + 0x124);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1239);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1240);  // SizedStoragePool_ReturnBlock
at5DC290:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC2AF;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1258);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x125F);  // SizedStoragePool_ReturnBlock
at5DC2AF:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x74;
    memory<u32>(esp + 0x74) = ebp;
    memory<u32>(esp + 0x78) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1274);  // NativeString_Resize
    esi = memory<u32>(esp + 0x70);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x6C);
    if (zero) goto at5DC2E2;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::ICL_tga);  // "_ICL.tga"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x128F);  // _memcpy
    esp += 0xCu;
at5DC2E2:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0x144;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x28u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x12AE);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x138;
    memory<u8>(esp + 0x228) = u8(0x29u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x12C8);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x6C;
    push(c, ecx);
    edx = esp + 0x170;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x2Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x12E4);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1B4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1BC) = x0.u[0];
    memory<u32>(esp + 0x1C0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 4);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x2Bu);
    memory<u32>(esp + 0x1C8) = x0.u[0];
    memory<u32>(esp + 0x1CC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x132D);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x170);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x2Au);
    if (zero) goto at5DC3AA;
    ecx = memory<u32>(esp + 0x16C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1353);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x135A);  // SizedStoragePool_ReturnBlock
at5DC3AA:
    ecx = memory<u32>(esp + 0x138);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x29u);
    if (zero) goto at5DC3D7;
    eax = memory<u32>(esp + 0x134);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1380);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1387);  // SizedStoragePool_ReturnBlock
at5DC3D7:
    ecx = memory<u32>(esp + 0x140);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x28u);
    if (zero) goto at5DC404;
    eax = memory<u32>(esp + 0x13C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x13AD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x13B4);  // SizedStoragePool_ReturnBlock
at5DC404:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC423;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x13CC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x13D3);  // SizedStoragePool_ReturnBlock
at5DC423:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x84;
    memory<u32>(esp + 0x84) = ebp;
    memory<u32>(esp + 0x88) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x13F1);  // NativeString_Resize
    esi = memory<u32>(esp + 0x80);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x7C);
    if (zero) goto at5DC462;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::ICM_tga);  // "_ICM.tga"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x140F);  // _memcpy
    esp += 0xCu;
at5DC462:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0xD4;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x2Cu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x142E);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x228) = u8(0x2Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1448);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x7C;
    push(c, ecx);
    edx = esp + 0x168;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x2Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1464);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1D4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1DC) = x0.u[0];
    memory<u32>(esp + 0x1E0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 5);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x2Fu);
    memory<u32>(esp + 0x1E8) = x0.u[0];
    memory<u32>(esp + 0x1EC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x14AD);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x168);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x2Eu);
    if (zero) goto at5DC52A;
    ecx = memory<u32>(esp + 0x164);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x14D3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x14DA);  // SizedStoragePool_ReturnBlock
at5DC52A:
    ecx = memory<u32>(esp + 0xC0);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x2Du);
    if (zero) goto at5DC557;
    eax = memory<u32>(esp + 0xBC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1500);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1507);  // SizedStoragePool_ReturnBlock
at5DC557:
    ecx = memory<u32>(esp + 0xD0);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x2Cu);
    if (zero) goto at5DC584;
    eax = memory<u32>(esp + 0xCC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x152D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1534);  // SizedStoragePool_ReturnBlock
at5DC584:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC5A3;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x154C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1553);  // SizedStoragePool_ReturnBlock
at5DC5A3:
    push(c, 1);
    push(c, 8);
    ecx = esp + 0x94;
    memory<u32>(esp + 0x94) = ebp;
    memory<u32>(esp + 0x98) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1571);  // NativeString_Resize
    esi = memory<u32>(esp + 0x90);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x8C);
    if (zero) goto at5DC5E5;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::ICS_tga);  // "_ICS.tga"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1592);  // _memcpy
    esp += 0xCu;
at5DC5E5:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0x104;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x30u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x15B1);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0xF0;
    memory<u8>(esp + 0x228) = u8(0x31u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x15CB);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x8C;
    push(c, ecx);
    edx = esp + 0xE0;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x32u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x15EA);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1F4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1FC) = x0.u[0];
    memory<u32>(esp + 0x200) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 6);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x33u);
    memory<u32>(esp + 0x208) = x0.u[0];
    memory<u32>(esp + 0x20C) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1633);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xE0);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x32u);
    if (zero) goto at5DC6B0;
    ecx = memory<u32>(esp + 0xDC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1659);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1660);  // SizedStoragePool_ReturnBlock
at5DC6B0:
    ecx = memory<u32>(esp + 0xF0);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x31u);
    if (zero) goto at5DC6DD;
    eax = memory<u32>(esp + 0xEC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1686);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x168D);  // SizedStoragePool_ReturnBlock
at5DC6DD:
    ecx = memory<u32>(esp + 0x100);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x30u);
    if (zero) goto at5DC70A;
    eax = memory<u32>(esp + 0xFC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x16B3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x16BA);  // SizedStoragePool_ReturnBlock
at5DC70A:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC729;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x16D2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x16D9);  // SizedStoragePool_ReturnBlock
at5DC729:
    push(c, 1);
    push(c, 6);
    ecx = esp + 0x4C;
    memory<u32>(esp + 0x4C) = ebp;
    memory<u32>(esp + 0x50) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x16EE);  // NativeString_Resize
    esi = memory<u32>(esp + 0x48);
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    edi = memory<u32>(esp + 0x44);
    if (zero) goto at5DC75C;
    edx = edi + 1;
    push(c, edx);
    push(c, game::exe::var::text::S_tga);  // "_S.tga"
    push(c, esi);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1709);  // _memcpy
    esp += 0xCu;
at5DC75C:
    push(c, 0x14u);
    push(c, ebp);
    eax = esp + 0xB0;
    push(c, eax);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x34u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1728);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x120;
    memory<u8>(esp + 0x228) = u8(0x35u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1742);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x44;
    push(c, ecx);
    edx = esp + 0x110;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x36u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x175E);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x184;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x18C) = x0.u[0];
    memory<u32>(esp + 0x190) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 7);
    ecx = ebx;
    memory<u8>(esp + 0x230) = u8(0x37u);
    memory<u32>(esp + 0x198) = x0.u[0];
    memory<u32>(esp + 0x19C) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x17A7);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x110);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x36u);
    if (zero) goto at5DC824;
    ecx = memory<u32>(esp + 0x10C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x17CD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x17D4);  // SizedStoragePool_ReturnBlock
at5DC824:
    ecx = memory<u32>(esp + 0x120);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x35u);
    if (zero) goto at5DC851;
    eax = memory<u32>(esp + 0x11C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x17FA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1801);  // SizedStoragePool_ReturnBlock
at5DC851:
    ecx = memory<u32>(esp + 0xAC);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x34u);
    if (zero) goto at5DC87E;
    eax = memory<u32>(esp + 0xA8);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1827);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x182E);  // SizedStoragePool_ReturnBlock
at5DC87E:
    { const u32 left = esi, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x15u);
    if (zero) goto at5DC89D;
    push(c, 1);
    eax = edi + 1;
    push(c, eax);
    push(c, esi);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1846);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x184D);  // SizedStoragePool_ReturnBlock
at5DC89D:
    ecx = memory<u32>(esp + 0x28);
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DC8C7;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1870);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1877);  // SizedStoragePool_ReturnBlock
at5DC8C7:
    edx = memory<u32>(esp + 0x1C);
    eax = memory<u32>(esp + 0x20);
    if (eax < memory<u32>(edx + 8)) goto at5DC8D9;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1889);  // LIBCRT_unmatched_00bf6713
at5DC8D9:
    memory<u32>(esp + 0x20) += 0x434u;
    memory<u32>(esp + 0x38) += 1;
    ebx = memory<u32>(esp + 0x34);
    ebp = 0;
    goto at5DB812;
at5DC8F1:
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x18B2);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DC920;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::map_001_Icon);  // "map_001_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x18CD);  // _memcpy
    esp += 0xCu;
at5DC920:
    ecx = memory<u32>(esp + 0xA4);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x38u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x18EE);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x18F8);
    eax = memory<u32>(esp + 0x18);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DC971;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x191A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1921);  // SizedStoragePool_ReturnBlock
at5DC971:
    esi = 0;
at5DC973:
    ecx = memory<u32>(ebx + 0x1F8);
    if (ecx == ebp) goto at5DC9BA;
    eax = memory<u32>(ebx + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at5DC9BA;
    if (ecx == ebp) goto at5DC99F;
    eax = memory<u32>(ebx + 0x1FC);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at5DC9A4;
at5DC99F:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1954);  // LIBCRT_unmatched_00bf6713
at5DC9A4:
    ecx = memory<u32>(ebx + 0x1F8);
    ecx = memory<u32>(ecx + esi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1965);
    esi += 1;
    goto at5DC973;
at5DC9BA:
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x197F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DC9ED;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::unlock_Group);  // "unlock_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x199A);  // _memcpy
    esp += 0xCu;
at5DC9ED:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x39u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x19B7);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCA2F;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x19D8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x19DF);  // SizedStoragePool_ReturnBlock
at5DCA2F:
    push(c, 1);
    push(c, 0xFu);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x19F4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCA62;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::unlock_FrameBox);  // "unlock_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1A0F);  // _memcpy
    esp += 0xCu;
at5DCA62:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 0x3Au;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1A2B);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x20) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCAA4;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1A4D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1A54);  // SizedStoragePool_ReturnBlock
at5DCAA4:
    ecx = memory<u32>(ebx + 0x20);
    push(c, 1);
    eax = ebx + 0xC;
    push(c, eax);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1A62);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 9);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1A77);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCAE5;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::lock_Icon);  // "lock_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1A92);  // _memcpy
    esp += 0xCu;
at5DCAE5:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x22C) = 0x3Bu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1AAE);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x24) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCB27;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1AD0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1AD7);  // SizedStoragePool_ReturnBlock
at5DCB27:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1AEC);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCB5A;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::noseart_Group);  // "noseart_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1B07);  // _memcpy
    esp += 0xCu;
at5DCB5A:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x3Cu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1B24);  // GuiWidget_FindChildByName
    edi = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCBA0;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1B49);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1B50);  // SizedStoragePool_ReturnBlock
at5DCBA0:
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1B65);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCBD3;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::New_5_Text);  // "New_5_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1B80);  // _memcpy
    esp += 0xCu;
at5DCBD3:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x22C) = 0x3Du;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1B9C);  // GuiWidget_FindChildByName
    esi = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCC18;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1BC1);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1BC8);  // SizedStoragePool_ReturnBlock
at5DCC18:
    push(c, 1);
    push(c, game::exe::var::rdata::rdata_CE3A90);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setText, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1BD6);  // GuiText_SetLocalisedCString
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x44;
    memory<u32>(esp + 0x44) = ebp;
    memory<u32>(esp + 0x48) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1BEB);  // NativeString_Resize
    eax = memory<u32>(esp + 0x40);
    if (eax == ebp) goto at5DCC59;
    ecx = memory<u32>(esp + 0x3C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::FE_multi_lobby_noseart);  // "FE.multi_lobby_noseart"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1C06);  // _memcpy
    esp += 0xCu;
at5DCC59:
    fpu.push(memory<float>(game::exe::var::rdata::rdata_CF2318));
    push(c, 1);
    push(c, ecx);
    edx = esp + 0x44;
    memory<float>(esp) = float(fpu.pop());
    push(c, edx);
    ecx = esi;
    memory<u32>(esp + 0x230) = 0x3Eu;
    enter(c, esp, game::exe::fn::hud::BSP_GuiText_SetEllipsizedSource, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1C2C);  // GuiText_SetEllipsizedSource
    eax = memory<u32>(esp + 0x40);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCCA6;
    ecx = memory<u32>(esp + 0x3C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1C4F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1C56);  // SizedStoragePool_ReturnBlock
at5DCCA6:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1C6B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCCD9;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::noseart_FrameBox);  // "noseart_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1C86);  // _memcpy
    esp += 0xCu;
at5DCCD9:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x22C) = 0x3Fu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1CA2);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x28) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCD1F;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1CC8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1CCF);  // SizedStoragePool_ReturnBlock
at5DCD1F:
    ecx = memory<u32>(ebx + 0x28);
    push(c, 1);
    esi = ebx + 0xC;
    push(c, esi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1CDD);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x34;
    memory<u32>(esp + 0x34) = ebp;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1CF2);  // NativeString_Resize
    eax = memory<u32>(esp + 0x30);
    if (eax == ebp) goto at5DCD60;
    ecx = memory<u32>(esp + 0x2C);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::noseart_Icon);  // "noseart_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1D0D);  // _memcpy
    esp += 0xCu;
at5DCD60:
    push(c, 1);
    edx = esp + 0x30;
    push(c, edx);
    ecx = edi;
    memory<u32>(esp + 0x22C) = 0x40u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1D29);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x2C) = eax;
    eax = memory<u32>(esp + 0x30);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DCDA6;
    ecx = memory<u32>(esp + 0x2C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1D4F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1D56);  // SizedStoragePool_ReturnBlock
at5DCDA6:
    push(c, 1);
    push(c, 0xAu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1D6B);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCDD9;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::chat_Group);  // "chat_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1D86);  // _memcpy
    esp += 0xCu;
at5DCDD9:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x41u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1DA3);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x130) = eax;
    eax = memory<u32>(esp + 0x18);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCE22;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1DCB);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1DD2);  // SizedStoragePool_ReturnBlock
at5DCE22:
    push(c, 1);
    push(c, 0x13u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1DE7);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCE55;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::ChatModeGlobal_Icon);  // "ChatModeGlobal_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1E02);  // _memcpy
    esp += 0xCu;
at5DCE55:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x42u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1E22);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x144) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCE9E;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1E47);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1E4E);  // SizedStoragePool_ReturnBlock
at5DCE9E:
    ecx = memory<u32>(ebx + 0x144);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1E5B);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1E70);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCEDE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::ChatModeUSA_Icon);  // "ChatModeUSA_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1E8B);  // _memcpy
    esp += 0xCu;
at5DCEDE:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x43u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1EAB);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x148) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCF27;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1ED0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1ED7);  // SizedStoragePool_ReturnBlock
at5DCF27:
    ecx = memory<u32>(ebx + 0x148);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1EE4);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1EF9);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCF67;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::ChatModeIJN_Icon);  // "ChatModeIJN_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1F14);  // _memcpy
    esp += 0xCu;
at5DCF67:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x44u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1F34);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x14C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DCFB0;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1F59);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1F60);  // SizedStoragePool_ReturnBlock
at5DCFB0:
    ecx = memory<u32>(ebx + 0x14C);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1F6D);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0xCu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1F82);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DCFF0;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::chat_Clipbox);  // "chat_Clipbox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1F9D);  // _memcpy
    esp += 0xCu;
at5DCFF0:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x45u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1FBD);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x1B8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD039;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1FE2);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1FE9);  // SizedStoragePool_ReturnBlock
at5DD039:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x1FFE);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD06C;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::textbox_Group);  // "textbox_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2019);  // _memcpy
    esp += 0xCu;
at5DD06C:
    ecx = memory<u32>(ebx + 0x1B8);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x46u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2039);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x134) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD0B5;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x205E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2065);  // SizedStoragePool_ReturnBlock
at5DD0B5:
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x207A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD0E8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::MessageTemplate_Text);  // "MessageTemplate_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2095);  // _memcpy
    esp += 0xCu;
at5DD0E8:
    ecx = memory<u32>(ebx + 0x134);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x47u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x20B5);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x1B4) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD131;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x20DA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x20E1);  // SizedStoragePool_ReturnBlock
at5DD131:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x20F6);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD164;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::chat_FrameBox);  // "chat_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2111);  // _memcpy
    esp += 0xCu;
at5DD164:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x48u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2131);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x150) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD1AD;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2156);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x215D);  // SizedStoragePool_ReturnBlock
at5DD1AD:
    ecx = memory<u32>(ebx + 0x150);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x216A);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x217F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD1ED;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_back_Icon);  // "scroll_back_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x219A);  // _memcpy
    esp += 0xCu;
at5DD1ED:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x49u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x21BA);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x140) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD236;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x21DF);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x21E6);  // SizedStoragePool_ReturnBlock
at5DD236:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x21FB);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD269;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_up_Icon);  // "scroll_up_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2216);  // _memcpy
    esp += 0xCu;
at5DD269:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Au;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2236);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x138) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD2B2;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x225B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2262);  // SizedStoragePool_ReturnBlock
at5DD2B2:
    ecx = memory<u32>(ebx + 0x138);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x226F);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2284);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD2F2;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_down_Icon);  // "scroll_down_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x229F);  // _memcpy
    esp += 0xCu;
at5DD2F2:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Bu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x22BF);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x13C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD33B;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x22E4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x22EB);  // SizedStoragePool_ReturnBlock
at5DD33B:
    ecx = memory<u32>(ebx + 0x13C);
    push(c, ebp);
    push(c, esi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x22F8);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x230D);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD37B;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_slider_FrameBox);  // "scroll_slider_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2328);  // _memcpy
    esp += 0xCu;
at5DD37B:
    ecx = memory<u32>(ebx + 0x130);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Cu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2348);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x154) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DD3C4;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x236D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2374);  // SizedStoragePool_ReturnBlock
at5DD3C4:
    ecx = memory<u32>(ebx + 0x154);
    push(c, ebp);
    edi = ebx + 0xC;
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2384);  // GuiWidget_SetListenerFields
    eax = memory<u32>(ebx + 0x134);
    esi = ebx + 0x158;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_AttachContent, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2398);  // GuiScroller_AttachContent
    ecx = memory<u32>(ebx + 0x140);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x23A3);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0x154);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x23B5);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0x13C);
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    edx = memory<u32>(ebx + 0x138);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x5C));
    eax = memory<u32>(ebx + 0x154);
    push(c, ecx);
    push(c, edx);
    push(c, ecx);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x23EC);  // GuiScroller_AttachScrollBar
    ecx = memory<u32>(ebx + 0x134);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x23F7);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0x1B8);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2409);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x38));
    ecx = esi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x242B);  // GuiScroller_SetScrollRange
    push(c, 1);
    push(c, 0xBu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2440);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD4AE;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::event_Group);  // "event_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x245B);  // _memcpy
    esp += 0xCu;
at5DD4AE:
    ecx = memory<u32>(ebx + 0x14);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Du;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2478);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xB0) = eax;
    eax = memory<u32>(esp + 0x18);
    esi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD4F7;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x24A0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x24A7);  // SizedStoragePool_ReturnBlock
at5DD4F7:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x24BC);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD52A;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::event_Clipbox);  // "event_Clipbox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x24D7);  // _memcpy
    esp += 0xCu;
at5DD52A:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Eu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x24F7);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x12C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD573;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x251C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2523);  // SizedStoragePool_ReturnBlock
at5DD573:
    push(c, 1);
    push(c, 0xDu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2538);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD5A6;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::textbox_Group);  // "textbox_Group"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2553);  // _memcpy
    esp += 0xCu;
at5DD5A6:
    ecx = memory<u32>(ebx + 0x12C);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x4Fu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2573);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xB4) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD5EF;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2598);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x259F);  // SizedStoragePool_ReturnBlock
at5DD5EF:
    push(c, 1);
    push(c, 0x14u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x25B4);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD622;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::MessageTemplate_Text);  // "MessageTemplate_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x25CF);  // _memcpy
    esp += 0xCu;
at5DD622:
    ecx = memory<u32>(ebx + 0xB4);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x50u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x25EF);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x128) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD66B;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2614);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x261B);  // SizedStoragePool_ReturnBlock
at5DD66B:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2630);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD69E;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::event_FrameBox);  // "event_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x264B);  // _memcpy
    esp += 0xCu;
at5DD69E:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x51u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x266B);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xC4) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD6E7;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2690);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2697);  // SizedStoragePool_ReturnBlock
at5DD6E7:
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x26AC);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD71A;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_back_Icon);  // "scroll_back_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x26C7);  // _memcpy
    esp += 0xCu;
at5DD71A:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x52u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x26E7);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xC0) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD763;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x270C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2713);  // SizedStoragePool_ReturnBlock
at5DD763:
    push(c, 1);
    push(c, 0xEu);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2728);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD796;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_up_Icon);  // "scroll_up_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2743);  // _memcpy
    esp += 0xCu;
at5DD796:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x53u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2763);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xB8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD7DF;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2788);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x278F);  // SizedStoragePool_ReturnBlock
at5DD7DF:
    ecx = memory<u32>(ebx + 0xB8);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x279C);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x27B1);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD81F;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_down_Icon);  // "scroll_down_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x27CC);  // _memcpy
    esp += 0xCu;
at5DD81F:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x54u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x27EC);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xBC) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD868;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2811);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2818);  // SizedStoragePool_ReturnBlock
at5DD868:
    ecx = memory<u32>(ebx + 0xBC);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2825);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x16u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x283A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD8A8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_slider_FrameBox);  // "scroll_slider_FrameBox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2855);  // _memcpy
    esp += 0xCu;
at5DD8A8:
    ecx = memory<u32>(ebx + 0xB0);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x55u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2875);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0xC8) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DD8F1;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x289A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x28A1);  // SizedStoragePool_ReturnBlock
at5DD8F1:
    ecx = memory<u32>(ebx + 0xC8);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x28AE);  // GuiWidget_SetListenerFields
    eax = memory<u32>(ebx + 0xB4);
    esi = ebx + 0xCC;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_AttachContent, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x28C2);  // GuiScroller_AttachContent
    ecx = memory<u32>(ebx + 0xC0);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x28CD);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0xC8);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x28DF);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0xBC);
    memory<float>(esp + 0x5C) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x34));
    edx = memory<u32>(ebx + 0xB8);
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x5C));
    eax = memory<u32>(ebx + 0xC8);
    push(c, ecx);
    push(c, edx);
    push(c, ecx);
    memory<float>(esp + 0x40) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x40));
    ecx = esi;
    memory<float>(esp) = float(fpu.pop());
    push(c, eax);
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_AttachScrollBar, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2916);  // GuiScroller_AttachScrollBar
    ecx = memory<u32>(ebx + 0xB4);
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2921);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    ecx = memory<u32>(ebx + 0x12C);
    memory<float>(esp + 0x34) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiWidget_GetSize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2933);  // GuiWidget_GetSize
    fpu.push(memory<float>(eax + 4));
    memory<float>(esp + 0x5C) = float(fpu.pop());
    push(c, ecx);
    fpu.push(memory<float>(esp + 0x38));
    ecx = esi;
    fpu[0] = fpu.sub(fpu[0], memory<float>(esp + 0x60));
    memory<float>(esp + 0x38) = float(fpu.pop());
    fpu.push(memory<float>(esp + 0x38));
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2955);  // GuiScroller_SetScrollRange
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x296A);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DD9D8;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::Settings_Listbox);  // "Settings_Listbox"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2985);  // _memcpy
    esp += 0xCu;
at5DD9D8:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x56u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x29A2);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x228) = eax;
    eax = memory<u32>(esp + 0x18);
    esi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDA21;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x29CA);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x29D1);  // SizedStoragePool_ReturnBlock
at5DDA21:
    ecx = memory<u32>(ebx + 0x228);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x29DE);  // GuiWidget_SetListenerFields
    eax = memory<u32>(ebx + 0x228);
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEF0B8); x0 = {}; x0.u[0] = bits; }
    memory<u8>(eax + 0x141) = u8(1);
    eax = memory<u32>(ebx + 0x228);
    memory<u32>(eax + 0x12C) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_CEE600); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    memory<u32>(eax + 0x130) = x0.u[0];
    x0 = {};
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(eax + 0x134) = x0.u[0];
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2A31);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DDA9F;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::setting_name_Text);  // "setting_name_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2A4C);  // _memcpy
    esp += 0xCu;
at5DDA9F:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x57u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2A69);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x218) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDAE5;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2A8E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2A95);  // SizedStoragePool_ReturnBlock
at5DDAE5:
    ecx = memory<u32>(ebx + 0x218);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2AA3);
    push(c, 1);
    push(c, 0x12u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2AB8);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DDB26;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::setting_value_Text);  // "setting_value_Text"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2AD3);  // _memcpy
    esp += 0xCu;
at5DDB26:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x58u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2AF0);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x21C) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDB6C;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2B15);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2B1C);  // SizedStoragePool_ReturnBlock
at5DDB6C:
    ecx = memory<u32>(ebx + 0x21C);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, ebp);
    enter(c, esp, edx, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2B2A);
    push(c, 1);
    push(c, 0x10u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2B3F);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DDBAD;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_left_Icon);  // "scroll_left_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2B5A);  // _memcpy
    esp += 0xCu;
at5DDBAD:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x59u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2B77);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x220) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDBF3;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2B9C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2BA3);  // SizedStoragePool_ReturnBlock
at5DDBF3:
    ecx = memory<u32>(ebx + 0x220);
    push(c, ebp);
    push(c, edi);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2BB0);  // GuiWidget_SetListenerFields
    push(c, 1);
    push(c, 0x11u);
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x1C) = ebp;
    memory<u32>(esp + 0x20) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2BC5);  // NativeString_Resize
    eax = memory<u32>(esp + 0x18);
    if (eax == ebp) goto at5DDC33;
    ecx = memory<u32>(esp + 0x14);
    ecx += 1;
    push(c, ecx);
    push(c, game::exe::var::text::scroll_right_Icon);  // "scroll_right_Icon"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2BE0);  // _memcpy
    esp += 0xCu;
at5DDC33:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x18;
    push(c, edx);
    memory<u32>(esp + 0x22C) = 0x5Au;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2BFD);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x224) = eax;
    eax = memory<u32>(esp + 0x18);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = esi;
    if (zero) goto at5DDC79;
    ecx = memory<u32>(esp + 0x14);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2C22);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2C29);  // SizedStoragePool_ReturnBlock
at5DDC79:
    ecx = memory<u32>(ebx + 0x224);
    push(c, ebp);
    eax = ebx + 0xC;
    push(c, eax);
    enter(c, esp, game::exe::fn::menu::setListener, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2C39);  // GuiWidget_SetListenerFields
    eax = memory<u32>(game::exe::var::menus::main);
    esi = memory<u32>(eax + 0x5C);
    edi = memory<u32>(esi + 0x28);
    esi += 0x24u;
    { const u32 left = edi, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    memory<u32>(esp + 0x38) = 1;
    if (carry || zero) goto at5DDCA9;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2C59);  // LIBCRT_unmatched_00bf6713
at5DDCA9:
    memory<u32>(esp + 0x14) = esi;
    memory<u32>(esp + 0x18) = edi;
at5DDCB1:
    ecx = memory<u32>(game::exe::var::menus::main);
    esi = memory<u32>(ecx + 0x5C);
    edi = memory<u32>(esi + 0x2C);
    esi += 0x24u;
    if (memory<u32>(esi + 4) <= edi) goto at5DDCCA;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2C7A);  // LIBCRT_unmatched_00bf6713
at5DDCCA:
    eax = memory<u32>(esp + 0x14);
    if (eax == ebp) goto at5DDCD6;
    if (eax == esi) goto at5DDCDB;
at5DDCD6:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2C8B);  // LIBCRT_unmatched_00bf6713
at5DDCDB:
    push(c, game::exe::var::text::map_001_Icon);  // "map_001_Icon"
    ecx = esp + 0x48;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2C99);  // NativeString_Assign
    if (memory<u32>(esp + 0x18) == edi) goto at5DEB89;
    ecx = memory<u32>(ebx + 0x18);
    push(c, ecx);
    push(c, 1);
    edx = esp + 0x4C;
    push(c, edx);
    memory<u32>(esp + 0x230) = 0x5Bu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2CBE);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::clone, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2CC5);  // GuiWidget_CloneSubtree
    memory<u32>(esp + 0x34) = eax;
    eax = esp + 0x34;
    esi = ebx + 0x240;
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::other::fn_43DCA0, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2CDB);
    eax = memory<u32>(esp + 0x48);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DDD55;
    ecx = memory<u32>(esp + 0x44);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2CFE);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D05);  // SizedStoragePool_ReturnBlock
at5DDD55:
    edi = memory<u32>(esi + 8);
    if (memory<u32>(esi + 4) <= edi) goto at5DDD62;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D12);  // LIBCRT_unmatched_00bf6713
at5DDD62:
    eax = edi - 4;
    { const u32 left = eax, right = memory<u32>(esi + 8), result = u32(left - right); carry = left < right; zero = result == 0; }
    ebp = esi;
    memory<u32>(esp + 0x208) = edi;
    if (!carry && !zero) goto at5DDD78;
    if (eax >= memory<u32>(esi + 4)) goto at5DDD7D;
at5DDD78:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D2D);  // LIBCRT_unmatched_00bf6713
at5DDD7D:
    esi = edi - 4;
    if (esi < memory<u32>(ebp + 8)) goto at5DDD8A;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D3A);  // LIBCRT_unmatched_00bf6713
at5DDD8A:
    esi = memory<u32>(esi);
    push(c, game::exe::var::text::map_Icon);  // "map_Icon"
    ecx = esp + 0x90;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D4D);  // NativeString_Assign
    ecx = memory<u32>(esp + 0x38);
    push(c, ecx);
    ecx = esp + 0x120;
    memory<u32>(esp + 0x228) = 0x5Cu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_FromInt, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D69);  // NativeString_FromInt
    edx = esp + 0x8C;
    push(c, edx);
    ecx = esp + 0xAC;
    push(c, ecx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x5Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D88);  // NativeString_Concat
    edx = memory<u32>(esi);
    push(c, eax);
    eax = memory<u32>(edx + 0x2C);
    ecx = esi;
    memory<u8>(esp + 0x228) = u8(0x5Eu);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2D9A);
    eax = memory<u32>(esp + 0xAC);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x5Du);
    if (zero) goto at5DDE17;
    ecx = memory<u32>(esp + 0xA8);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2DC0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2DC7);  // SizedStoragePool_ReturnBlock
at5DDE17:
    ecx = memory<u32>(esp + 0x120);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x5Cu);
    if (zero) goto at5DDE44;
    eax = memory<u32>(esp + 0x11C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2DED);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2DF4);  // SizedStoragePool_ReturnBlock
at5DDE44:
    ecx = memory<u32>(esp + 0x90);
    edi |= 0xFFFFFFFFu;
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DDE73;
    eax = memory<u32>(esp + 0x8C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E1C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E23);  // SizedStoragePool_ReturnBlock
at5DDE73:
    push(c, game::exe::var::text::map_001_Icon);  // "map_001_Icon"
    ecx = esp + 0x80;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E34);  // NativeString_Assign
    ecx = esp + 0x20C;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    edx = esp + 0x84;
    push(c, edx);
    memory<u32>(esp + 0x230) = 0x5Fu;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E59);  // GuiWidget_FindChildByName
    ecx = eax;
    enter(c, esp, game::exe::fn::widget::place, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E60);  // GuiWidget_GetResolvedPosition
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::widget::setPlace, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E68);  // GuiWidget_SetResolvedPosition
    eax = memory<u32>(esp + 0x80);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DDEE1;
    ecx = memory<u32>(esp + 0x7C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E8A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E91);  // SizedStoragePool_ReturnBlock
at5DDEE1:
    push(c, game::exe::var::rdata::rdata_CE7898);
    ecx = esp + 0x70;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2E9F);  // NativeString_Assign
    edi = memory<u32>(esp + 0x14);
    { const u32 result = u32(edi); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0x60u;
    if (!zero) goto at5DDF07;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2EB7);  // LIBCRT_unmatched_00bf6713
at5DDF07:
    ebp = memory<u32>(esp + 0x18);
    if (ebp < memory<u32>(edi + 8)) goto at5DDF1F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2EC5);  // LIBCRT_unmatched_00bf6713
    if (ebp < memory<u32>(edi + 8)) goto at5DDF1F;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2ECF);  // LIBCRT_unmatched_00bf6713
at5DDF1F:
    push(c, 0x7FFFFFFFu);
    push(c, 0x7FFFFFFFu);
    eax = esp + 0x74;
    edi = ebp + 0x20;
    push(c, eax);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ReverseFindHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2EE8);  // NativeString_ReverseFindHeader
    eax += 1;
    push(c, eax);
    ecx = esp + 0x2C;
    push(c, ecx);
    ecx = edi;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2EF8);  // NativeString_Substring
    eax = memory<u32>(esp + 0x70);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DDF6F;
    ecx = memory<u32>(esp + 0x6C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2F18);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2F1F);  // SizedStoragePool_ReturnBlock
at5DDF6F:
    eax = memory<u32>(esp + 0x28);
    if (eax == 0) goto at5DDF8F;
    push(c, game::exe::var::text::scn);  // ".scn"
    push(c, eax);
    enter(c, esp, game::exe::fn::other::strstr, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2F32);  // _strstr
    esp += 8;
    if (eax == 0) goto at5DDF8F;
    eax -= memory<u32>(esp + 0x28);
    goto at5DDF92;
at5DDF8F:
    eax |= 0xFFFFFFFFu;
at5DDF92:
    push(c, eax);
    push(c, 0);
    edx = esp + 0x114;
    push(c, edx);
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2F56);  // NativeString_Substring
    edi = eax;
    eax = esp + 0x24;
    { const u32 left = eax, right = edi, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x63u);
    if (zero) goto at5DDFE1;
    eax = memory<u32>(edi);
    push(c, 1);
    push(c, eax);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Resize, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2F76);  // NativeString_Resize
    if (memory<u32>(edi) == 0) goto at5DDFE1;
    ecx = memory<u32>(esp + 0x24);
    edx = memory<u32>(edi + 4);
    eax = memory<u32>(esp + 0x28);
    push(c, ecx);
    push(c, edx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::memcpy, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2F8E);  // _memcpy
    esp += 0xCu;
at5DDFE1:
    ecx = memory<u32>(esp + 0x110);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE00E;
    eax = memory<u32>(esp + 0x10C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2FB7);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2FBE);  // SizedStoragePool_ReturnBlock
at5DE00E:
    push(c, game::exe::var::text::guidefault_noalpha_mshd);  // "guidefault_noalpha.mshd"
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2FCC);  // NativeString_Assign
    ecx = esp + 0x4C;
    push(c, ecx);
    ecx = esi;
    memory<u8>(esp + 0x228) = u8(0x64u);
    enter(c, esp, game::exe::fn::render::BSP_GuiIcon_SetShaderName, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x2FE0);  // GuiIcon_SetShaderName
    eax = memory<u32>(esp + 0x50);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE057;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3000);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3007);  // SizedStoragePool_ReturnBlock
at5DE057:
    push(c, game::exe::var::text::C_tga);  // "_C.tga"
    ecx = esp + 0x88;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3018);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0xE4;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x65u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3035);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0xF0;
    memory<u8>(esp + 0x228) = u8(0x66u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x304F);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x84;
    push(c, ecx);
    edx = esp + 0x100;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x67u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x306E);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x184;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x18C) = x0.u[0];
    memory<u32>(esp + 0x190) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 0);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x68u);
    memory<u32>(esp + 0x198) = x0.u[0];
    memory<u32>(esp + 0x19C) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x30B7);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x100);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x67u);
    if (zero) goto at5DE134;
    ecx = memory<u32>(esp + 0xFC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x30DD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x30E4);  // SizedStoragePool_ReturnBlock
at5DE134:
    ecx = memory<u32>(esp + 0xF0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x66u);
    if (zero) goto at5DE161;
    eax = memory<u32>(esp + 0xEC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x310A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3111);  // SizedStoragePool_ReturnBlock
at5DE161:
    ecx = memory<u32>(esp + 0xE0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x65u);
    if (zero) goto at5DE18E;
    eax = memory<u32>(esp + 0xDC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3137);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x313E);  // SizedStoragePool_ReturnBlock
at5DE18E:
    ecx = memory<u32>(esp + 0x88);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE1BB;
    eax = memory<u32>(esp + 0x84);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3164);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x316B);  // SizedStoragePool_ReturnBlock
at5DE1BB:
    push(c, game::exe::var::text::D_tga);  // "_D.tga"
    ecx = esp + 0x98;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x317C);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x16C;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x69u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3199);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0xC0;
    memory<u8>(esp + 0x228) = u8(0x6Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x31B3);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x94;
    push(c, ecx);
    edx = esp + 0xD0;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x6Bu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x31D2);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1F4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1FC) = x0.u[0];
    memory<u32>(esp + 0x200) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 1);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x6Cu);
    memory<u32>(esp + 0x208) = x0.u[0];
    memory<u32>(esp + 0x20C) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x321B);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xD0);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Bu);
    if (zero) goto at5DE298;
    ecx = memory<u32>(esp + 0xCC);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3241);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3248);  // SizedStoragePool_ReturnBlock
at5DE298:
    ecx = memory<u32>(esp + 0xC0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Au);
    if (zero) goto at5DE2C5;
    eax = memory<u32>(esp + 0xBC);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x326E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3275);  // SizedStoragePool_ReturnBlock
at5DE2C5:
    ecx = memory<u32>(esp + 0x168);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x69u);
    if (zero) goto at5DE2F2;
    eax = memory<u32>(esp + 0x164);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x329B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x32A2);  // SizedStoragePool_ReturnBlock
at5DE2F2:
    ecx = memory<u32>(esp + 0x98);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE31F;
    eax = memory<u32>(esp + 0x94);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x32C8);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x32CF);  // SizedStoragePool_ReturnBlock
at5DE31F:
    push(c, game::exe::var::text::E_tga);  // "_E.tga"
    ecx = esp + 0x78;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x32DD);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x174;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x6Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x32FA);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x138;
    memory<u8>(esp + 0x228) = u8(0x6Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3314);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x74;
    push(c, ecx);
    edx = esp + 0x140;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x6Fu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3330);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1D4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1DC) = x0.u[0];
    memory<u32>(esp + 0x1E0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 2);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x70u);
    memory<u32>(esp + 0x1E8) = x0.u[0];
    memory<u32>(esp + 0x1EC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3379);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x140);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Fu);
    if (zero) goto at5DE3F6;
    ecx = memory<u32>(esp + 0x13C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x339F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x33A6);  // SizedStoragePool_ReturnBlock
at5DE3F6:
    ecx = memory<u32>(esp + 0x138);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Eu);
    if (zero) goto at5DE423;
    eax = memory<u32>(esp + 0x134);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x33CC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x33D3);  // SizedStoragePool_ReturnBlock
at5DE423:
    ecx = memory<u32>(esp + 0x170);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x6Du);
    if (zero) goto at5DE450;
    eax = memory<u32>(esp + 0x16C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x33F9);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3400);  // SizedStoragePool_ReturnBlock
at5DE450:
    ecx = memory<u32>(esp + 0x78);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE477;
    eax = memory<u32>(esp + 0x74);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3420);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3427);  // SizedStoragePool_ReturnBlock
at5DE477:
    push(c, game::exe::var::text::ICH_tga);  // "_ICH.tga"
    ecx = esp + 0xA0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3438);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x11C;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x71u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3455);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x160;
    memory<u8>(esp + 0x228) = u8(0x72u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x346F);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x9C;
    push(c, ecx);
    edx = esp + 0x128;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x73u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x348E);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1B4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1BC) = x0.u[0];
    memory<u32>(esp + 0x1C0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 3);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x74u);
    memory<u32>(esp + 0x1C8) = x0.u[0];
    memory<u32>(esp + 0x1CC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x34D7);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x128);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x73u);
    if (zero) goto at5DE554;
    ecx = memory<u32>(esp + 0x124);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x34FD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3504);  // SizedStoragePool_ReturnBlock
at5DE554:
    ecx = memory<u32>(esp + 0x160);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x72u);
    if (zero) goto at5DE581;
    eax = memory<u32>(esp + 0x15C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x352A);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3531);  // SizedStoragePool_ReturnBlock
at5DE581:
    ecx = memory<u32>(esp + 0x118);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x71u);
    if (zero) goto at5DE5AE;
    eax = memory<u32>(esp + 0x114);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3557);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x355E);  // SizedStoragePool_ReturnBlock
at5DE5AE:
    ecx = memory<u32>(esp + 0xA0);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE5DB;
    eax = memory<u32>(esp + 0x9C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3584);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x358B);  // SizedStoragePool_ReturnBlock
at5DE5DB:
    push(c, game::exe::var::text::ICL_tga);  // "_ICL.tga"
    ecx = esp + 0x68;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3599);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x14C;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x75u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x35B6);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x108;
    memory<u8>(esp + 0x228) = u8(0x76u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x35D0);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x64;
    push(c, ecx);
    edx = esp + 0x150;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x77u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x35EC);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x194;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x19C) = x0.u[0];
    memory<u32>(esp + 0x1A0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 4);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x78u);
    memory<u32>(esp + 0x1A8) = x0.u[0];
    memory<u32>(esp + 0x1AC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3635);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x150);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x77u);
    if (zero) goto at5DE6B2;
    ecx = memory<u32>(esp + 0x14C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x365B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3662);  // SizedStoragePool_ReturnBlock
at5DE6B2:
    ecx = memory<u32>(esp + 0x108);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x76u);
    if (zero) goto at5DE6DF;
    eax = memory<u32>(esp + 0x104);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3688);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x368F);  // SizedStoragePool_ReturnBlock
at5DE6DF:
    ecx = memory<u32>(esp + 0x148);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x75u);
    if (zero) goto at5DE70C;
    eax = memory<u32>(esp + 0x144);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x36B5);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x36BC);  // SizedStoragePool_ReturnBlock
at5DE70C:
    ecx = memory<u32>(esp + 0x68);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE733;
    eax = memory<u32>(esp + 0x64);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x36DC);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x36E3);  // SizedStoragePool_ReturnBlock
at5DE733:
    push(c, game::exe::var::text::ICM_tga);  // "_ICM.tga"
    ecx = esp + 0x30;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x36F1);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0xEC;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x79u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x370E);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x178;
    memory<u8>(esp + 0x228) = u8(0x7Au);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3728);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x2C;
    push(c, ecx);
    edx = esp + 0xB8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x7Bu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3744);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1C4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1CC) = x0.u[0];
    memory<u32>(esp + 0x1D0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 5);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x7Cu);
    memory<u32>(esp + 0x1D8) = x0.u[0];
    memory<u32>(esp + 0x1DC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x378D);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xB8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Bu);
    if (zero) goto at5DE80A;
    ecx = memory<u32>(esp + 0xB4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x37B3);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x37BA);  // SizedStoragePool_ReturnBlock
at5DE80A:
    ecx = memory<u32>(esp + 0x178);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Au);
    if (zero) goto at5DE837;
    eax = memory<u32>(esp + 0x174);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x37E0);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x37E7);  // SizedStoragePool_ReturnBlock
at5DE837:
    ecx = memory<u32>(esp + 0xE8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x79u);
    if (zero) goto at5DE864;
    eax = memory<u32>(esp + 0xE4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x380D);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3814);  // SizedStoragePool_ReturnBlock
at5DE864:
    ecx = memory<u32>(esp + 0x30);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE88B;
    eax = memory<u32>(esp + 0x2C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3834);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x383B);  // SizedStoragePool_ReturnBlock
at5DE88B:
    push(c, game::exe::var::text::ICS_tga);  // "_ICS.tga"
    ecx = esp + 0x40;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3849);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0x184;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x7Du);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3866);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0xD8;
    memory<u8>(esp + 0x228) = u8(0x7Eu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3880);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x3C;
    push(c, ecx);
    edx = esp + 0x158;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x7Fu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x389C);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1E4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1EC) = x0.u[0];
    memory<u32>(esp + 0x1F0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 6);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x80u);
    memory<u32>(esp + 0x1F8) = x0.u[0];
    memory<u32>(esp + 0x1FC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x38E5);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0x158);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Fu);
    if (zero) goto at5DE962;
    ecx = memory<u32>(esp + 0x154);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x390B);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3912);  // SizedStoragePool_ReturnBlock
at5DE962:
    ecx = memory<u32>(esp + 0xD8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Eu);
    if (zero) goto at5DE98F;
    eax = memory<u32>(esp + 0xD4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3938);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x393F);  // SizedStoragePool_ReturnBlock
at5DE98F:
    ecx = memory<u32>(esp + 0x180);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x7Du);
    if (zero) goto at5DE9BC;
    eax = memory<u32>(esp + 0x17C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3965);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x396C);  // SizedStoragePool_ReturnBlock
at5DE9BC:
    ecx = memory<u32>(esp + 0x40);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DE9E3;
    eax = memory<u32>(esp + 0x3C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x398C);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3993);  // SizedStoragePool_ReturnBlock
at5DE9E3:
    push(c, game::exe::var::text::S_tga);  // "_S.tga"
    ecx = esp + 0x58;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x39A1);  // NativeString_Assign
    push(c, 0x14u);
    push(c, 0);
    edx = esp + 0xFC;
    push(c, edx);
    ecx = esp + 0x30;
    memory<u8>(esp + 0x230) = u8(0x81u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Substring, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x39BE);  // NativeString_Substring
    push(c, eax);
    edx = game::exe::var::text::gui_radarshots;  // "gui/radarshots/"
    ecx = esp + 0x130;
    memory<u8>(esp + 0x228) = u8(0x82u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x39D8);  // NativeString_ConstructPrefixedHeader
    ecx = esp + 0x54;
    push(c, ecx);
    edx = esp + 0xC8;
    push(c, edx);
    ecx = eax;
    memory<u8>(esp + 0x22C) = u8(0x83u);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Concat, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x39F4);  // NativeString_Concat
    x0 = {};
    ecx = esp + 0x1A4;
    push(c, ecx);
    push(c, eax);
    memory<u32>(esp + 0x1AC) = x0.u[0];
    memory<u32>(esp + 0x1B0) = x0.u[0];
    { const u32 bits = memory<u32>(game::exe::var::rdata::rdata_D7A24C); x0 = {}; x0.u[0] = bits; }
    push(c, 7);
    ecx = esi;
    memory<u8>(esp + 0x230) = u8(0x84u);
    memory<u32>(esp + 0x1B8) = x0.u[0];
    memory<u32>(esp + 0x1BC) = x0.u[0];
    enter(c, esp, game::exe::fn::render::BSP_GUI_SetStateTexture, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3A3D);  // GUI_SetStateTexture
    eax = memory<u32>(esp + 0xC8);
    { const u32 result = u32(eax); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x83u);
    if (zero) goto at5DEABA;
    ecx = memory<u32>(esp + 0xC4);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3A63);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3A6A);  // SizedStoragePool_ReturnBlock
at5DEABA:
    ecx = memory<u32>(esp + 0x130);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x82u);
    if (zero) goto at5DEAE7;
    eax = memory<u32>(esp + 0x12C);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3A90);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3A97);  // SizedStoragePool_ReturnBlock
at5DEAE7:
    ecx = memory<u32>(esp + 0xF8);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x81u);
    if (zero) goto at5DEB14;
    eax = memory<u32>(esp + 0xF4);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3ABD);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3AC4);  // SizedStoragePool_ReturnBlock
at5DEB14:
    ecx = memory<u32>(esp + 0x58);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u8>(esp + 0x224) = u8(0x62u);
    if (zero) goto at5DEB3B;
    eax = memory<u32>(esp + 0x54);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3AE4);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3AEB);  // SizedStoragePool_ReturnBlock
at5DEB3B:
    ecx = memory<u32>(esp + 0x28);
    { const u32 result = u32(ecx); zero = result == 0; }
    memory<u32>(esp + 0x224) = 0xFFFFFFFFu;
    if (zero) goto at5DEB65;
    eax = memory<u32>(esp + 0x24);
    push(c, 1);
    eax += 1;
    push(c, eax);
    push(c, ecx);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3B0E);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3B15);  // SizedStoragePool_ReturnBlock
at5DEB65:
    edx = memory<u32>(esp + 0x14);
    if (ebp < memory<u32>(edx + 8)) goto at5DEB73;
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3B23);  // LIBCRT_unmatched_00bf6713
at5DEB73:
    memory<u32>(esp + 0x38) += 1;
    ebp += 0x434u;
    memory<u32>(esp + 0x18) = ebp;
    ebp = 0;
    goto at5DDCB1;
at5DEB89:
    ecx = memory<u32>(ebx + 0x18);
    push(c, 1);
    eax = esp + 0x48;
    push(c, eax);
    memory<u32>(esp + 0x22C) = 0x85u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3B53);  // GuiWidget_FindChildByName
    edx = memory<u32>(eax);
    ecx = eax;
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3B5D);
    eax = memory<u32>(esp + 0x48);
    edi |= 0xFFFFFFFFu;
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DEBD6;
    ecx = memory<u32>(esp + 0x44);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3B7F);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3B86);  // SizedStoragePool_ReturnBlock
at5DEBD6:
    esi = 0;
    goto at5DEBE0;
at5DEBE0:
    ecx = memory<u32>(ebx + 0x244);
    if (ecx == ebp) goto at5DEC27;
    eax = memory<u32>(ebx + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi >= eax) goto at5DEC27;
    if (ecx == ebp) goto at5DEC0C;
    eax = memory<u32>(ebx + 0x248);
    eax -= ecx;
    eax = u32(s32(eax) >> 2);
    if (esi < eax) goto at5DEC11;
at5DEC0C:
    enter(c, esp, game::exe::fn::crt::invalidParameter, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3BC1);  // LIBCRT_unmatched_00bf6713
at5DEC11:
    ecx = memory<u32>(ebx + 0x244);
    ecx = memory<u32>(ecx + esi * 4);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x34);
    push(c, ebp);
    enter(c, esp, eax, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3BD2);
    esi += 1;
    goto at5DEBE0;
at5DEC27:
    push(c, game::exe::var::text::selected_description_Text);  // "selected_description_Text"
    ecx = esp + 0x50;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3BE5);  // NativeString_Assign
    push(c, 1);
    ecx = esp + 0x50;
    push(c, ecx);
    ecx = memory<u32>(ebx + 0x18);
    memory<u32>(esp + 0x22C) = 0x86u;
    enter(c, esp, game::exe::fn::widget::findChild, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3BFF);  // GuiWidget_FindChildByName
    memory<u32>(ebx + 0x22C) = eax;
    eax = memory<u32>(esp + 0x50);
    { const u32 left = eax, right = ebp, result = u32(left - right); zero = result == 0; }
    memory<u32>(esp + 0x224) = edi;
    if (zero) goto at5DEC7B;
    ecx = memory<u32>(esp + 0x4C);
    push(c, 1);
    ecx += 1;
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3C24);  // SizedStoragePool_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets + 0x3C2B);  // SizedStoragePool_ReturnBlock
at5DEC7B:
    ecx = memory<u32>(esp + 0x21C);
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
    {s32(game::exe::fn::hud::BSP_MultiGameLobbyScreen_BindWidgets), "auto_network", "MultiGameLobbyScreen_BindWidgets", enter_5DB050},
};
const bool installed = install(rows);
}  // namespace
}
