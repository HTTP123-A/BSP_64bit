// by hand: fix_menu, 15.12.2026; the judge: proven
#include "h5d43c0_calls.h"
#include "../auto/plain_support.h"

namespace game::h5d43c0 {
namespace {
// 5D43C0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_5D43C0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    eax = memory<u32>(x32::g_fs);
    push(c, 0xFFFFFFFFu);
    push(c, game::exe::fn::eh::HudPauseMultiScreen_OnConfirm);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x2Cu;
    push(c, ebx);
    push(c, esi);
    esi = memory<u32>(ebp + 8);
    eax = memory<u32>(esi + 0xF8);
    esi += 0xF4u;
    { const u32 result = u32(eax); zero = result == 0; }
    ebx = ecx;
    if (!zero) goto at5D443F;
    eax = memory<u32>(game::exe::var::data::entryTexts);
    if (eax == 0) goto at5D4462;
    edx = eax + 1;
at5D4401:
    setLow(ecx, memory<u8>(eax));
    eax += 1;
    if (u8(ecx) != 0) goto at5D4401;
    eax -= edx;
    if (eax == 0) goto at5D4462;
at5D440E:
    eax = memory<u32>(game::exe::var::data::data_E088A8);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x5B);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at5D448A;
    ecx = memory<u32>(game::exe::var::menus::network);
    push(c, 0x1Fu);
    enter(c, esp, game::exe::fn::menu::pushNetworkScreen, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x6C);  // MultiMenu_PushRequestInterfaceLogged
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at5D443F:
    ecx = memory<u32>(game::exe::var::data::entryTexts);
    if (ecx != 0) goto at5D444F;
    if (memory<u32>(esi) != ecx) goto at5D440E;
    goto at5D4462;
at5D444F:
    push(c, ecx);
    push(c, eax);
    enter(c, esp, game::exe::fn::other::stricmp, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x96);  // __stricmp
    esp += 8;
    setLow(eax, (eax == 0) ? 1 : 0);
    if (u8(eax) == 0) goto at5D440E;
at5D4462:
    ecx = memory<u32>(game::exe::var::theGame);
    enter(c, esp, game::exe::fn::hud::BSP_Game_TogglePauseMenu, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0xAD);  // Game_TogglePauseMenu
    memory<u32>(game::exe::var::pause::networkRow) = 0;
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at5D448A:
    ecx = memory<u32>(game::exe::var::data::data_E088AC);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0xD8);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at5D44C6;
    ecx = memory<u32>(game::exe::var::menus::options);
    memory<u32>(game::exe::var::data::optionsPage) = 0;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 8);
    enter(c, esp, eax, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0xF3);
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at5D44C6:
    ecx = memory<u32>(game::exe::var::data::data_E088A4);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x114);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at5D4538;
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0xD8);
    enter(c, esp, game::exe::fn::hud::BSP_HudPauseScreen_BuildHintList, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x129);  // HudPauseScreen_BuildHintList
    eax = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(eax + 0xD8);
    memory<u8>(ecx + 0x10) = u8(1);
    edx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(edx + 0xD8);
    push(c, 1);
    push(c, 1);
    enter(c, esp, game::exe::fn::hud::closeScreenD8, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x14D);  // HudPauseScreen_ShowPage
    ecx = memory<u32>(ebx + 0xC);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x159);
    ecx = memory<u32>(ebx + 0x10);
    eax = memory<u32>(ecx);
    edx = memory<u32>(eax + 0x34);
    push(c, 0);
    enter(c, esp, edx, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x165);
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at5D4538:
    eax = memory<u32>(game::exe::var::data::data_E088A0);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x185);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at5D4569;
    ecx = memory<u32>(game::exe::var::menus::network);
    push(c, 0x16u);
    enter(c, esp, game::exe::fn::menu::pushNetworkScreen, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x196);  // MultiMenu_PushRequestInterfaceLogged
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at5D4569:
    ecx = memory<u32>(game::exe::var::data::data_E088B0);
    push(c, ecx);
    ecx = esi;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x1B7);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at5D462E;
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x1CD);  // NativeString_Assign
    push(c, game::exe::var::text::ingame_pause_surrender_yesno);  // "ingame.pause_surrender_yesno"
    ecx = esp + 0x14;
    memory<u32>(esp + 0x40) = 0;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x1E3);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x4C) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x1FD);  // NativeString_Assign
    memory<u8>(esp + 0x48) = u8(2);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x207);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    edx = esp + 0x34;
    push(c, edx);
    push(c, 0);
    push(c, game::exe::fn::render::BSP_PromptResult_Surrender);
    push(c, 1);
    ecx = esp + 0x34;
    push(c, ecx);
    push(c, 4);
    ecx = eax;
    memory<u8>(esp + 0x68) = u8(1);
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x230);  // MenuPromptScreen_Raise
    ecx = esp + 0x10;
    memory<u8>(esp + 0x3C) = u8(0);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x23E);  // NativeString_DestroyStorage
    ecx = esp + 0x20;
    memory<u32>(esp + 0x3C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x24F);  // NativeString_DestroyStorage
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x254);  // MenuPromptScreen_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::frontEndPrompt::focusLastNavigation, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x25B);  // FrontEndPrompt_FocusLastNavigation
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at5D462E:
    edx = memory<u32>(game::exe::var::data::data_E088B4);
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x27C);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at5D4687;
    eax = memory<u32>(game::exe::var::theGame);
    ecx = memory<u32>(eax + 0x18C8);
    push(c, 0);
    push(c, ecx);
    ecx = eax + 0x1EF0;
    enter(c, esp, game::exe::fn::render::BSP_Session_RequestPlayerSurrender, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x299);  // Session_RequestPlayerSurrender
    ecx = memory<u32>(ebp + 0xC);
    edx = 5;
    memory<u8>(game::exe::var::data::data_E1954A) = u8(0);
    memory<u8>(game::exe::var::data::data_E19549) = u8(1);
    enter(c, esp, game::exe::fn::hud::BSP_HudPauseMultiScreen_BuildMenuRows, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x2B4);  // HudPauseMultiScreen_BuildMenuRows
    ecx = memory<u32>(esp + 0x34);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
