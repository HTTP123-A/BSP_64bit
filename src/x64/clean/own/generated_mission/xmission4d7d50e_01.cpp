// xmission4d7d50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmission4d7d50e_calls.h"
#include "../auto/plain_support.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmission4d7d50e {
namespace {
// 4D7D50
void Game_ShowGameClosed(Game* self, s32 arg1) {
    self->field_608 = 1;
    exe::Game_SetCinematicMode(self, 1, 0, 1);
    auto* object_6 = g_E198C4.get();
    if (object_6 && object_6->field_E4->field_5 != 0) {
        exe::MenuPromptScreen_DismissSlot(exe::MenuPromptScreen_GetSingleton(0), 4);
        exe::MultiMenu_ClosePauseInterface(g_E198B4);
    }
    if (u8(arg1) != 0) {
        g_F1B038.address = addressOf(pointer<MenuPromptScreen>(0x2));
        return;
    }
    g_F1B038.address = addressOf(pointer<MenuPromptScreen>(0x1));
    String string3{};
    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
    String string2{};
    exe::NativeString_Assign(&string2, kText_ingame_multi_gameclosed);
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 1, &string2, 2, kFunction_PromptResult_LeaveSession, 0, &string3, 0, 0, string.length, string.characters, 1);
    string2.destroy();
    string3.destroy();
}

