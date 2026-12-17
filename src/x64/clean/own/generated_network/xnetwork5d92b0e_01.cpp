// xnetwork5d92b0e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xnetwork5d92b0e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xnetwork5d92b0e {
namespace {
// 5D92B0
void MultiGameLobby_SelectMapByName(MultiGameLobby* self, String* string, s32 arg2) {
    auto* characters = string->characters.get();
    if (characters && exe::stricmp(characters, s32(game::exe::var::strings::empty)) != 0) {
        Object_3* length2 = nullptr;
        s32 value = 0;
        bool leave = false;
        String string2{};
        s32 value_2E4{};
        Object_5* object{};
        s32 value_2E42{};
        Object_4* object2{};
        s32 value2{};
        s32 value_2E43{};
        Object_3* child_0{};
        Object_3* length3{};
        Object_4* object3{};
        s32 stricmp{};
        s32 value3{};
        for (;;) {
            const s32 value_2E44 = self->field_2E4;
            string2.length = addressOf(length2);
            if (value_2E44 == 0) {
                leave = true;
                break;
            }
            const u32 value4 = (self->field_2E8 - value_2E44) / 36;
            if (u32(value) >= value4) {
                leave = true;
                break;
            }
            const s32 value_2E45 = self->field_2E4;
            bool leave2 = false;
            if (at<s32>(length2, self->field_2E4) == arg2) {
                value2 = 0;
                for (;;) {
                    value_2E4 = self->field_2E4;
                    value_2E43 = self->field_2E4;
                    value3 = at<s32>(length2, value_2E43 + 8);
                    object2 = as<Object_4>(&length2->items_4[value_2E43]);
                    if (value3 == 0 || u32(value2) >= u32(object2->field_8 - value3 >> 3)) break;
                    value_2E42 = self->field_2E4;
                    object3 = as<Object_4>(&length2->items_4[value_2E42]);
                    length3 = pointer<Object_3>(string->length);
                    object = pointer<Object_5>(object3->field_4 + value2 * 8);
                    child_0 = object->field_0.get();
                    if (child_0 == length3) {
                        if (!child_0) {
                            stricmp = length3 ? -1 : 0;
                        }
                        else if (!length3) {
                            stricmp = 1;
                        }
                        else {
                            stricmp = exe::stricmp(object->field_4, string->characters);
                        }
                        if (stricmp == 0) {
                            leave2 = true;
                            break;
                        }
                    }
                    length2 = pointer<Object_3>(string2.length);
                    ++value2;
                }
            }
            if (leave2) break;
            ++value;
            length2 = advance(length2, 36);
        }
        if (!leave) {
            const s32 value_2E46 = self->field_2E4;
            const s32 value_2E47 = self->field_2E4;
            const s32 value5 = value * 9;
            Object_6* object4 = pointer<Object_6>(value_2E47 + value5 * 4 + 20);
            String* string3 = pointer<String>(object4->field_4 + value2 * 8);
            as<String>(&g_E195BC)->assign(*string3);
            self->field_2F0 = value;
            self->field_2F4 = value2;
        }
        else {
            string2.construct(pointer<char>(game::exe::var::strings::empty));
            exe::MultiGameLobby_SelectMapByName(self, &string2, -1);
            string2.destroy();
            auto* guiListbox = g_E188A8.get();
            const s32 value_0 = guiListbox->field_600.field_0;
            auto* object5 = &guiListbox->field_600;
            if (value_0 != 0) {
                auto* sizedStoragePool_4 = object5->sizedStoragePool_4.get();
                if (sizedStoragePool_4) {
                    auto* singleton = exe::SizedStoragePool_GetSingleton(sizedStoragePool_4);
                    exe::SizedStoragePool_ReturnBlock(singleton, singleton, sizedStoragePool_4, value_0 + 1, 1);
                }
                object5->sizedStoragePool_4.address = 0;
                object5->field_0 = 0;
            }
            auto* sizedStoragePool_42 = object5->sizedStoragePool_4.get();
            if (sizedStoragePool_42) std::memcpy(sizedStoragePool_42, pointer<void>(game::exe::var::strings::empty), u32(object5->field_0));
        }
    }
    else {
        self->field_2F4 = -1;
        self->field_2F0 = -1;
        exe::NativeString_Resize(&g_E195BC, 0, 0);
        auto* characters2 = g_E195BC.characters.get();
        if (characters2) std::memcpy(characters2, pointer<void>(game::exe::var::strings::empty), u32(g_E195BC.length));
        exe::NativeString_Resize(&g_E195C4, 0, 0);
        auto* characters3 = g_E195C4.characters.get();
        if (characters3) std::memcpy(characters3, pointer<void>(game::exe::var::strings::empty), u32(g_E195C4.length));
    }
}

// 5D9660
// to polish: block left with break
void MultiGameLobbyScreen_StepSelectedSlotAi(MultiGameLobbyScreen* self, s32 arg1, s32 arg2) {
    if (callVirtual<bool>(g_F8A2FC.get(), 102) && g_F8A2FC->field_4D != 0) return;
    const s32 value = u8(arg2);
    if (u8(arg1) == 0 && u8(value) == 0) return;
    String string{};
    exe::NativeString_Assign(&string, kText_Players_Listbox);
    self->guiListbox_A8.address = addressOf(exe::GuiWidget_FindChildByName(at<s32>(self, 20), &string, 1));
    string.destroy();
    MultiGameLobby* multiGameLobby_18CC{};
    if (s32(addressOf(exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8))) <= -1) {
        multiGameLobby_18CC = nullptr;
    }
    else {
        auto* selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8);
        multiGameLobby_18CC = g_E188A8->multiGameLobby_18CC[s32(addressOf(selectedIndex))].get();
    }
    Session* session{};
    s32 value2{};
    if ((!multiGameLobby_18CC || multiGameLobby_18CC->field_A == 0) && !exe::Game_IsStandardGameMode(self)) {
        auto* session2 = &g_E188A8->field_1EF0;
        exe::Session_RequestSlotAiEnable(session2, exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8), 1);
        session = &g_E188A8->field_1EF0;
        value2 = (u8(value) != 0) * 2 + 3;
        exe::Session_SetSlotAiSkillLevel(session, exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8), value2);
        return;
    }
    GuiListbox* guiListbox{};
    do {
        auto* selectedIndex2 = exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8);
        guiListbox = g_E188A8.get();
        const s32 value_2C = guiListbox->multiGameLobby_18CC[s32(addressOf(selectedIndex2))]->field_2C;
        if ((value_2C != 3 && value_2C != 1) || u8(arg1) == 0) {
            if (value_2C == 4) {
                if (u8(arg1) != 0) {
                    session = &guiListbox->field_1EF0;
                    value2 = 5;
                    exe::Session_SetSlotAiSkillLevel(session, exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8), value2);
                    return;
                }
                if (u8(value) != 0) {
                    session = &guiListbox->field_1EF0;
                    value2 = (exe::Game_IsStandardGameMode(self) ? -2 : 0) + 3;
                    exe::Session_SetSlotAiSkillLevel(session, exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8), value2);
                    return;
                }
            }
            else if (value_2C == 5 && u8(value) != 0) break;
            if (exe::Game_IsStandardGameMode(self)) {
                if ((g_F88A30 != 0 || (value_2C != 3 && value_2C != 1)) || u8(value) == 0) return;
                if (exe::Game_IsStandardGameMode(self)) {
                    session = &g_E188A8->field_1EF0;
                    value2 = 5;
                    exe::Session_SetSlotAiSkillLevel(session, exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8), value2);
                    return;
                }
            }
            auto* session3 = &g_E188A8->field_1EF0;
            exe::Session_RequestSlotAiEnable(session3, exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8), 0);
            return;
        }
    } while (false);
    session = &guiListbox->field_1EF0;
    value2 = 4;
    exe::Session_SetSlotAiSkillLevel(session, exe::GuiListbox_GetSelectedIndex(self->guiListbox_A8), value2);
}

