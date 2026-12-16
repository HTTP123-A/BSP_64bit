// xnetwork5d71b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5d71b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5d71b0e {
namespace {
// 5D71B0
// to polish: 2 places without a name
bool MultiGameLobby_CheckClientCompatibility(MultiGameLobby* self) {
    auto* game2 = g_E188A8.get();
    String string{};
    String string2{};
    String string3{};
    if (part<s32>(game2->items_7A0, 4392) >= 0) {
        const s32 value = part<s32>(game2->items_7A0, 4428);
        if (value >= 0 && value <= 7 && game2->mission && game2->mission->field_914 != 0) {
            if (game2->sessionMode == 1) {
                if (!exe::MultiGameLobby_SlotsMeetContentMasks()) {
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string2, kText_globals_some_clients_incompatible);
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton, 2, &string2, 2, 0, 0, &string3, 0, 0, string.length, string.characters, 1);
                    exe::NativeString_DestroyStorage(&string2);
                    exe::NativeString_DestroyStorage(&string3);
                    return false;
                }
                game2 = g_E188A8.get();
                if (game2->sessionMode == 1) {
                    if (exe::Lobby_CountUnreadyPlayers()) {
                        exe::Session_DismissLoadPrompt();
                        self->field_271 = 1;
                        auto* object_8 = g_F8A2FC.get();
                        if (object_8) object_8->field_75 = 1;
                        exe::Session_CollectIncompatibleClients(&g_E188A8->session);
                        return true;
                    }
                    game2 = g_E188A8.get();
                }
            }
            if (game2->sessionMode != 0 && game2->paused == 0 && (game2->sessionMode == 1 || game2->field_207C->field_C4 != 0)) {
                exe::MultiGameLobbyScreen_RefreshLocalReady(self);
                auto* game3 = g_E188A8.get();
                const s32 value2 = part<s32>(game3->items_7A0, 4428);
                const s32 value3 = (value2 & 0xFFFFFF00u) | (pointer<u8>(at<s32>(game3, value2 * 4 + 6348))[12] == 0);
                exe::Session_RequestPlayerReady(&game3->session, part<s32>(game3->items_7A0, 4392), value3, 1);
            }
        }
    }
    return false;
}

// 5D8410
void MultiGameLobby_LeaveToMenu(MultiGameLobby* self) {
    String string{};
    string.construct(pointer<char>(game::exe::var::strings::empty));
    exe::MainMenuCommandBar_SetHelpLine(g_E1930C, &string);
    string.destroy();
    self->field_270 = 0;
    exe::MultiMenu_LeaveToMainInterface(g_E198B4);
    exe::MultiChatScreen_ClearLogs(g_E198B4->multiChatScreen_54);
    exe::function_AA83F0(self->field_134);
    auto* guiScroller = &self->field_158;
    exe::GuiScroller_SetScrollRange(guiScroller, 0);
    exe::GuiScroller_AttachContent(guiScroller, 0);
    exe::function_AA83F0(self->field_B4);
    auto* guiScroller2 = &self->field_CC;
    exe::GuiScroller_SetScrollRange(guiScroller2, 0);
    exe::GuiScroller_AttachContent(guiScroller2, 0);
    if (g_E188A8->paused == 0) g_E19614 = 0;
}

// 5D8530
void MultiGameLobby_ConfirmKickPlayer(MultiGameLobby* self) {
    if (!self) return;
    void* p = &self->field_58;
    s32 value{};
    if (!p) {
        value = 0;
    }
    else {
        value = s32(std::strlen(as<char>(p)));
    }
    exe::NativeString_Resize(&g_E195CC, value, 0);
    auto* characters = g_E195CC.characters.get();
    if (characters) std::memcpy(characters, p, u32(g_E195CC.length));
    exe::Game_ParticipantSideHasRoom(g_E188A8, self);
    String string2{};
    exe::NativeString_Assign(&string2, kText_FE_multi_lobby_kickplayerconfirm);
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 1, &string2, 1, kFunction_PromptResult_KickPlayer, 0, &g_E195CC, 0, 0, string.length, string.characters, 1);
    string2.destroy();
    exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
}

// 5D8650
s32 function_5D8650() {
    Object_12* object = pointer<Object_12>(g_E198AC->field_5C + 36);
    const s32 forEntryKind = exe::MenuRecords_FindForEntryKind(g_E188A8->menuRecords_60C);
    const s32 value_4 = object->field_4;
    return forEntryKind * 1076 + object->field_4;
}

// 5D86B0
s32 function_5D86B0() {
    Object_13* object = pointer<Object_13>(g_E198AC->field_5C + 36);
    const s32 forEntryKind = exe::MenuRecords_FindForEntryKind(g_E19594);
    const s32 value_4 = object->field_4;
    return forEntryKind * 1076 + object->field_4;
}