// 4D80D0
// lane F 17.12: plain form (autocpp/plain.py, from the machine code); the typed text differed on the fault-sim judge (open list), kept below: still called in this file
void enter_4D80D0(Cpu& c) {
    using namespace plain;
    u32 &eax = c.eax, &ecx = c.ecx, &edx = c.edx, &ebx = c.ebx, &ebp = c.ebp, &esi = c.esi, &edi = c.edi;
    u32& esp = c.esp;
    const Fpu fpu{c};
    bool zero = false, less = false;
    push(c, ebp);
    ebp = esp;
    esp &= 0xFFFFFFF8u;
    push(c, 0xFFFFFFFFu);
    eax = memory<u32>(x32::g_fs);
    push(c, game::exe::fn::eh::Game_UpdateMultiplayerInterface);
    push(c, eax);
    memory<u32>(x32::g_fs) = esp;
    esp -= 0x1Cu;
    push(c, ebx);
    push(c, ebp);
    push(c, esi);
    esi = ecx;
    ecx = memory<u32>(game::exe::var::networkSession);
    ebp = 0;
    { const u32 left = ecx, right = ebp, result = u32(left - right); zero = result == 0; }
    push(c, edi);
    if (zero) goto at4D8111;
    eax = memory<u32>(ecx);
    fpu.push(memory<float>(esi + 0x21EC));
    edx = memory<u32>(eax + 0xC);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    enter(c, esp, edx, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x41);
at4D8111:
    ecx = memory<u32>(game::exe::var::menus::network);
    if (ecx == ebp) goto at4D8120;
    enter(c, esp, game::exe::fn::hud::BSP_MultiMenu_UpdateOnlineInterface, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x50);  // MultiMenu_UpdateOnlineInterface
at4D8120:
    ebx = esi + 0x1EF0;
    ecx = ebx;
    memory<u32>(esp + 0x14) = ebx;
    enter(c, esp, game::exe::fn::mission::fn_76A750, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x61);
    edx = memory<u32>(esi + 0x1FE4);
    if (edx == ebp) goto at4D8607;
    edi = memory<u32>(esi + 0x624);
    if (edi == 1) goto at4D82A6;
    if (edi == 2) goto at4D82A6;
    if (edx != 2) goto at4D852F;
    ecx = ebx;
    enter(c, esp, game::exe::fn::network::BSP_Session_IsClientStage3Or4, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x97);  // Session_IsClientStage3Or4
    if (u8(eax) == 0) goto at4D852F;
    if (edi != ebp) goto at4D852F;
    if (memory<u8>(esi + 0x610) != 0) goto at4D852F;
    eax = memory<u32>(esi + 0x207C);
    { const u32 left = memory<u32>(eax + 0x9C), right = 3, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(esi + 0x5D4);
    setLow(ebx, (zero) ? 1 : 0);
    { const u32 left = eax, right = 0xDu, result = u32(left - right); zero = result == 0; }
    memory<u8>(esp + 0x10) = u8(u8(ebx));
    if (zero) goto at4D8259;
    if (eax == 0xCu) goto at4D8259;
    ecx = memory<u32>(game::exe::var::menus::network);
    enter(c, esp, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0xEB);  // MultiMenu_LeaveToMainInterface
    if (memory<u32>(game::exe::var::data::data_F1B038) == 2) goto at4D8243;
    ecx = memory<u32>(game::exe::var::menus::network);
    push(c, 0x1Bu);
    enter(c, esp, game::exe::fn::menu::pushNetworkScreen, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x101);  // MultiMenu_PushRequestInterfaceLogged
    if (u8(ebx) == 0) goto at4D81E2;
    ecx = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(ecx + 0x50);
    push(c, 3);
    goto at4D823E;
at4D81E2:
    edx = memory<u32>(game::exe::var::users);
    if (memory<u8>(edx + 0x128) == 0) goto at4D81FD;
    eax = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(eax + 0x50);
    push(c, 6);
    goto at4D823E;
at4D81FD:
    ecx = memory<u32>(game::exe::var::networkSession);
    if (ecx == ebp) goto at4D8233;
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x19C);
    enter(c, esp, eax, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x141);
    if (u8(eax) != 0) goto at4D8233;
    ecx = memory<u32>(game::exe::var::networkSession);
    edx = memory<u32>(ecx);
    eax = memory<u32>(edx + 0x40);
    enter(c, esp, eax, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x152);
    if (u8(eax) != 0) goto at4D8233;
    ecx = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(ecx + 0x50);
    push(c, 1);
    goto at4D823E;
at4D8233:
    edx = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(edx + 0x50);
    push(c, 2);
at4D823E:
    enter(c, esp, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x173);  // MultiErrorScreen_SetErrorCode
at4D8243:
    ecx = memory<u32>(game::exe::var::menus::network);
    memory<u32>(game::exe::var::data::data_F1B038) = ebp;
    enter(c, esp, game::exe::fn::network::BSP_MultiplayerInterface_ApplyPendingSize, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x184);  // MultiplayerInterface_ApplyPendingSize
    goto at4D852F;
at4D8259:
    eax = memory<u32>(game::exe::var::data::data_F1B038);
    if (eax != ebp) goto at4D8273;
    eax = memory<u32>(esp + 0x10);
    push(c, eax);
    ecx = esi;
    enter(c, esp, game::exe::fn::network::BSP_Game_ShowSessionLostMessage, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x19E);  // Game_ShowSessionLostMessage
    goto at4D852F;
at4D8273:
    if (eax == 1) goto at4D852F;
    push(c, game::exe::var::text::GGame_MultiInterfaceUpdate_SCENE_TERM);  // "GGame::MultiInterfaceUpdate() -> SCENE_TERM"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x1B6);
    esp += 4;
    ecx = esp + 0x10;
    push(c, ecx);
    ecx = esi + 0x5D8;
    memory<u32>(esp + 0x14) = 0x10u;
    enter(c, esp, game::exe::fn::mission::addState, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x1D1);  // Game_EnqueueStateRequest
    goto at4D852F;
at4D82A6:
    if (memory<u8>(esi + 0x610) != 0) goto at4D852F;
    eax = memory<u32>(esi + 0x5D4);
    if (eax == 0xDu) goto at4D830A;
    if (eax == 0xCu) goto at4D830A;
    ecx = memory<u32>(game::exe::var::menus::network);
    enter(c, esp, game::exe::fn::hud::BSP_MultiMenu_LeaveToMainInterface, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x1FE);  // MultiMenu_LeaveToMainInterface
    if (memory<u32>(game::exe::var::data::data_F1B038) == 2) goto at4D82F4;
    ecx = memory<u32>(game::exe::var::menus::network);
    push(c, 0x1Bu);
    enter(c, esp, game::exe::fn::menu::pushNetworkScreen, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x214);  // MultiMenu_PushRequestInterfaceLogged
    edx = memory<u32>(game::exe::var::menus::network);
    ecx = memory<u32>(edx + 0x50);
    push(c, 7);
    enter(c, esp, game::exe::fn::other::BSP_MultiErrorScreen_SetErrorCode, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x224);  // MultiErrorScreen_SetErrorCode
at4D82F4:
    ecx = memory<u32>(game::exe::var::menus::network);
    memory<u32>(game::exe::var::data::data_F1B038) = ebp;
    enter(c, esp, game::exe::fn::network::BSP_MultiplayerInterface_ApplyPendingSize, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x235);  // MultiplayerInterface_ApplyPendingSize
    goto at4D8525;
at4D830A:
    ecx = memory<u32>(game::exe::var::data::data_F1B038);
    if (ecx != ebp) goto at4D84FB;
    if (edx != 2) goto at4D8456;
    { const u32 left = edi, right = 1, result = u32(left - right); zero = result == 0; }
    push(c, game::exe::var::strings::empty);
    if (!zero) goto at4D83A4;
    ecx = esp + 0x24;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x264);  // NativeString_Assign
    push(c, game::exe::var::text::FE_multi_terminated_client);  // "FE.multi_terminated_client"
    ecx = esp + 0x1C;
    memory<u32>(esp + 0x38) = ebp;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x276);  // NativeString_Assign
    push(c, edi);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x44) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x28F);  // NativeString_Assign
    memory<u8>(esp + 0x40) = u8(2);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x299);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, ebp);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x34;
    push(c, ecx);
    push(c, ebp);
    push(c, game::exe::fn::network::BSP_PromptResult_LeaveSession_004d7b10);
    push(c, 2);
    edx = esp + 0x3C;
    push(c, edx);
    push(c, 2);
    ecx = eax;
    memory<u8>(esp + 0x60) = u8(1);
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x2C0);  // MenuPromptScreen_Raise
    ecx = esp + 0x18;
    memory<u8>(esp + 0x34) = u8(0);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x2CE);  // NativeString_DestroyStorage
    ecx = esp + 0x20;
    goto at4D8420;