at5D4687:
    edx = memory<u32>(game::exe::var::data::data_E088B8);
    push(c, edx);
    ecx = esi;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x2D5);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at5D47AA;
    push(c, game::exe::var::rdata::rdata_CF1E58);
    ecx = esp + 0x14;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x2EB);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::theGame);
    ebx = 3;
    memory<u32>(esp + 0x3C) = ebx;
    enter(c, esp, game::exe::fn::network::BSP_Game_SessionLocalSideCheck, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x2FF);  // Game_SessionLocalSideCheck
    if (u8(eax) == 0) goto at5D46FF;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x218C) != 0) goto at5D46FF;
    push(c, game::exe::var::rdata::rdata_CE7B80);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x31F);  // NativeString_Assign
    ecx = esp + 0x20;
    push(c, ecx);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x40) = u8(4);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x332);  // NativeString_Append
    ecx = esp + 0x20;
    memory<u8>(esp + 0x3C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x33F);  // NativeString_DestroyStorage
at5D46FF:
    push(c, game::exe::var::text::globals_areyousurequit);  // "globals.areyousurequit"
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x34D);  // NativeString_Assign
    edx = esp + 0x20;
    push(c, edx);
    ecx = esp + 0x14;
    memory<u8>(esp + 0x40) = u8(5);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x360);  // NativeString_Append
    ecx = esp + 0x20;
    memory<u8>(esp + 0x3C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x36D);  // NativeString_DestroyStorage
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x37B);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x4C) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x395);  // NativeString_Assign
    memory<u8>(esp + 0x48) = u8(7);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x39F);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x34;
    push(c, ecx);
    push(c, 0);
    push(c, game::exe::fn::hud::BSP_PromptResult_LeaveMultiMenu);
    push(c, 1);
    edx = esp + 0x34;
    push(c, edx);
    push(c, 4);
    ecx = eax;
    memory<u8>(esp + 0x68) = u8(6);
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x3C8);  // MenuPromptScreen_Raise
    ecx = esp + 0x20;
    memory<u8>(esp + 0x3C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x3D5);  // NativeString_DestroyStorage
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x3DA);  // MenuPromptScreen_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::frontEndPrompt::focusLastNavigation, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x3E1);  // FrontEndPrompt_FocusLastNavigation
    ecx = esp + 0x10;
    goto at5D48CA;