// 5D98C0
void PromptResult_LeaveLobby(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) exe::MultiGameLobby_LeaveToMenu(g_E198B4->multiGameLobby_48);
}

// 5D98E0
void MultiGameLobby_RefreshMapAvailability(MultiGameLobby* self) {
    const bool isLocalMapAvailable = exe::MultiGameLobby_IsLocalMapAvailable();
    self->field_2DC = isLocalMapAvailable;
    exe::TacticalLibraryScreen_SetMapsAvailable(g_E198AC->tacticalLibraryScreen_70, isLocalMapAvailable);
    if (self->field_2DC == 0) {
        callVirtual(self->gui_24.get(), 34, {1, 0, 1.0f});
        return;
    }
    Ref<Object_18> local{};
    local.address = 0;
    Object_17 local2{};
    local2.field_0 = 0.0f;
    local2.field_4 = 0.0f;
    local2.field_8 = 1.0f;
    local2.field_C = 1.0f;
    exe::TacticalLibrary_CountAvailableMaps(g_E198AC->tacticalLibraryScreen_70, &local, &local2);
    auto* local3 = local.get();
    auto* gui_24 = self->gui_24.get();
    s32 value{};
    if (!local3) {
        value = 0;
    }
    else {
        exe::GUI_SetStateTextureAndUV(gui_24, 2, local3, &local2);
        gui_24 = self->gui_24.get();
        value = 2;
    }
    callVirtual(gui_24, 34, {value, 0, 1.0f});
    auto* local4 = local.get();
    if (local4 && call<s32>(imported(kImport_InterlockedDecrement), 0, {advance(local4, 4)}) == 0) callVirtual(local4, 0);
}