at4D83A4:
    ecx = esp + 0x1C;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x2DD);  // NativeString_Assign
    push(c, game::exe::var::text::ingame_multi_gameclosed_xbox);  // "ingame.multi_gameclosed_xbox"
    ecx = esp + 0x24;
    memory<u32>(esp + 0x38) = 3;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x2F3);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x44) = u8(4);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x30D);  // NativeString_Assign
    memory<u8>(esp + 0x40) = u8(5);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x317);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, ebp);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x2C;
    push(c, ecx);
    push(c, ebp);
    push(c, game::exe::fn::network::BSP_PromptResult_LeaveSession_004d7b10);
    push(c, 2);
    edx = esp + 0x44;
    push(c, edx);
    push(c, 2);
    ecx = eax;
    memory<u8>(esp + 0x60) = u8(4);
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x33E);  // MenuPromptScreen_Raise
    ecx = esp + 0x20;
    memory<u8>(esp + 0x34) = u8(3);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x34C);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
at4D8420:
    memory<u32>(esp + 0x34) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x35D);  // NativeString_DestroyStorage
    push(c, 1);
    push(c, ebp);
    push(c, 1);
    ecx = esi;
    memory<u8>(esi + 0x608) = u8(1);
    enter(c, esp, game::exe::fn::session::setCinematic, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x370);  // Game_SetCinematicMode
    eax = memory<u32>(game::exe::var::menu::pleaseWait);
    if (eax == ebp) goto at4D8525;
    memory<u8>(eax + 4) = u8(0);
    goto at4D8525;
