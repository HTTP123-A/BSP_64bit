// xmission4d7d50e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmission4d7d50e_calls.h"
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
// to polish: 8 places without a name, block left with break, long
void Game_UpdateMultiplayerInterface(Game* self) {
    auto* object_10 = g_F8A2FC.get();
    if (object_10) callVirtual(object_10, 3, {self->frameTime});
    auto* multiMenu = g_E198B4.get();
    if (multiMenu) exe::MultiMenu_UpdateOnlineInterface(multiMenu);
    auto* session = &self->session;
    Object_9 local{};
    local.session_4.address = addressOf(session);
    exe::function_76A750();
    const s32 sessionMode = self->sessionMode;
    if (sessionMode == 0) {
        g_F1B038.address = 0;
        return;
    }
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    String string2{};
    struct { String part; u8 rest[4]; } string3_{};
    String& string3 = string3_.part;
    do {
        const s32 value_624 = self->field_624;
        if (value_624 != 1 && value_624 != 2) {
            if (sessionMode == 2 && exe::Session_IsClientStage3Or4(session) && value_624 == 0 && self->field_610 == 0) {
                const s32 state = self->state;
                const bool yes = self->field_207C->field_9C == 3;
                part<u8>(local.field_0, 0) = yes;
                if (state != 13 && state != 12) {
                    exe::MultiMenu_LeaveToMainInterface(g_E198B4);
                    if (g_F1B038.get() != pointer<MenuPromptScreen>(0x2)) {
                        exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 27);
                        MultiErrorScreen* multiErrorScreen_50{};
                        s32 value{};
                        if (!yes) {
                            if (g_F8ABE8->field_128 == 0) {
                                auto* object_102 = g_F8A2FC.get();
                                if (object_102 && !callVirtual<bool>(object_102, 103) && !callVirtual<bool>(g_F8A2FC.get(), 16)) {
                                    multiErrorScreen_50 = g_E198B4->multiErrorScreen_50.get();
                                    value = 1;
                                }
                                else {
                                    multiErrorScreen_50 = g_E198B4->multiErrorScreen_50.get();
                                    value = 2;
                                }
                            }
                            else {
                                multiErrorScreen_50 = g_E198B4->multiErrorScreen_50.get();
                                value = 6;
                            }
                        }
                        else {
                            multiErrorScreen_50 = g_E198B4->multiErrorScreen_50.get();
                            value = 3;
                        }
                        exe::MultiErrorScreen_SetErrorCode(multiErrorScreen_50, value);
                    }
                    g_F1B038.address = 0;
                    exe::MultiplayerInterface_ApplyPendingSize(g_E198B4);
                }
                else {
                    auto* menuPromptScreen = g_F1B038.get();
                    if (!menuPromptScreen) {
                        exe::Game_ShowSessionLostMessage(self, local.field_0);
                    }
                    else if (menuPromptScreen != pointer<MenuPromptScreen>(0x1)) {
                        exe::function_4254B0(menuPromptScreen, kText_GGame_MultiInterfaceUpdate_SCENE_TERM);
                        local.field_0 = 16;
                        exe::Game_EnqueueStateRequest(advance(self, 1496), &local);
                    }
                }
            }
        }
        else if (self->field_610 == 0) {
            const s32 state2 = self->state;
            if (state2 != 13 && state2 != 12) {
                exe::MultiMenu_LeaveToMainInterface(g_E198B4);
                if (g_F1B038.get() != pointer<MenuPromptScreen>(0x2)) {
                    exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 27);
                    exe::MultiErrorScreen_SetErrorCode(g_E198B4->multiErrorScreen_50, 7);
                }
                g_F1B038.address = 0;
                exe::MultiplayerInterface_ApplyPendingSize(g_E198B4);
            }
            else {
                auto* menuPromptScreen2 = g_F1B038.get();
                if (!menuPromptScreen2) {
                    if (sessionMode == 2) {
                        String* string4{};
                        if (value_624 == 1) {
                            exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                            exe::NativeString_Assign(&string2, kText_FE_multi_terminated_client);
                            at<s32>(&string, 8) = value_624;
                            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                            auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
                            exe::MenuPromptScreen_Raise(singleton, 2, &string2, 2, kFunction_PromptResult_LeaveSession_, 0, &string3, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                            exe::NativeString_DestroyStorage(&string2);
                            string4 = &string3;
                        }
                        else {
                            exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                            exe::NativeString_Assign(&string3, kText_ingame_multi_gameclosed_xbox);
                            at<s32>(&string, 8) = 1;
                            exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                            auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
                            exe::MenuPromptScreen_Raise(singleton2, 2, &string3, 2, kFunction_PromptResult_LeaveSession_, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                            exe::NativeString_DestroyStorage(&string3);
                            string4 = &string2;
                        }
                        exe::NativeString_DestroyStorage(string4);
                        self->field_608 = 1;
                        exe::Game_SetCinematicMode(self, 1, 0, 1);
                        auto* object_15 = g_E19698.get();
                        if (object_15) object_15->field_4 = 0;
                    }
                    else {
                        if (state2 != 13) break;
                        exe::MenuPromptScreen_GetSingleton(menuPromptScreen2)->field_288 = 1;
                        exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                        exe::NativeString_Assign(&string3, kText_FE_multi_terminated);
                        at<s32>(&string, 8) = 1;
                        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                        auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
                        exe::MenuPromptScreen_Raise(singleton3, 2, &string3, 2, kFunction_PromptResult_LeaveSession_, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                        exe::NativeString_DestroyStorage(&string3);
                        exe::NativeString_DestroyStorage(&string2);
                    }
                }
                else {
                    if (menuPromptScreen2 == pointer<MenuPromptScreen>(0x1)) break;
                    exe::function_4254B0(state2, kText_GGame_MultiInterfaceUpdate_SCENE_AUTO_TE);
                    local.field_0 = 16;
                    exe::Game_EnqueueStateRequest(advance(self, 1496), &local);
                }
            }
            self->field_624 = 3;
        }
    } while (false);
    if (self->state == 13) {
        bool leave{};
        do {
            auto* object_16 = g_E188A8.get();
            leave = false;
            s32 value_614{};
            if (object_16->field_61C == 0) {
                value_614 = object_16->field_614;
                if (object_16->field_1FE4 == 0 && value_614 != 9 && value_614 != 8) break;
            }
            else {
                value_614 = object_16->field_614;
            }
            if (value_614 == 4 || value_614 == 5 || value_614 == 6 || value_614 == 7) {
                exe::Game_UpdatePlayerSlotUnitFlags(self);
                leave = true;
            }
        } while (false);
        if (!leave && !exe::function_6529E0(g_E198C4->field_BC)) exe::Game_UpdatePlayerSlotUnitFlags(self);
        auto* object = self->players[s32(self->players[8].address)].get();
        if (s16(object->field_10) > 0 && object->field_18 == 0) {
            g_E19698->field_4 = 0;
            self->players[s32(self->players[8].address)]->field_18 = 1;
        }
    }
    const s32 state3 = self->state;
    if (state3 == 12 || state3 == 13 || state3 == 18) exe::Session_BroadcastQueuedMessages(local.session_4);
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
    const s32 value = arg1 * 8;
    exe::GuiWidget_FindChildByName(at<s32>(self->field_8, value), &string, 1);
    string.destroy();
    string.construct(pointer<char>(kText_ButtonText_Text));
    auto* childByName = exe::GuiWidget_FindChildByName(at<s32>(self->field_8, value), &string, 1);
    string.destroy();
    Object_44 local{};
    Object_45 local2{};
    Object_44* object{};
    s32 value2{};
    if (self->field_8->items_4[value] == 0) {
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
    {EXE_ROW(fn::mission::Game_UpdateMultiplayerInterface), "auto_mission", "Game_UpdateMultiplayerInterface", GAME_MEMBER(Game_UpdateMultiplayerInterface)},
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
