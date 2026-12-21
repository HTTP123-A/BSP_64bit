// xnetwork5da000e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5da000e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xlayout5da000e {
namespace {
// 5DA000
// to polish: 8 places without a name
Object_4* MultiGameLobbyScreen_OnListSelect(MultiGameLobbyScreen* self, Object_2* object) {
    auto* multiGameLobby = as<MultiGameLobby>(advance(self, -12));
    if (callVirtual<bool>(self->lobbySettingsPage.get(), 14)) {
        auto* child_228 = multiGameLobby->field_228.get();
        if (child_228->field_85 != 0) return child_228;
    }
    if (callVirtual<s32>(object, 23) == 2) {
        exe::GuiListbox_SelectIndex(self->guiListbox_9C, object->field_D8);
        if (self->animation == self->field_144) {
            auto* child_54 = g_E198B4->field_54.get();
            call(u32(child_54->field_8->field_C), &child_54->field_8);
        }
        exe::MultiGameLobby_SetFocus(multiGameLobby, self->field_98);
        auto* guiListbox_9C = self->guiListbox_9C.get();
        Object_9* object2 = pointer<Object_9>(at<s32>(self, -4));
        const s32 selectedIndex = exe::GuiListbox_GetSelectedIndex(guiListbox_9C);
        const s32 inst = exe::STL_inst(self->guiListbox_9C, selectedIndex);
        auto* result = call<Object_4*>(u32(object2->field_4), advance(self, -4), {inst, guiListbox_9C});
        return result;
    }
    auto* result2 = callVirtual<Object_4*>(object, 23);
    if (result2 == pointer<Object_4>(0x3)) return result2;
    auto* result3 = callVirtual<Object_4*>(object, 23);
    if (result3 == pointer<Object_4>(0x12)) {
        if (object == self->field_98.get()) {
            if (self->animation == self->field_144) {
                auto* child_542 = g_E198B4->field_54.get();
                call(u32(child_542->field_8->field_C), &child_542->field_8);
            }
            return exe::MultiGameLobby_SetFocus(multiGameLobby, self->field_98);
        }
        if (object == self->field_14.get()) {
            if (self->animation == self->field_144) {
                auto* child_543 = g_E198B4->field_54.get();
                call(u32(child_543->field_8->field_C), &child_543->field_8);
            }
            exe::MultiGameLobby_SetFocus(multiGameLobby, self->field_14);
            return exe::MultiGameLobby_ApplyLocalMap();
        }
        if (object == self->field_80.get()) {
            if (self->animation == self->field_144) {
                auto* child_544 = g_E198B4->field_54.get();
                call(u32(child_544->field_8->field_C), &child_544->field_8);
            }
            exe::MultiGameLobby_SetFocus(multiGameLobby, self->field_80);
            exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
            return exe::MultiGameLobbyScreen_SetEditable(multiGameLobby, 1);
        }
        if (object == self->field_1C.get()) {
            if (self->animation == self->field_144) {
                auto* child_545 = g_E198B4->field_54.get();
                call(u32(child_545->field_8->field_C), &child_545->field_8);
            }
            exe::MultiGameLobby_SetFocus(multiGameLobby, self->field_1C);
            auto* game2 = g_E188A8.get();
            const s32 value = at<s32>(pointer<u8>(at<s32>(game2, game2->localPlayer * 4 + 6348)), 40);
            g_E198AC->field_70->field_98 = value;
            g_E198AC->field_70->field_94 = 8;
            return exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 11);
        }
    }
    return result3;
}

// 5DA210
void MultiGameLobby_ConfirmLeave(MultiGameLobby* self) {
    if (callVirtual<bool>(self->field_18.get(), 14) && self->field_228->field_85 != 0) {
        exe::MultiGameLobbyScreen_SetEditable(self, 0);
        return;
    }
    exe::MultiGameLobby_SetFocus(self, self->field_A4);
    auto* game2 = g_E188A8.get();
    if (game2->paused != 0) {
        exe::MultiGameLobby_LeaveToMenu(self);
        return;
    }
    String string{};
    String string2{};
    String string3{};
    String string4{};
    String string5{};
    s32 length2{};
    char* characters{};
    if (game2->sessionMode == 1) {
        auto* child_2078 = game2->field_2078.get();
        if (!child_2078) child_2078 = game2->field_207C.get();
        if (child_2078->field_10 <= 1) {
            exe::MultiGameLobby_LeaveToMenu(self);
            return;
        }
        exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string2, kText_FE_multi_lobby_serverleaveconfirm);
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton, 1, &string2, 1, kFunction_PromptResult_CloseGame, 0, &string3, 0, 0, string.length, string.characters, 1);
        string2.destroy();
        characters = string3.characters.get();
        if (!characters) {
            exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
            return;
        }
        length2 = string3.length;
    }
    else {
        exe::NativeString_Assign(&string5, s32(game::exe::var::strings::empty));
        exe::NativeString_Assign(&string4, kText_FE_multi_lobby_clientleaveconfirm);
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton2, 1, &string4, 1, kFunction_PromptResult_LeaveLobby, 0, &string5, 0, 0, string.length, string.characters, 1);
        string4.destroy();
        characters = string5.characters.get();
        if (!characters) {
            exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
            return;
        }
        length2 = string5.length;
    }
    auto* singleton3 = exe::SizedStoragePool_GetSingleton(characters);
    exe::SizedStoragePool_ReturnBlock(singleton3, singleton3, characters, length2 + 1, 1);
    exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
}