at4D8456:
    if (eax != 0xDu) goto at4D852F;
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x394);  // MenuPromptScreen_GetSingleton
    push(c, game::exe::var::strings::empty);
    ecx = esp + 0x1C;
    memory<u8>(eax + 0x288) = u8(1);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x3A9);  // NativeString_Assign
    push(c, game::exe::var::text::FE_multi_terminated);  // "FE.multi_terminated"
    ecx = esp + 0x24;
    memory<u32>(esp + 0x38) = 6;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x3BF);  // NativeString_Assign
    push(c, 1);
    esp -= 8;
    ecx = esp;
    memory<u32>(esp + 0x1C) = esp;
    push(c, game::exe::var::strings::empty);
    memory<u8>(esp + 0x44) = u8(7);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_Assign, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x3D9);  // NativeString_Assign
    memory<u8>(esp + 0x40) = u8(8);
    enter(c, esp, game::exe::fn::mission::promptScreen, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x3E3);  // MenuPromptScreen_GetSingleton
    fpu.push(0.0);
    push(c, ebp);
    push(c, ecx);
    memory<float>(esp) = float(fpu.pop());
    ecx = esp + 0x2C;
    push(c, ecx);
    push(c, ebp);
    push(c, game::exe::fn::network::BSP_PromptResult_LeaveSession_004d7b10);
    push(c, 2);
    edx = esp + 0x44;
    push(c, edx);
    push(c, 2);
    ecx = eax;
    memory<u8>(esp + 0x60) = u8(7);
    enter(c, esp, game::exe::fn::menuPromptScreen::raise, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x40A);  // MenuPromptScreen_Raise
    ecx = esp + 0x20;
    memory<u8>(esp + 0x34) = u8(6);
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x418);  // NativeString_DestroyStorage
    ecx = esp + 0x18;
    memory<u32>(esp + 0x34) = 0xFFFFFFFFu;
    enter(c, esp, game::exe::fn::other::BSP_NativeString_DestroyStorage, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x429);  // NativeString_DestroyStorage
    goto at4D8525;
at4D84FB:
    if (ecx == 1) goto at4D852F;
    push(c, game::exe::var::text::GGame_MultiInterfaceUpdate_SCENE_AUTO_TE);  // "GGame::MultiInterfaceUpdate() -> SCENE_AUTO_TERM"
    enter(c, esp, game::exe::fn::planes::complain, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x43A);
    esp += 4;
    eax = esp + 0x10;
    push(c, eax);
    ecx = esi + 0x5D8;
    memory<u32>(esp + 0x14) = 0x10u;
    enter(c, esp, game::exe::fn::mission::addState, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x455);  // Game_EnqueueStateRequest
at4D8525:
    memory<u32>(esi + 0x624) = 3;
at4D852F:
    if (memory<u32>(esi + 0x5D4) != 0xDu) goto at4D85D6;
    eax = memory<u32>(game::exe::var::theGame);
    if (memory<u8>(eax + 0x61C) == 0) goto at4D8552;
    eax = memory<u32>(eax + 0x614);
    goto at4D856A;
at4D8552:
    { const u32 left = memory<u32>(eax + 0x1FE4), right = ebp, result = u32(left - right); zero = result == 0; }
    eax = memory<u32>(eax + 0x614);
    if (!zero) goto at4D856A;
    if (eax == 9) goto at4D856A;
    if (eax != 8) goto at4D857E;
at4D856A:
    if (eax == 4) goto at4D8593;
    if (eax == 5) goto at4D8593;
    if (eax == 6) goto at4D8593;
    if (eax == 7) goto at4D8593;
at4D857E:
    ecx = memory<u32>(game::exe::var::view);
    ecx = memory<u32>(ecx + 0xBC);
    enter(c, esp, game::exe::fn::shared::fn_6529E0, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x4BF);
    if (u8(eax) != 0) goto at4D859A;
at4D8593:
    ecx = esi;
    enter(c, esp, game::exe::fn::other::BSP_Game_UpdatePlayerSlotUnitFlags, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x4CA);  // Game_UpdatePlayerSlotUnitFlags
at4D859A:
    edx = memory<u32>(esi + 0x18EC);
    ecx = memory<u32>(esi + edx * 4 + 0x18CC);
    { const u16 left = memory<u16>(ecx + 0x10), right = u16(ebp), result = u16(left - right); zero = result == 0; less = int64_t(s16(left)) - s16(right) < 0; }
    eax = esi + edx * 4 + 0x18CC;
    if (less || zero) goto at4D85D6;
    edx = ecx;
    if (memory<u8>(edx + 0x18) != 0) goto at4D85D6;
    eax = memory<u32>(game::exe::var::menu::pleaseWait);
    memory<u8>(eax + 4) = u8(0);
    ecx = memory<u32>(esi + 0x18EC);
    edx = memory<u32>(esi + ecx * 4 + 0x18CC);
    memory<u8>(edx + 0x18) = u8(1);