// 5D8800
void MultiGameLobby_PromptSwapSlotRequest(MultiGameLobby* self, s32 extra) {
    auto* game2 = g_E188A8.get();
    if (g_E0895C.get() != pointer<MultiGameLobby>(0xFFFFFFFF) || extra != part<s32>(game2->items_7A0, 4428)) {
        exe::Session_SwapSlotRefuse(&game2->session, self, extra);
        return;
    }
    g_E0895C.address = addressOf(self);
    g_E08960 = extra;
    String string2{};
    exe::NativeString_Assign(&string2, kText_FE_multi_lobby_wantswapslot);
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    String string3{};
    auto* assign = exe::NativeString_Assign(&string3, advance(g_E188A8.get(), s32(addressOf(self)) * 280 + 1952));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 1, &string2, 1, kFunction_PromptResult_AcceptSlotSwap, 0, assign, 0, 0, string.length, string.characters, 1);
    string3.destroy();
    string2.destroy();
    exe::FrontEndPrompt_FocusFirstNavigation(exe::MenuPromptScreen_GetSingleton(0));
}

// 5D8950
void MultiGameLobby_ShowSwapSlotRefused(s32 extra) {
    if (g_E08958 == -1) return;
    String string3{};
    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
    String string2{};
    exe::NativeString_Assign(&string2, kText_FE_multi_lobby_swapslotrefused);
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
    exe::MenuPromptScreen_Raise(singleton, 1, &string2, 2, 0, 0, &string3, 0, 0, string.length, string.characters, 1);
    string2.destroy();
    string3.destroy();
    g_E08958 = -1;
    table_E1959C[extra] = g_E188A8->clock + 3e+01f;
}

// 5D8A70
void MultiGameLobbyScreen_DeleteRowObjects(MultiGameLobbyScreen* self) {
    u32 value = 0u;
    for (;;) {
        auto* child_234 = self->field_234.get();
        if (!child_234 || value >= u32(s32(self->field_238.address - addressOf(child_234)) >> 2)) break;
        auto* child_2342 = self->field_234.get();
        Object_16* child_0 = pointer<Object_16>(child_2342->items_0[s32(value)]);
        auto* p = &child_2342->items_0[s32(value)];
        if (child_0) {
            callVirtual(child_0, 1, {1});
            *p = 0;
        }
        ++value;
    }
    auto* child_238 = self->field_238.get();
    auto* child_2343 = self->field_234.get();
    if (child_2343 == child_238) return;
    const s32 value2 = s32(self->field_238.address - addressOf(child_238)) >> 2;
    const s32 value3 = value2 * 4;
    auto* object = advance(child_2343, value3);
    if (value2 > 0) exe::memmove_s(child_2343, value3, child_238, value3);
    self->field_238.address = addressOf(object);
}

// 5D8B30
// to polish: 4 places without a name
bool MultiGameLobby_IsLocalMapAvailable() {
    auto* game2 = g_E188A8.get();
    if (game2->mission && game2->mission->field_914 != 0) {
        const s32 value = at<s32>(pointer<u8>(at<s32>(game2, part<s32>(game2->items_7A0, 4428) * 4 + 6348)), 40);
        const s32 result = exe::function_5D8650();
        if (exe::TacticalLibrary_IsMapUnlocked(g_E198AC->tacticalLibrary_70, result, value)) return true;
    }
    return false;
}