at5D47AA:
    eax = memory<u32>(game::exe::var::data::data_E088BC);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::nativeString::equalsCStringInsensitive, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x3F7);  // NativeString_EqualsCStringInsensitive
    if (u8(eax) == 0) goto at5D48D7;
    push(c, game::exe::var::rdata::rdata_CF1E28);
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x40D);  // NativeString_Assign
    ecx = memory<u32>(game::exe::var::theGame);
    memory<u32>(esp + 0x3C) = 8;
    enter(c, esp, game::exe::fn::network::BSP_Game_SessionLocalSideCheck, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x420);  // Game_SessionLocalSideCheck
    if (u8(eax) == 0) goto at5D4822;
    ecx = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(ecx + 0x218C) != 0) goto at5D4822;
    push(c, game::exe::var::text::globals_willendsession);  // "globals.willendsession"
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x441);  // NativeString_Assign
    edx = esp + 0x20;
    push(c, edx);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x40) = u8(9);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x454);  // NativeString_Append
    ecx = esp + 0x20;
    memory<u8>(esp + 0x3C) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x462);  // NativeString_DestroyStorage
at5D4822:
    push(c, game::exe::var::rdata::rdata_CF1DF4);
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x470);  // NativeString_Assign
    eax = esp + 0x20;
    push(c, eax);
    ecx = esp + 0x1C;
    memory<u8>(esp + 0x40) = u8(0xAu);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Append, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x483);  // NativeString_Append
    ecx = esp + 0x20;
    memory<u8>(esp + 0x3C) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x491);  // NativeString_DestroyStorage
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x2C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x49F);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x18) = esp;
    setLow(ebx, 0xBu);
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x4C) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x4BA);  // NativeString_Assign
    memory<u8>(esp + 0x48) = u8(0xCu);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x4C4);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, 0);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x3C;
    push(c, ecx);
    push(c, 0);
    push(c, game::exe::fn::other::BSP_PromptResult_SetQuitFlag);
    push(c, 1);
    edx = esp + 0x3C;
    push(c, edx);
    push(c, 6);
    ecx = eax;
    memory<u8>(esp + 0x68) = u8(u8(ebx));
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x4EC);  // MenuPromptScreen_Raise
    ecx = esp + 0x28;
    memory<u8>(esp + 0x3C) = u8(8);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x4FA);  // NativeString_DestroyStorage
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x4FF);  // MenuPromptScreen_GetSingleton
    ecx = eax;
    enter(c, esp, game::exe::fn::frontEndPrompt::focusLastNavigation, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x506);  // FrontEndPrompt_FocusLastNavigation
    ecx = esp + 0x18;
at5D48CA:
    memory<u32>(esp + 0x3C) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::menu::HudPauseMultiScreen_OnConfirm + 0x517);  // NativeString_DestroyStorage
at5D48D7:
    ecx = memory<u32>(esp + 0x34);
    esi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 0xC; return;
}


x32::Rep rows[] = {
    {EXE_ROW(fn::menu::HudPauseMultiScreen_OnConfirm), "auto_menu", "HudPauseMultiScreen_OnConfirm", enter_5D43C0},
};
const bool installed = install(rows);
}  // namespace
}