at4D85D6:
    esi = memory<u32>(esi + 0x5D4);
    if (esi == 0xCu) goto at4D85EB;
    if (esi == 0xDu) goto at4D85EB;
    if (esi != 0x12u) goto at4D860D;
at4D85EB:
    ecx = memory<u32>(esp + 0x14);
    enter(c, esp, game::exe::fn::network::BSP_Session_BroadcastQueuedMessages, game::exe::fn::mission::Game_UpdateMultiplayerInterface + 0x524);  // Session_BroadcastQueuedMessages
    ecx = memory<u32>(esp + 0x2C);
    memory<u32>(x32::g_fs) = ecx;
    edi = pop(c);
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
at4D8607:
    memory<u32>(game::exe::var::data::data_F1B038) = ebp;
at4D860D:
    ecx = memory<u32>(esp + 0x2C);
    edi = pop(c);
    memory<u32>(x32::g_fs) = ecx;
    esi = pop(c);
    ebp = pop(c);
    ebx = pop(c);
    esp = ebp;
    ebp = pop(c);
    c.esp = esp + 4; return;
}


// 4D9D10
GameRecord* GameRecord_00ce7aac_Construct(GameRecord* self) {
    self->field_0 = kTable_GameRecord;
    self->field_8 = 0;
    self->field_C = 0;
    self->field_10 = 0;
    self->field_18 = 0;
    self->field_1C = 0;
    self->field_20 = 0;
    self->field_28 = 0;
    self->field_2C = 0;
    self->field_30 = 0;
    return self;
}

// 4DC5C0
void Game_OnDestroy(Game* self, s32 extra) {
    exe::function_4254B0(extra, kText_GGame_OnDestroy);
    self->state = 16;
    exe::SceneDatabase_DestroySingleton();
    exe::Game_TeardownSessionState(self);
    exe::FrontEnd_DestroyManagers(self);
    auto* object_10 = g_F8A2FC.get();
    if (object_10) {
        callVirtual(object_10, 2);
        exe::OnlineSystem_Destroy();
    }
    exe::LuaStateOwner_Close(&self->lua);
    exe::MissionLuaHost_ReleaseMachine(self->players[79]);
    auto* players = as<MissionLuaHost>(self->players[79].get());
    if (players) {
        callVirtual(players, 0, {1});
        self->players[79].address = 0;
    }
    auto* scoring = self->scoring.get();
    if (scoring) {
        callVirtual(scoring, 0, {1});
        self->scoring.address = 0;
    }
    auto* child_21D8 = self->field_21D8.get();
    if (child_21D8) {
        callVirtual(child_21D8, 0, {1});
        self->field_21D8.address = 0;
    }
    auto* object_22 = g_E18678.get();
    if (object_22) {
        callVirtual(object_22, 0, {1});
        g_E18678.address = 0;
    }
    auto* object_23 = g_E1867C.get();
    if (object_23) {
        callVirtual(object_23, 0, {1});
        g_E1867C.address = 0;
    }
    exe::GameClassRegistry_ClearGlobals();
}