// 5D8B80
// to polish: 9 places without a name
s32 LobbyLayout_RefreshSelection(LobbyLayout* self) {
    if (self->field_2F0 != -1) {
        const s32 value_2F4 = self->field_2F4;
        if (value_2F4 != -1) {
            const s32 result = exe::function_5D5160(self);
            Object_18* object = pointer<Object_18>(result + 20);
            String* string = pointer<String>(object->field_4 + value_2F4 * 8);
            as<String>(&g_E195BC)->assign(*string);
            if (g_E188A8->sessionMode != 2) return s32(game::exe::var::data::data_E195BC);
            const s32 value_2F42 = self->field_2F4;
            const s32 result2 = exe::function_5D5160(self);
            Object_19* object2 = pointer<Object_19>(result2 + 4);
            s32 value = at<s32>(object2->field_4, value_2F42 * 8 + 4);
            if (value == 0) value = game::exe::var::data::emptyDigits;
            exe::Game_SetCommandLineText(g_E188A8, value);
            return s32(game::exe::var::data::data_E195BC);
        }
    }
    exe::NativeString_Resize(&g_E195BC, 0, 0);
    auto* characters = g_E195BC.characters.get();
    if (characters) std::memcpy(characters, pointer<void>(game::exe::var::strings::empty), u32(g_E195BC.length));
    exe::NativeString_Resize(&g_E195C4, 0, 0);
    auto* characters2 = g_E195C4.characters.get();
    if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::strings::empty), u32(g_E195C4.length));
    self->field_2F0 = -1;
    self->field_2F4 = -1;
    s32 value2 = 0;
    s32 value3 = 0;
    Object_21* child_2E4{};
    Object_21* child_2E42{};
    s32 stricmp{};
    Object_22* object3{};
    s32 value4{};
    Object_22* object4{};
    bool leave{};
    Object_21* child_2E43{};
    Game* game2{};
    s32 length2{};
    Object_24* object5{};
    s32 value_0{};
    for (;;) {
        auto* child_2E44 = self->field_2E4.get();
        if (!child_2E44) return s32(game::exe::var::data::data_E195BC);
        const u32 value5 = (self->field_2E8 - s32(addressOf(child_2E44))) / 36;
        if (u32(value3) >= value5) return s32(game::exe::var::data::data_E195BC);
        if (!g_E188A8->mission) {
            ++value3;
            value2 += 36;
        }
        else {
            auto* child_2E45 = self->field_2E4.get();
            if (at<s32>(self->field_2E4, value2) == g_E188A8->mission->field_1098) {
                s32 value6 = 0;
                for (;;) {
                    child_2E43 = self->field_2E4.get();
                    child_2E42 = self->field_2E4.get();
                    value4 = at<s32>(child_2E42, value2 + 8);
                    object4 = as<Object_22>(advance(child_2E42, value2 + 4));
                    leave = false;
                    if (value4 == 0 || u32(value6) >= u32(object4->field_8 - value4 >> 3)) break;
                    child_2E4 = self->field_2E4.get();
                    object3 = as<Object_22>(advance(child_2E4, value2 + 4));
                    game2 = g_E188A8.get();
                    length2 = game2->field_600.length;
                    object5 = as<Object_24>(object3->field_4.get() + value6);
                    value_0 = object5->field_0;
                    if (value_0 == length2) {
                        if (value_0 == 0) {
                            stricmp = length2 != 0 ? -1 : 0;
                        }
                        else if (length2 == 0) {
                            stricmp = 1;
                        }
                        else {
                            stricmp = exe::stricmp(object5->field_4, game2->field_600.characters);
                        }
                        if (stricmp == 0) {
                            leave = true;
                            break;
                        }
                    }
                    ++value6;
                }
                if (!leave) {
                    ++value3;
                    value2 += 36;
                }
                else {
                    auto* child_2E46 = self->field_2E4.get();
                    auto* child_2E47 = self->field_2E4.get();
                    auto* object6 = as<Object_23>(&child_2E47->items_14[value2]);
                    const s32 value7 = value6 * 8;
                    auto* string2 = advance(object6->field_4.get(), value7);
                    as<String>(&g_E195BC)->assign(*string2);
                    auto* child_2E48 = self->field_2E4.get();
                    auto* child_2E49 = self->field_2E4.get();
                    auto* object7 = as<Object_22>(advance(child_2E49, value2 + 4));
                    auto* string3 = advance(object7->field_4.get(), value7);
                    as<String>(&g_E195C4)->assign(*string3);
                    self->field_2F0 = value3;
                    self->field_2F4 = value6;
                    ++value3;
                    value2 += 36;
                }
            }
            else {
                ++value3;
                value2 += 36;
            }
        }
    }
}