// 5D9A10
void MultiGameLobbyScreen_Exit(MultiGameLobbyScreen* self) {
    exe::GuiListbox_ClearRows(self->guiListbox_A8);
    exe::GuiListbox_ClearRows(self->guiListbox_94);
    exe::MenuPromptScreen_DismissSlot(exe::MenuPromptScreen_GetSingleton(0), 1);
    g_E19698->field_4 = 0;
    exe::MultiGameLobbyScreen_DeleteRowObjects(self);
    exe::GuiManager_ResetScreens(exe::GuiManager_GetOrCreate(0));
    auto* guiScroller = &self->field_30;
    exe::GuiScroller_SetScrollRange(guiScroller, 0);
    exe::GuiScroller_AttachContent(guiScroller, 0);
    self->field_AC = 0;
}

// 5D9C50
u64 MultiGameLobby_SelectedMapNumberMask(u32) {
    auto* result = exe::function_5D8650();
    auto* string3 = as<String>(&result->field_10);
    if (result->field_10 == 0) return 0ull;
    String string{};
    exe::NativeString_Assign(&string, s32(game::exe::var::rdata::rdata_CE7890));
    String string2{};
    exe::NativeString_Substring(string3, &string2, exe::NativeString_ReverseFindHeader(string3, &string, 0x7fffffff) + 1, 0x7fffffff);
    string.destroy();
    auto* characters = string2.characters.get();
    if (!characters) characters = pointer<char>(game::exe::var::data::emptyDigits);
    const u64 value = shiftLeft(1ull, u8(exe::function_BF83F1(characters) - 1));
    string2.destroy();
    return value;
}

// 5D9D60
void MultiGameLobby_OnLocalSlotChanged(MultiGameLobby* self) {
    const s32 multiGameLobby_18CC = g_E188A8->multiGameLobby_18CC[8].address;
    if (multiGameLobby_18CC >= 0 && multiGameLobby_18CC <= 7) {
        exe::MultiGameLobbyScreen_RefreshMapAvailabilityIcon(self);
        exe::MultiGameLobby_RefreshMapAvailability(self);
        exe::MultiGameLobby_ResetSlotsOnEnter();
    }
}