// 4DD5B0
// to polish: 4 places without a name
void Game_OnInitOnce(Game* self, s32 extra, s32 arg1) {
    if (u8(arg1) == 0) {
        exe::Game_OnInitTitle(self);
        exe::CommonResourceCache_Preload(exe::GameSingleton_00f8998c_GetOrCreate(0));
        return;
    }
    String string{};
    exe::NativeString_Assign(&string, kText_GGame_OnInitOnce);
    struct { String part; u8 rest[28]; } string2_{};
    String& string2 = string2_.part;
    exe::FileBlock_Construct(advance(&string2, 8), &string, 1);
    string.destroy();
    exe::MissionLuaHost_Initialize(self->players[79]);
    auto* luaStateOwner = &self->lua;
    exe::LuaStateOwner_ConstructBorrowedWithDoFile(luaStateOwner, at<s32>(pointer<u8>(at<s32>(self->players[79], 4)), 4));
    self->field_1A1C = kFunction_4C6880;
    exe::NativeString_Assign(&string2, kText_Scripts_global_luaMW_init_lua);
    exe::LuaStateOwner_RunScriptWithOverrides(luaStateOwner, &string2, 0);
    string2.destroy();
    exe::Settings_SetXboxCompatibilityMode(game::exe::var::settingsObject, g_F88A30);
    exe::InputBackend_ConfigureClass(g_F8BBF4, 0, 1, 0);
    exe::InputBackend_ConfigureClass(g_F8BBF4, 1, 1, 0);
    exe::InputBackend_ConfigureClass(g_F8BBF4, 2, 1, 0);
    exe::Gui_SetPointerActivationReader(kFunction_GuiInput_ReadPointerActivation);
    exe::function_A9AC60(kFunction_GuiListbox_ReadDefaultInput);
    exe::GuiSoundSet_Init(exe::SoundRequestQueue_GetSingleton(kFunction_GuiListbox_ReadDefaultInput));
    exe::function_A9AC80(kFunction_GuiSound_RequestSelectionFlags);
    exe::GuiButton_SetSelectionCallback(kFunction_GuiSound_RequestSelectionFlags);
    exe::GuiManager_GetOrCreate(kFunction_GuiSound_RequestSelectionFlags)->field_4 = kFunction_696590;
    g_F8BBFC = kFunction_Game_InputDeadlineCallback;
    auto* orCreate = exe::GuiManager_GetOrCreate(0);
    exe::GuiManager_SetSafeZoneVisible(orCreate, g_F88A31);
    if (self->field_55C == 0) exe::InputConfiguration_Load(&self->inputConfiguration, extra);
    callVirtual(exe::MenuPromptScreen_GetSingleton(0), 4 /* Empty10 */);
    callVirtual(exe::FrontEndFrame_GetOrCreate(0), 4);
    exe::GameSingleton_00f8aafc_GetOrCreate(0);
    exe::FileBlock_Destroy(advance(&string2, 8));
}

// 4F1830
CommandTarget* CommandTarget_InitializeRawStorage(CommandTarget* self) {
    self->place = g_F87574;
    self->field_C = g_F87578;
    self->field_10 = g_F8757C;
    at<u16>(self, 0) = 0;
    self->unit = 0;
    self->isUnit = 0;
    self->unitId = 0;
    self->radius = 0.0f;
    return self;
}

// 4F2590
bool Unit_IsLocalPlayerObjective(Unit* self) {
    auto* object_16 = g_E188A8.get();
    return exe::SzurkeNyil_ContainsUnit(object_16->szurkeNyil_21A4[object_16->field_18EC], self);
}

// 521EA0
// to polish: 3 places without a name
s32 CommandTarget_ResolveObject(CommandTarget* self) {
    if (self->isUnit == 0) return 0;
    if (self->unit != 0) return self->unit;
    const s32 unitId = self->unitId;
    if (unitId >= g_F89A10) {
        self->unit = at<s32>(g_F89AA8, (unitId - g_F89A60) * 16 + 12);
        return self->unit;
    }
    const s32 value = at<s32>(g_F89A54, (unitId - g_F89A0C) * 16 + 12);
    self->unit = value;
    return value;
}

// 523B30
ObserverHandle* ObserverHandle_Assign(ObserverHandle* self, Object_41* object) {
    auto* observed = self->observed.get();
    auto* observer_14 = object->observer_14.get();
    if (observed != observer_14) {
        if (observed) exe::Observer_UnregisterPair(observed, self);
        self->observed.address = addressOf(observer_14);
        if (observer_14) exe::Observer_RegisterPair(observer_14, self);
    }
    return self;
}