// 5DACA0
void LobbyMapEntry_Destruct(LobbyMapEntry* self) {
    const s32 value_4 = self->field_14.field_4;
    auto* object = &self->field_14;
    if (value_4 != 0) {
        exe::STL_NativeStringRange_Destroy(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
    const s32 value_42 = self->field_4.field_4;
    auto* object2 = &self->field_4;
    if (value_42 != 0) {
        exe::STL_NativeStringRange_Destroy(value_42, object2->field_8, object2, self);
        exe::free(object2->field_4);
    }
    object2->field_4 = 0;
    object2->field_8 = 0;
    object2->field_C = 0;
}

// 5DAF10
LobbyMapEntry* LobbyMapEntry_CopyConstruct(LobbyMapEntry* self, Object_31* object) {
    self->field_0 = object->field_0;
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_4, &object->field_4);
    exe::STL_CheckedNativeStringVector_CopyConstruct(&self->field_14, &object->field_14);
    return self;
}

// 5DECA0
// to polish: 7 places without a name
void MultiGameLobby_RefreshMapIfChanged(MultiGameLobby* self) {
    auto* game2 = g_E188A8.get();
    if (game2->localSlot >= 0) {
        const s32 localPlayer = game2->localPlayer;
        if (localPlayer >= 0 && localPlayer <= 7) {
            auto* mission = game2->mission.get();
            if (mission && mission->field_914 != 0 && (self->field_2D4.get() != mission || self->field_2D8 != at<s32>(pointer<u8>(at<s32>(game2, localPlayer * 4 + 6348)), 40))) {
                self->field_2D4.address = addressOf(mission);
                auto* game3 = g_E188A8.get();
                const s32 value = at<s32>(pointer<u8>(at<s32>(game3, game3->localPlayer * 4 + 6348)), 40);
                self->field_2D8 = value;
                auto* result = exe::function_5D8650();
                const s32 value2 = addressOf(advance(result, self->field_2D8 * 340 + 184));
                exe::Game_AssignConsoleString2198(g_E188A8, result);
                exe::MissionStats_ResetForMission(result);
                StringVector stringVector{};
                stringVector.field_4 = 0;
                stringVector.field_8 = 0;
                stringVector.field_C = 0;
                stringVector.field_10.length = 0;
                stringVector.field_10.characters.address = 0;
                stringVector.field_18 = 1;
                exe::NativeString_AssignHeader(&stringVector.field_10, &self->field_2D4->field_920);
                exe::StringVector_Assign(&stringVector, value2 + 100);
                stringVector.field_18 = self->field_2D8 == 1;
                exe::LoadingScreen_SetMissionText(&stringVector);
                exe::Game_ClearPendingMissionName(&stringVector, 0);
            }
        }
    }
}

// 5DEF80
void function_5DEF80(Object_35* object, Object_35* object2, s32* to) {
    const s32 value = addressOf(to + 1);
    const s32 value2 = addressOf(to + 5);
    for (; object != object2; object = advance(object, 36)) {
        object->field_0 = *to;
        exe::StringVector_Assign(as<StringVector>(object->items_4), value);
        exe::StringVector_Assign(advance(object, 20), value2);
    }
}

// 5DF0F0
Object_37* function_5DF0F0(Object_36* self, Object_36* object, Object_37* object2, u32, u32, u32) {
    for (;;) {
        if (self == object) return object2;
        if (object2) {
            object2->field_0 = self->field_0;
            exe::STL_CheckedNativeStringVector_CopyConstruct(&object2->field_4, &self->field_4);
            exe::STL_CheckedNativeStringVector_CopyConstruct(&object2->field_14, &self->field_14);
        }
        object2 = advance(object2, 36);
        self = advance(self, 36);
    }
}


x32::Rep rows[] = {
    {EXE_ROW(fn::network::MultiGameLobbyScreen_OnListSelect), "auto_network", "MultiGameLobbyScreen_OnListSelect", GAME_MEMBER(MultiGameLobbyScreen_OnListSelect)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_ConfirmLeave), "auto_network", "MultiGameLobby_ConfirmLeave", GAME_MEMBER(MultiGameLobby_ConfirmLeave)},
    {EXE_ROW(fn::network::BSP_LobbyMapEntry_Destruct), "auto_network", "LobbyMapEntry_Destruct", GAME_MEMBER(LobbyMapEntry_Destruct)},
    {EXE_ROW(fn::network::BSP_LobbyMapEntry_CopyConstruct), "auto_network", "LobbyMapEntry_CopyConstruct", GAME_MEMBER(LobbyMapEntry_CopyConstruct)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_RefreshMapIfChanged), "auto_network", "MultiGameLobby_RefreshMapIfChanged", GAME_MEMBER(MultiGameLobby_RefreshMapIfChanged)},
    {EXE_ROW(fn::network::fn_5DEF80), "auto_network", "function_5DEF80", GAME_CDECL(function_5DEF80)},
    {EXE_ROW(fn::network::fn_5DF0F0), "auto_network", "function_5DF0F0", GAME_REGISTERS(function_5DF0F0)},
};
extern "C" const x32::Fn k3a_005DAF10 = GAME_MEMBER(LobbyMapEntry_CopyConstruct); extern "C" void k3_005DAF10(x32::Cpu& c) { k3a_005DAF10(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005DECA0 = GAME_MEMBER(MultiGameLobby_RefreshMapIfChanged); extern "C" void k3_005DECA0(x32::Cpu& c) { k3a_005DECA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005DACA0 = GAME_MEMBER(LobbyMapEntry_Destruct); extern "C" void k3_005DACA0(x32::Cpu& c) { k3a_005DACA0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005DEF80 = GAME_CDECL(function_5DEF80); extern "C" void k3_005DEF80(x32::Cpu& c) { k3a_005DEF80(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005DF0F0 = GAME_REGISTERS(function_5DF0F0); extern "C" void k3_005DF0F0(x32::Cpu& c) { k3a_005DF0F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