// 5D8FC0
// to polish: 5 places without a name
void LobbyLayout_SelectDefault(LobbyLayout* self) {
    if (g_E188A8->mission) {
        s32 value = 0;
        s32 value2 = 0;
        for (;;) {
            auto* child_2E4 = self->field_2E4.get();
            if (!child_2E4) break;
            const u32 value3 = (self->field_2E8 - s32(addressOf(child_2E4))) / 36;
            if (u32(value2) >= value3) break;
            auto* child_2E42 = self->field_2E4.get();
            if (at<s32>(self->field_2E4, value) == g_E188A8->mission->field_1098) {
                auto* child_2E43 = self->field_2E4.get();
                auto* child_2E44 = self->field_2E4.get();
                const s32 value4 = at<s32>(child_2E44, value + 24);
                auto* object = as<Object_23>(&child_2E44->items_14[value]);
                if (value4 != 0 && object->field_8 - value4 >> 3 != 0) {
                    auto* child_2E45 = self->field_2E4.get();
                    auto* object2 = as<Object_23>(&child_2E45->items_14[value]);
                    auto* child_4 = object2->field_4.get();
                    as<String>(&g_E195BC)->assign(*child_4);
                    auto* child_2E46 = self->field_2E4.get();
                    auto* child_2E47 = self->field_2E4.get();
                    auto* object3 = as<Object_22>(advance(child_2E47, value + 4));
                    auto* child_42 = object3->field_4.get();
                    as<String>(&g_E195C4)->assign(*child_42);
                    self->field_2F0 = value2;
                    self->field_2F4 = 0;
                    if (self->field_2F8 == -1 && self->field_2FC == -1) {
                        self->field_2F8 = value2;
                        self->field_2FC = self->field_2F4;
                    }
                    auto* child_2E48 = self->field_2E4.get();
                    auto* object4 = as<Object_22>(advance(self->field_2E4.get(), value + 4));
                    auto* characters = object4->field_4->characters.get();
                    if (!characters) characters = pointer<char>(game::exe::var::data::emptyDigits);
                    auto* string = &g_E188A8->field_600;
                    s32 value5{};
                    if (!characters) {
                        value5 = 0;
                    }
                    else {
                        value5 = s32(std::strlen(as<char>(characters)));
                    }
                    exe::NativeString_Resize(string, value5, 0);
                    auto* characters2 = string->characters.get();
                    if (characters2) std::memcpy(characters2, characters, u32(string->length));
                }
            }
            ++value2;
            value += 36;
        }
    }
}

// ---- functions whose arguments come in registers
void enter_5D8950(Cpu& c) { enterPrivate(c, 0, [&] { return MultiGameLobby_ShowSwapSlotRefused(incoming<s32>(c.edx)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGameLobby_CheckClientCompatibility), "auto_network", "MultiGameLobby_CheckClientCompatibility", GAME_MEMBER(MultiGameLobby_CheckClientCompatibility)},
    {EXE_ROW(fn::hud::BSP_MultiGameLobby_LeaveToMenu), "auto_network", "MultiGameLobby_LeaveToMenu", GAME_MEMBER(MultiGameLobby_LeaveToMenu)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_ConfirmKickPlayer), "auto_network", "MultiGameLobby_ConfirmKickPlayer", GAME_MEMBER(MultiGameLobby_ConfirmKickPlayer)},
    {EXE_ROW(fn::network::fn_5D8650), "auto_network", "function_5D8650", GAME_STDCALL(function_5D8650)},
    {EXE_ROW(fn::network::fn_5D86B0), "auto_network", "function_5D86B0", GAME_STDCALL(function_5D86B0)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_PromptSwapSlotRequest), "auto_network", "MultiGameLobby_PromptSwapSlotRequest", GAME_REGISTERS(MultiGameLobby_PromptSwapSlotRequest)},
    {s32(game::exe::fn::network::BSP_MultiGameLobby_ShowSwapSlotRefused), "auto_network", "MultiGameLobby_ShowSwapSlotRefused", enter_5D8950},
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_DeleteRowObjects), "auto_network", "MultiGameLobbyScreen_DeleteRowObjects", GAME_MEMBER(MultiGameLobbyScreen_DeleteRowObjects)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_IsLocalMapAvailable), "auto_network", "MultiGameLobby_IsLocalMapAvailable", GAME_STDCALL(MultiGameLobby_IsLocalMapAvailable)},
    {EXE_ROW(fn::network::BSP_LobbyLayout_RefreshSelection), "auto_network", "LobbyLayout_RefreshSelection", GAME_MEMBER(LobbyLayout_RefreshSelection)},
    {EXE_ROW(fn::network::BSP_LobbyLayout_SelectDefault), "auto_network", "LobbyLayout_SelectDefault", GAME_MEMBER(LobbyLayout_SelectDefault)},
};
extern "C" const x32::Fn k3a_005D71B0 = GAME_MEMBER(MultiGameLobby_CheckClientCompatibility); extern "C" void k3_005D71B0(x32::Cpu& c) { k3a_005D71B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D8410 = GAME_MEMBER(MultiGameLobby_LeaveToMenu); extern "C" void k3_005D8410(x32::Cpu& c) { k3a_005D8410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D8650 = GAME_STDCALL(function_5D8650); extern "C" void k3_005D8650(x32::Cpu& c) { k3a_005D8650(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D86B0 = GAME_STDCALL(function_5D86B0); extern "C" void k3_005D86B0(x32::Cpu& c) { k3a_005D86B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D8A70 = GAME_MEMBER(MultiGameLobbyScreen_DeleteRowObjects); extern "C" void k3_005D8A70(x32::Cpu& c) { k3a_005D8A70(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D8B30 = GAME_STDCALL(MultiGameLobby_IsLocalMapAvailable); extern "C" void k3_005D8B30(x32::Cpu& c) { k3a_005D8B30(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