// 543410
// to polish: 7 places without a name
void CommandBar_SetButton(CommandBar* self, s32 arg1) {
    String string{};
    string.construct(pointer<char>(kText_ButtonLamp_Icon));
    checked::checkIndexShift<3>(advance(self, 4), arg1);
    const s32 value = s32(u32(arg1) << 3);
    exe::GuiWidget_FindChildByName(at<s32>(self->field_8, value), &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_ButtonText_Text));
    checked::checkIndexShift<3>(advance(self, 4), arg1);
    auto* childByName = exe::GuiWidget_FindChildByName(at<s32>(self->field_8, value), &string, 1);
    string.destroy();
    Object_44 local{};
    Object_45 local2{};
    Object_44* object{};
    s32 value2{};
    checked::checkIndexShift<3>(advance(self, 4), arg1);
    if (at<u8>(self->field_8, s32(u32(value) + 4)) == 0) {
        value2 = at<s32>(pointer<u8>(childByName->table), 80);
        local.field_0 = 32.0f;
        local.field_4 = 32.0f;
        local.field_8 = 32.0f;
        local.field_C = 1.0f;
        object = &local;
    }
    else {
        local2.field_0 = 255.0f;
        local2.field_4 = 255.0f;
        local2.field_8 = 2.3e+02f;
        local2.field_C = 1.0f;
        callVirtual(childByName, 20 /* SetColor */, {&local2});
        checked::checkIndexShift<3>(advance(self, 4), arg1);
        auto* child_8 = self->field_8.get();
        childByName = pointer<GuiWidget>(at<s32>(child_8, value));
        value2 = at<s32>(pointer<u8>(childByName->table), 96);
        object = pointer<Object_44>((addressOf(child_8) & 0xFFFFFF00u) | (arg1 == self->selected));
    }
    call(u32(value2), childByName, {object});
}

// 5828D0
BSP* identity(BSP* self, u32, u32) {
    return self;
}

// ---- functions whose arguments come in registers
void enter_4DC5C0(Cpu& c) { enterPrivate(c, 0, [&] { return Game_OnDestroy(incoming<Game*>(c.ecx), incoming<s32>(c.eax)); }); }
void enter_4DD5B0(Cpu& c) { enterPrivate(c, 1, [&] { return Game_OnInitOnce(incoming<Game*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_Game_ShowGameClosed), "auto_mission", "Game_ShowGameClosed", GAME_MEMBER(Game_ShowGameClosed)},
    {EXE_ROW(fn::mission::Game_UpdateMultiplayerInterface), "auto_mission", "Game_UpdateMultiplayerInterface", enter_4D80D0},
    {EXE_ROW(fn::mission::GameRecord_00ce7aac_Construct), "auto_mission", "GameRecord_00ce7aac_Construct", GAME_MEMBER(GameRecord_00ce7aac_Construct)},
    {s32(game::exe::fn::other::BSP_Game_OnDestroy), "auto_mission", "Game_OnDestroy", enter_4DC5C0},
    {s32(game::exe::fn::app::BSP_Game_OnInitOnce), "auto_mission", "Game_OnInitOnce", enter_4DD5B0},
    {EXE_ROW(fn::ai::BSP_CommandTarget_InitializeRawStorage), "auto_mission", "CommandTarget_InitializeRawStorage", GAME_MEMBER(CommandTarget_InitializeRawStorage)},
    {EXE_ROW(fn::mission::Unit_IsLocalPlayerObjective), "auto_mission", "Unit_IsLocalPlayerObjective", GAME_MEMBER(Unit_IsLocalPlayerObjective)},
    {EXE_ROW(fn::crew::orderedTarget), "auto_mission", "CommandTarget_ResolveObject", GAME_MEMBER(CommandTarget_ResolveObject)},
    {EXE_ROW(fn::mission::ObserverHandle_Assign), "auto_mission", "ObserverHandle_Assign", GAME_MEMBER(ObserverHandle_Assign)},
    {EXE_ROW(fn::mission::CommandBar_SetButton), "auto_mission", "CommandBar_SetButton", GAME_MEMBER(CommandBar_SetButton)},
    {EXE_ROW(fn::mission::identity), "auto_mission", "identity", GAME_MEMBER(identity)},
};
extern "C" const x32::Fn k3a_004D7D50 = GAME_MEMBER(Game_ShowGameClosed); extern "C" void k3_004D7D50(x32::Cpu& c) { k3a_004D7D50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F1830 = GAME_MEMBER(CommandTarget_InitializeRawStorage); extern "C" void k3_004F1830(x32::Cpu& c) { k3a_004F1830(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00521EA0 = GAME_MEMBER(CommandTarget_ResolveObject); extern "C" void k3_00521EA0(x32::Cpu& c) { k3a_00521EA0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
extern "C" const x32::Fn k3a_004DC5C0 = &::game::xmission4d7d50e::enter_4DC5C0; extern "C" void k3_004DC5C0(x32::Cpu& c) { k3a_004DC5C0(c); }   // K3 direct target (batch 6: adapter of this module)