// 5D9D90
// to polish: 5 places without a name
GuiListbox* MultiGameLobbyScreen_OnListboxActivate(MultiGameLobbyScreen* self, u32, GuiListbox* guiListbox) {
    auto* guiListbox2 = g_E188A8.get();
    if (guiListbox2->field_2164 != 0) return guiListbox2;
    auto* multiGameLobby = as<MultiGameLobby>(advance(self, -8));
    if ((callVirtual<bool>(pointer<void>(at<s32>(self, 16)), 14) && multiGameLobby->field_228->field_85 != 0 && guiListbox != self->guiListbox_220.get()) || guiListbox == self->guiListbox_8C.get() || guiListbox != self->guiListbox_A0.get()) {
        return guiListbox;
    }
    auto* guiWidget_9C = self->guiWidget_9C.get();
    if (at<s32>(self, 20) != s32(addressOf(guiWidget_9C))) exe::MultiGameLobby_SetFocus(multiGameLobby, guiWidget_9C);
    auto* selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_A0);
    auto* guiListbox3 = g_E188A8.get();
    auto* multiGameLobby_18CC = guiListbox3->multiGameLobby_18CC[s32(addressOf(selectedIndex))].get();
    const s32 multiGameLobby_18CC2 = guiListbox3->multiGameLobby_18CC[8].address;
    MultiGameLobby* multiGameLobby_18CC3{};
    if (multiGameLobby_18CC2 >= 0 && multiGameLobby_18CC2 <= 7) {
        multiGameLobby_18CC3 = guiListbox3->multiGameLobby_18CC[multiGameLobby_18CC2].get();
    }
    else {
        multiGameLobby_18CC3 = nullptr;
    }
    if (multiGameLobby_18CC == multiGameLobby_18CC3 || g_E08958 != -1) {
        auto* singleton = exe::SoundRequestQueue_GetSingleton(guiListbox3);
        singleton->field_1C = 1;
        return singleton;
    }
    const s32 value_18C8 = guiListbox3->field_18C8;
    auto* selectedIndex2 = exe::GuiListbox_GetSelectedIndex(self->guiListbox_A0);
    if (multiGameLobby_18CC->field_9 != 0) {
        exe::Session_RequestSelectPlayer(&g_E188A8->field_1EF0, value_18C8, selectedIndex2);
        auto* onPlayerRowActivate = exe::MultiGameLobby_OnPlayerRowActivate(multiGameLobby);
        return onPlayerRowActivate;
    }
    auto* guiListbox4 = g_E188A8.get();
    if (!(guiListbox4->field_64C > table_E1959C[s32(addressOf(selectedIndex2))])) {
        auto* singleton2 = exe::SoundRequestQueue_GetSingleton(selectedIndex2);
        singleton2->field_1C = 1;
        return singleton2;
    }
    exe::Session_SwapSlotRequest(&guiListbox4->field_1EF0, value_18C8, selectedIndex2);
    g_E19598 = g_E188A8->field_64C + 3e+01f;
    return exe::MultiGameLobby_OnPlayerRowActivate(multiGameLobby);
}

// 5D9EF0
s32 MultiGameLobby_CloseGame(MultiGameLobby* self) {
    exe::Session_BroadcastGameClosed(&g_E188A8->field_1EF0, 0);
    if (!callVirtual<bool>(g_F8A2FC.get(), 96)) return exe::MultiGameLobby_LeaveToMenu(self);
    const s32 result = callVirtual<s32>(g_F8A2FC.get(), 92, {0});
    self->field_270 = 1;
    g_E08700 = 0;
    return result;
}

// 5D9F90
void MultiGameLobby_ApplyLocalMap() {
    if (!exe::MultiGameLobby_IsLocalMapAvailable()) return;
    auto* guiListbox = g_E188A8.get();
    const s32 value_28 = guiListbox->multiGameLobby_18CC[s32(guiListbox->multiGameLobby_18CC[8].address)]->field_28;
    auto* result = exe::function_5D8650();
    auto* tacticalLibraryScreen_70 = g_E198AC->tacticalLibraryScreen_70.get();
    tacticalLibraryScreen_70->field_9C.address = addressOf(result);
    tacticalLibraryScreen_70->field_A0 = value_28;
    tacticalLibraryScreen_70->field_A4 = 1;
    exe::MultiMenu_PushRequestInterfaceLogged(g_E198B4, 11);
}

// 5D9FE0
void PromptResult_CloseGame(PromptResult* self) {
    if (self == pointer<PromptResult>(0x1)) exe::MultiGameLobby_CloseGame(g_E198B4->multiGameLobby_48);
}

// ---- functions whose arguments come in registers

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_MultiGameLobby_SelectMapByName), "auto_network", "MultiGameLobby_SelectMapByName", GAME_MEMBER(MultiGameLobby_SelectMapByName)},
    {EXE_ROW(fn::network::BSP_MultiGameLobbyScreen_StepSelectedSlotAi), "auto_network", "MultiGameLobbyScreen_StepSelectedSlotAi", GAME_MEMBER(MultiGameLobbyScreen_StepSelectedSlotAi)},
    {EXE_ROW(fn::network::BSP_PromptResult_LeaveLobby), "auto_network", "PromptResult_LeaveLobby", GAME_MEMBER(PromptResult_LeaveLobby)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_RefreshMapAvailability), "auto_network", "MultiGameLobby_RefreshMapAvailability", GAME_MEMBER(MultiGameLobby_RefreshMapAvailability)},
    {EXE_ROW(fn::network::MultiGameLobbyScreen_Exit), "auto_network", "MultiGameLobbyScreen_Exit", GAME_MEMBER(MultiGameLobbyScreen_Exit)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_SelectedMapNumberMask), "auto_network", "MultiGameLobby_SelectedMapNumberMask", GAME_STDCALL(MultiGameLobby_SelectedMapNumberMask)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_OnLocalSlotChanged), "auto_network", "MultiGameLobby_OnLocalSlotChanged", GAME_MEMBER(MultiGameLobby_OnLocalSlotChanged)},
    {EXE_ROW(fn::network::MultiGameLobbyScreen_OnListboxActivate), "auto_network", "MultiGameLobbyScreen_OnListboxActivate", GAME_MEMBER(MultiGameLobbyScreen_OnListboxActivate)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_CloseGame), "auto_network", "MultiGameLobby_CloseGame", GAME_MEMBER(MultiGameLobby_CloseGame)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_ApplyLocalMap), "auto_network", "MultiGameLobby_ApplyLocalMap", GAME_STDCALL(MultiGameLobby_ApplyLocalMap)},
    {EXE_ROW(fn::other::BSP_PromptResult_CloseGame), "auto_network", "PromptResult_CloseGame", GAME_MEMBER(PromptResult_CloseGame)},
};
extern "C" const x32::Fn k3a_005D92B0 = GAME_MEMBER(MultiGameLobby_SelectMapByName); extern "C" void k3_005D92B0(x32::Cpu& c) { k3a_005D92B0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D9660 = GAME_MEMBER(MultiGameLobbyScreen_StepSelectedSlotAi); extern "C" void k3_005D9660(x32::Cpu& c) { k3a_005D9660(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D98E0 = GAME_MEMBER(MultiGameLobby_RefreshMapAvailability); extern "C" void k3_005D98E0(x32::Cpu& c) { k3a_005D98E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D9C50 = GAME_STDCALL(MultiGameLobby_SelectedMapNumberMask); extern "C" void k3_005D9C50(x32::Cpu& c) { k3a_005D9C50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D9D60 = GAME_MEMBER(MultiGameLobby_OnLocalSlotChanged); extern "C" void k3_005D9D60(x32::Cpu& c) { k3a_005D9D60(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D9EF0 = GAME_MEMBER(MultiGameLobby_CloseGame); extern "C" void k3_005D9EF0(x32::Cpu& c) { k3a_005D9EF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D9F90 = GAME_STDCALL(MultiGameLobby_ApplyLocalMap); extern "C" void k3_005D9F90(x32::Cpu& c) { k3a_005D9F90(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
