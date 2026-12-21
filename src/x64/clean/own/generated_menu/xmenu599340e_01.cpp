// xmenu599340e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xmenu599340e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu599340e {
namespace {
// 599340
void MainMenuScreen_ReturnToSelectedMissionList(MainMenuScreen* self) {
    if (g_E08874.get() == pointer<Object_5>(0x9)) {
        if (self->field_565 == 0) {
            if (exe::MissionRecord_SideIndex(exe::MainMenu_GetSelectedMission()) != 0) {
                exe::MainMenuScreen_BuildMissionListPage(self, 4);
                return;
            }
            exe::MainMenuScreen_BuildMissionListPage(self, 5);
            return;
        }
        if (exe::MissionRecord_SideIndex(exe::MainMenu_GetSelectedMission()) != 0) {
            exe::MainMenuScreen_BuildMissionListPage(self, 6);
            return;
        }
        exe::MainMenuScreen_BuildMissionListPage(self, 7);
    }
}

// 5993A0
// to polish: 32 places without a name, block left with break, long
Object_5* MainMenuWidgetListener_Current04(MainMenuScreen* self, Object_7* object) {
    if (g_E08874.address == 3) return exe::MainMenu_BuildTopLevelPage(advance(self, -64), 1);
    callVirtual(object, 19, {1.0f});
    if (callVirtual<s32>(object, 23) != 3) {
        auto* object_5 = g_E08874.get();
        if (s32(addressOf(object_5)) < 4) return object_5;
        do {
            GuiScroller* guiScroller{};
            if (s32(addressOf(object_5)) <= 8) {
                auto* selectedData = exe::GuiListbox_GetSelectedData(self->guiListbox_178);
                if (object == self->field_17C.get()) {
                    if (self->field_185 != 0) {
                        if (!selectedData) break;
                        exe::GuiListbox_SelectIndex(self->guiListbox_178, advance(selectedData, -1));
                        callVirtual(self->guiListbox_178.get(), 32 /* RefreshSelection */, {1});
                        break;
                    }
                }
                else {
                    if (object != self->field_180.get()) {
                        if (object == self->field_18C.get()) {
                            exe::GuiScroller_SetAutoScroll(&self->field_194, 2, s32(floatBits(0.004f)), 1);
                            break;
                        }
                        if (object == self->field_188.get()) {
                            exe::GuiScroller_SetAutoScroll(&self->field_194, 1, s32(floatBits(0.004f)), 1);
                            break;
                        }
                        if (object != self->field_1F4.get()) break;
                        guiScroller = &self->field_194;
                        exe::GuiScroller_BeginThumbDrag(guiScroller);
                        break;
                    }
                    if (self->centre != 0) {
                        auto* guiListbox_178 = self->guiListbox_178.get();
                        if (s32(addressOf(selectedData)) >= guiListbox_178->rowCount - 1) break;
                        auto* object2 = advance(selectedData, 1);
                        auto* inst = exe::STL_inst(guiListbox_178, object2);
                        if (inst->field_77 != 0) break;
                        exe::GuiListbox_SelectIndex(self->guiListbox_178, object2);
                        callVirtual(self->guiListbox_178.get(), 32 /* RefreshSelection */, {1});
                        break;
                    }
                }
                return selectedData;
            }
            if (object_5 != pointer<Object_5>(0x9)) return object_5;
            if (object == self->field_30C.get()) {
                exe::GuiScroller_SetAutoScroll(&self->field_314, 2, s32(floatBits(0.004f)), 1);
            }
            else if (object == self->field_308.get()) {
                exe::GuiScroller_SetAutoScroll(&self->field_314, 1, s32(floatBits(0.004f)), 1);
            }
            else if (object == self->field_374.get()) {
                guiScroller = &self->field_314;
                exe::GuiScroller_BeginThumbDrag(guiScroller);
            }
        } while (false);
        if (callVirtual<s32>(object, 23) == 6) return callVirtual<Object_5*>(object, 34, {2, 0, 1.0f});
        auto* result = callVirtual<Object_5*>(object, 23);
        if (result != pointer<Object_5>(0x12)) return result;
        auto* result2 = callVirtual<Object_5*>(object, 33, {2});
        return result2;
    }
    auto* child_F0 = object->field_F0.get();
    if (!child_F0) child_F0 = pointer<Object_5>(game::exe::var::data::data_E19508);
    String string10{};
    if (at<u8>(child_F0, 0) == 162) {
        auto* object3 = advance(g_E08874.get(), -1);
        struct { String part; u8 rest[4]; } string_{};
        String& string = string_.part;
        String string2{};
        String string3{};
        String string4{};
        String string5{};
        String string6{};
        String string7{};
        String string8{};
        String string9{};
        struct { Object_10 part; u8 rest[4]; } local2_{};
        Object_10& local2 = local2_.part;
        switch (s32(addressOf(object3))) {
        case 0: {
            return exe::MainMenu_ActivateTopLevelItem(advance(self, -64), object);
        }
        case 1: case 10: {
            auto* guiListbox_1782 = self->guiListbox_178.get();
            s32* p = pointer<s32>(at<s32>(self, -56) + 4);
            const s32 inst2 = exe::STL_inst_425E50(guiListbox_1782);
            return call<Object_5*>(u32(*p), advance(self, -56), {inst2, guiListbox_1782});
        }
        case 3: case 4: case 5: case 6: {
            auto* selectedData2 = exe::GuiListbox_GetSelectedData(self->guiListbox_178);
            g_E194DC.address = addressOf(selectedData2);
            g_E08878.address = addressOf(selectedData2);
            auto* object_52 = g_E08874.get();
            const bool yes = object_52 == pointer<Object_5>(0x5) || object_52 == pointer<Object_5>(0x7);
            self->field_524 = yes;
            auto* mainMenu = as<MainMenu>(advance(self, -64));
            const s32 value = addressOf(advance(g_E188A8.get(), 1616));
            if (!exe::function_7F8D60(value, exe::MainMenu_GetSelectedMission())) {
                self->field_1C = 0;
                return exe::MainMenu_BuildMissionDetailPage(mainMenu);
            }
            auto* profileCheckpointMap = as<ProfileCheckpointMap>(advance(g_E188A8.get(), 1616));
            exe::ProfileCheckpointMap_GetCopy(profileCheckpointMap, &local2, exe::MainMenu_GetSelectedMission());
            auto* playerProfile = as<PlayerProfile>(advance(g_E188A8.get(), 1616));
            String* string11{};
            if (!exe::PlayerProfile_CheckpointVehicleClassValid(playerProfile, exe::MainMenu_GetSelectedMission())) {
                exe::NativeString_Assign(&string6, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string4, kText_globals_continue_without_checkpoint);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* concat = exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string10, kText_globals_checkpoint_unit_notavailable, (addressOf(playerProfile) & 0xFFFFFF00u) | 0xCu, &local2.field_C), &string9, &string4);
                auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton, 5, concat, 1, kFunction_MainMenu_OnMissionDetailPromptResult, 0, &string6, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                exe::NativeString_DestroyStorage(&string9);
                exe::NativeString_DestroyStorage(&string10);
                exe::NativeString_DestroyStorage(&string4);
                string11 = &string6;
            }
            else {
                if (exe::MainMenu_IsVehicleClassUnlocked(self->field_524 == 0, local2.field_8)) {
                    exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string2, kText_globals_checkpoint_available);
                    at<s32>(&string, 8) = 1;
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton2 = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton2, 5, &string2, 1, kFunction_MainMenu_OnPlayMissionPromptResultThunk, 0, &string3, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                    exe::NativeString_DestroyStorage(&string2);
                    exe::NativeString_DestroyStorage(&string3);
                    exe::FrontEndPrompt_FocusFirstNavigation(exe::MenuPromptScreen_GetSingleton(0));
                    return exe::NativeStringAt0C_DestroyStorage(&local2);
                }
                exe::NativeString_Assign(&string5, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string4, kText_globals_continue_without_checkpoint);
                at<s32>(&string, 8) = 1;
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* concat2 = exe::NativeString_Concat(exe::NativeString_ConstructPrefixedHeader(&string8, kText_globals_checkpoint_unit_locked, (addressOf(playerProfile) & 0xFFFFFF00u) | 4, &local2.field_C), &string7, &string4);
                auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton3, 5, concat2, 1, kFunction_MainMenu_OnMissionDetailPromptResult, 0, &string5, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                exe::NativeString_DestroyStorage(&string7);
                exe::NativeString_DestroyStorage(&string8);
                exe::NativeString_DestroyStorage(&string4);
                string11 = &string5;
            }
            exe::NativeString_DestroyStorage(string11);
            exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
            return exe::NativeStringAt0C_DestroyStorage(&local2);
        }
        case 7: {
            return exe::MainMenu_PlaySelectedMission(advance(self, -64), object);
        }
        case 8: {
            return exe::MainMenu_BuildObjectiveRows(advance(self, -64));
        }
        case 11: {
            return exe::MainMenu_OpenTacticalLibraryWithSelection();
        }
        default: {
            return object3;
        }
        }
    }
    else {
        auto* child_F02 = object->field_F0.get();
        if (!child_F02) child_F02 = pointer<Object_5>(game::exe::var::data::data_E19508);
        if (at<u8>(child_F02, 0) != 163) {
            auto* child_F03 = object->field_F0.get();
            if (!child_F03) child_F03 = pointer<Object_5>(game::exe::var::data::data_E19508);
            if (at<u8>(child_F03, 0) == 180) {
                auto* object4 = advance(g_E08874.get(), -4);
                if (object4 <= pointer<Object_5>(0x4)) {
                    self->field_15C = -0.2f;
                    self->field_160 = 1;
                }
                return object4;
            }
            auto* child_F04 = object->field_F0.get();
            if (!child_F04) child_F04 = pointer<Object_5>(game::exe::var::data::data_E19508);
            if (at<u8>(child_F04, 0) == 182) {
                auto* object5 = advance(g_E08874.get(), -4);
                if (object5 <= pointer<Object_5>(0x4)) {
                    self->field_15C = 0.2f;
                    self->field_160 = 1;
                }
                return object5;
            }
            auto* child_F05 = object->field_F0.get();
            if (!child_F05) child_F05 = pointer<Object_5>(game::exe::var::data::data_E19508);
            Object_9 local{};
            if (at<u8>(child_F05, 0) == 167) {
                if (g_E08874.get() == pointer<Object_5>(0xC)) {
                    auto* selectedMission = exe::MainMenu_GetSelectedMission();
                    auto* child_70 = g_E198AC->field_70.get();
                    child_70->missionRecord_9C.address = addressOf(selectedMission);
                    child_70->field_A0 = 2;
                    child_70->field_A4 = 0;
                    return exe::MainMenu_OpenTacticalLibrary();
                }
            }
            else if (g_E08874.get() == pointer<Object_5>(0xC)) {
                Object_5* selectedIndex{};
                Object_5* child_D8{};
                do {
                    if (self->field_248 == 0u) {
                        if (self->field_260 == 0u) break;
                    }
                    else {
                        local.field_4.address = (*self->field_244.get()).address;
                        local.field_0.address = addressOf(&self->field_240);
                        u32 value2 = 0u;
                        bool leave = false;
                        do {
                            auto* result3 = exe::function_582130(&local);
                            if ((*result3).get() == object) {
                                leave = true;
                                break;
                            }
                            child_F05 = exe::function_582160(&local, &string10, 0);
                            ++value2;
                        } while (value2 < self->field_248);
                        if (leave) {
                            child_D8 = object->field_D8.get();
                            selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_178);
                            if (selectedIndex == child_D8) return selectedIndex;
                            return exe::GuiListbox_SelectIndex(self->guiListbox_178, object->field_D8);
                        }
                        if (self->field_260 == 0u) break;
                    }
                    local.field_4.address = (*self->lowerText.get()).address;
                    local.field_0.address = addressOf(&self->middleText);
                    u32 value3 = 0u;
                    bool leave2{};
                    for (;;) {
                        auto* result4 = exe::function_582130(&local);
                        leave2 = false;
                        if ((*result4).get() == object) break;
                        child_F05 = exe::function_582160(&local, &string10, 0);
                        ++value3;
                        if (value3 >= self->field_260) {
                            leave2 = true;
                            break;
                        }
                    }
                    if (!leave2) {
                        child_D8 = object->field_D8.get();
                        selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_178);
                        if (selectedIndex == child_D8) return selectedIndex;
                        return exe::GuiListbox_SelectIndex(self->guiListbox_178, object->field_D8);
                    }
                } while (false);
                if (self->field_26C != 0u) {
                    void* child_0 = &self->field_264;
                    local.field_4.address = (*self->field_268.get()).address;
                    local.field_0.address = addressOf(child_0);
                    u32 value4 = 0u;
                    while (local.field_4->field_8.get() != object) {
                        auto* result5 = exe::function_582160(&local, &string10, 0);
                        ++value4;
                        if (value4 >= self->field_26C) return result5;
                        child_0 = local.field_0.get();
                    }
                    child_D8 = object->field_D8.get();
                    selectedIndex = exe::GuiListbox_GetSelectedIndex(self->guiListbox_178);
                    if (selectedIndex == child_D8) return selectedIndex;
                    return exe::GuiListbox_SelectIndex(self->guiListbox_178, object->field_D8);
                }
            }
            return child_F05;
        }
        auto* object6 = advance(g_E08874.get(), -2);
        switch (s32(addressOf(object6))) {
        case 0: case 9: {
            return exe::MainMenu_BuildTopLevelPage(advance(self, -64), 0);
        }
        case 2: case 3: case 4: case 5: case 6: {
            exe::GuiWidget_SetResolvedPosition(self->guiWidget_2E8, &self->field_E4);
            return exe::MainMenu_BuildSinglePlayerPage(advance(self, -64));
        }
        case 7: {
            return exe::MainMenuScreen_ReturnToSelectedMissionList(advance(self, -64));
        }
        case 10: {
            return exe::MainMenu_BuildMissionDetailPage(advance(self, -64));
        }
        default: {
            return object6;
        }
        }
    }
}

// 599DB0
// to polish: 14 places without a name, block left with break, long
void MainMenuScreen_Update(MainMenuScreen* self, float x1) {
    if (g_E08874.address == 3) exe::MainMenu_BuildTopLevelPage(self, 1);
    if (self->field_10 != 0) exe::TextOwner_DispatchQueuedEvents(&self->textVtable, x1);
    struct { String part; u8 rest[4]; } string_{};
    String& string = string_.part;
    String string2{};
    String string3{};
    float local{};
    if (g_E0887C != 0) {
        auto* object_25 = g_F8A304.get();
        if (object_25) {
            const s32 value_8 = object_25->field_8;
            if (value_8 <= 0) {
                g_E0887C = 0;
            }
            else {
                Object_26* object = pointer<Object_26>(object_25->field_4 + 18);
                s32 value = 0;
                bool leave = false;
                do {
                    if (object->field_0 != 0) {
                        leave = true;
                        break;
                    }
                    ++value;
                    object = advance(object, 24);
                } while (value < value_8);
                if (!leave) {
                    g_E0887C = 0;
                }
                else {
                    exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                    exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_dlcdamaged);
                    at<s32>(&string, 8) = 1;
                    local = floatOf(addressOf(&string));
                    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                    auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
                    exe::MenuPromptScreen_Raise(singleton, 2, &string3, 2, 0, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                    string3.destroy();
                    auto* characters = string2.characters.get();
                    if (!characters) {
                        g_E0887C = 0;
                    }
                    else {
                        const s32 value2 = string2.length + 1;
                        auto* singleton2 = exe::SizedStoragePool_GetSingleton(characters);
                        exe::SizedStoragePool_ReturnBlock(singleton2, singleton2, characters, value2, 1);
                        g_E0887C = 0;
                    }
                }
            }
        }
    }
    auto* xenonSystemManager = g_F8ABE8.get();
    if (xenonSystemManager->field_30 != 0) {
        if (g_F8A304) {
            auto* singleton3 = exe::MenuPromptScreen_GetSingleton(0);
            if (singleton3->field_5 == 0 && exe::XenonSystemManager_HasSelectedUser(xenonSystemManager) && exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 2 && (exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 2 || exe::XenonSystemManager_GetSelectedSignInState(xenonSystemManager) == 1) && callVirtual<bool>(g_F8A304.get(), 6)) {
                callVirtual(g_F8A304.get(), 9);
                exe::NativeString_Assign(&string2, s32(game::exe::var::strings::empty));
                exe::NativeString_Assign(&string3, kText_FE_xbox_xsm_dlcdownloaded);
                at<s32>(&string, 8) = 1;
                local = floatOf(addressOf(&string));
                exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
                auto* singleton4 = exe::MenuPromptScreen_GetSingleton(0);
                exe::MenuPromptScreen_Raise(singleton4, 2, &string3, 2, 0, 0, &string2, 0, 0, string.length, string.characters, at<s32>(&string, 8));
                exe::NativeString_DestroyStorage(&string3);
                exe::NativeString_DestroyStorage(&string2);
            }
        }
        g_F8ABE8->field_30 = 0;
    }
    struct { StringBuilder part; u8 rest[16]; } stringBuilder_{};
    StringBuilder& stringBuilder = stringBuilder_.part;
    Object_22 local2{};
    Object_5* object_5{};
    do {
        auto* object_28 = g_F8A2FC.get();
        if (!object_28) {
            object_5 = g_E08874.get();
            if (object_5 == pointer<Object_5>(0xA)) {
                local2.field_50 = 15u;
                local2.field_4C = 0;
                local2.field_3C = 0;
                local2.field_18 = 7u;
                local2.field_14 = 0;
                local2.field_4.field_0 = 0;
                local2.field_34 = 15u;
                local2.field_30 = 0;
                local2.field_20 = 0;
                exe::CharacterString_AssignCounted(&local2.field_1C, kText_x, 3);
                if (callVirtual<bool>(g_F8A2FC.get(), 17)) {
                    callVirtual(g_F8A2FC.get(), 82, {&self->field_520, &local2});
                    auto* construct = exe::StringBuilder_Construct(&stringBuilder);
                    Object_23* object2 = pointer<Object_23>(at<s32>(&local2.field_4, 0));
                    if (local2.field_18 < 8u) object2 = &local2.field_4;
                    auto* appendCString = exe::StringBuilder_AppendCString(exe::StringBuilder_AppendPointer(exe::StringBuilder_AppendCString(construct, 0, kText_Title), object2), 0, s32(game::exe::var::rdata::rdata_CE4390));
                    s32 value_4 = appendCString->field_4;
                    if (value_4 == 0) value_4 = game::exe::var::data::data_E19504;
                    exe::CharacterString_AssignCounted(&local2.field_1C, value_4, s32(std::strlen(as<char>(pointer<void>(value_4)))));
                    exe::StringBuilder_Destroy(&stringBuilder);
                }
                if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
                    callVirtual(g_F8A2FC.get(), 28, {&self->field_504, &self->field_520, 1});
                    exe::MainMenu_FinishAsyncTextRequest(self, 1);
                }
                if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) {
                    object_5 = g_E08874.get();
                }
                else {
                    exe::Game_RequestState(g_E188A8, 6);
                    exe::Game_RequestState(g_E188A8, 7);
                    g_E08874.address = addressOf(pointer<Object_5>(0x1));
                    object_5 = pointer<Object_5>(0x1);
                }
                if (local2.field_34 >= 16u) {
                    exe::free(at<s32>(&local2, 32));
                    object_5 = g_E08874.get();
                }
                local2.field_34 = 15u;
                local2.field_30 = 0;
                local2.field_20 = 0;
                if (local2.field_18 >= 8u) {
                    exe::free(at<s32>(&local2.field_4, 0));
                    object_5 = g_E08874.get();
                }
                local2.field_18 = 7u;
                local2.field_14 = 0;
                local2.field_4.field_0 = 0;
                if (local2.field_50 >= 16u) {
                    exe::free(at<s32>(&local2, 60));
                    object_5 = g_E08874.get();
                }
            }
        }
        else if (self->field_500 == 0) {
            object_5 = g_E08874.get();
        }
        else {
            if (!callVirtual<bool>(object_28, 17)) {
                auto* result = callVirtual<Object_29*>(g_F8A2FC.get(), 15);
                if (result->field_34 == 4) {
                    object_5 = g_E08874.get();
                    break;
                }
                auto* result2 = callVirtual<Object_30*>(g_F8A2FC.get(), 15);
                if (result2->field_34 != 2) {
                    object_5 = g_E08874.get();
                    break;
                }
            }
            self->field_500 = 0;
            object_5 = g_E08874.get();
        }
    } while (false);
    s32 value3{};
    if (object_5 == pointer<Object_5>(0x1)) {
        value3 = 1;
        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
        return;
    }
    if (object_5 != pointer<Object_5>(0x4) && object_5 != pointer<Object_5>(0x5) && object_5 != pointer<Object_5>(0x8) && object_5 != pointer<Object_5>(0x6) && object_5 != pointer<Object_5>(0x7)) {
        if (object_5 == pointer<Object_5>(0xB)) {
            if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) exe::MainMenu_BuildTopLevelPage(self, 0);
        }
        else if (object_5 != pointer<Object_5>(0x2)) {
            if (object_5 == pointer<Object_5>(0x9)) {
                self->field_110 = self->field_314.field_0;
                Object_32* object3{};
                if (self->field_565 == 0) {
                    if (self->field_564 == 0) {
                        object3 = nullptr;
                    }
                    else {
                        self->field_110 = self->field_310;
                        object3 = pointer<Object_32>(0x1);
                    }
                }
                else if (self->field_564 == 0) {
                    self->field_110 = self->field_31C;
                    object3 = pointer<Object_32>(0x3);
                }
                else {
                    object3 = as<Object_32>(advance(object_5, -5));
                    self->field_110 = self->field_318;
                }
                local = 0.1f;
                auto* math = &self->field_1A8;
                string3.length = bitsOf(-0.21f);
                math->field_0 = exe::Math_Lerp(math, &string3, &local);
                exe::MainMenuScreen_UpdateMapPointGeometry(self, x1, self->field_110, s32(floatBits(0.2f)), object3, &self->field_1A4, 0);
                if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
                    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) exe::MainMenu_BuildObjectiveRows(self);
                    exe::GuiScroller_Update(&self->field_354, 1);
                    value3 = 4;
                    exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
                }
                else {
                    exe::MainMenuScreen_ReturnToSelectedMissionList(self);
                    exe::GuiScroller_Update(&self->field_354, 1);
                    value3 = 4;
                    exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
                }
            }
            else if (object_5 == pointer<Object_5>(0xC)) {
                if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
                    if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 74)) {
                        if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 80)) {
                            auto* selectedMission = exe::MainMenu_GetSelectedMission();
                            auto* child_70 = g_E198AC->field_70.get();
                            child_70->missionRecord_9C.address = addressOf(selectedMission);
                            child_70->field_A0 = 2;
                            child_70->field_A4 = 0;
                            exe::MainMenu_OpenTacticalLibrary();
                        }
                        value3 = 5;
                        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
                    }
                    else {
                        exe::MainMenu_OpenTacticalLibraryWithSelection();
                        value3 = 5;
                        exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
                    }
                }
                else {
                    exe::MainMenu_BuildMissionDetailPage(self);
                    value3 = 5;
                    exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
                }
            }
        }
        else if (!exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
            value3 = 1;
            exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
        }
        else {
            exe::MainMenu_BuildTopLevelPage(self, 0);
            value3 = 1;
            exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
        }
        return;
    }
    Object_32* object4{};
    do {
        self->field_110 = self->field_314.field_0;
        auto* object_52 = g_E08874.get();
        s32 value_310{};
        if (object_52 == pointer<Object_5>(0x5)) {
            value_310 = self->field_310;
            object4 = as<Object_32>(advance(object_52, -4));
        }
        else {
            if (object_52 == pointer<Object_5>(0x8)) {
                object4 = as<Object_32>(advance(object_52, -6));
                self->field_110 = self->field_320;
                break;
            }
            if (object_52 == pointer<Object_5>(0x6)) {
                object4 = as<Object_32>(advance(object_52, -3));
                self->field_110 = self->field_31C;
                break;
            }
            if (object_52 != pointer<Object_5>(0x7)) {
                object4 = nullptr;
                break;
            }
            value_310 = self->field_318;
            object4 = as<Object_32>(advance(object_52, -3));
        }
        self->field_110 = value_310;
    } while (false);
    auto* singleton5 = exe::InputManager_GetSingleton(0);
    local = singleton5->field_4->field_3654;
    auto* singleton6 = exe::InputManager_GetSingleton(0);
    const s32 value_56C = self->field_56C;
    string3.length = bitsOf(singleton6->field_4->field_3684);
    if (value_56C == 0) {
        auto* object_35 = g_F8BBF4.get();
        auto* child_4 = object_35->field_90.field_4.get();
        auto* object5 = &object_35->field_90;
        if (child_4 && object5->field_8 - s32(addressOf(child_4)) >> 2 != 0) {
            checked::checkIndex<4>(object5, 0);
            auto* object6 = (*object5->field_4.get()).get();
            if (object6) {
                string2.length = bitsOf(callVirtualFloat(object6, 9, {10}));
                const float length2 = floatOf(string2.length);
                if (0.0f > length2) {
                    local = std::fabs(length2);
                    local = local;
                }
                else {
                    const float length3 = floatOf(string2.length);
                    if (length3 > 0.0f) string3.length = bitsOf(length3);
                }
            }
        }
    }
    local = floatOf(string3.length) - local;
    float local3 = local;
    if (local3 != 0.0f) self->field_1A0 = 1;
    const s32 value_1A0 = self->field_1A0;
    local = self->field_1A8.field_0;
    const float local4 = local;
    self->field_1A8.field_0 = local4 + (0.0f - local4) * 0.1f;
    s32 value4{};
    s32 value_110{};
    void* p{};
    if (value_1A0 == 0) {
        const float x = !(self->zoom > 1.0f) ? 0.0f : -0.2f;
        p = &self->field_1A4;
        value_110 = self->field_110;
        local = x;
        local3 = local;
        value4 = 0;
    }
    else {
        value_110 = self->field_110;
        p = &self->field_1A4;
        value4 = 1;
    }
    exe::MainMenuScreen_UpdateMapPointGeometry(self, x1, value_110, local3, object4, p, value4);
    if (exe::FrontEnd_ActionEdgeOrRepeat(g_E188A8, 75)) {
        exe::GuiWidget_SetResolvedPosition(self->map, &self->mapPosition);
        exe::MainMenu_BuildSinglePlayerPage(self);
    }
    exe::GuiScroller_Update(&self->field_1D4, self->field_56C);
    value3 = 3;
    exe::AutoTest_Step(exe::ProfileHintsOwner_GetSingleton(0), value3);
}

// 59A840
float HudMap_WorldToMapX(HudMap* self, float x) {
    const float x2 = (x - self->field_54C) / self->field_30 + g_E08890;
    return x2;
}

// 59A860
float HudMap_WorldToMapY(HudMap* self, float y) {
    const float x = (self->field_550 - y) / self->field_34 + g_E08894;
    return x;
}

// 59A910
s32 HudMap_ClassifyOffscreenEdge(HudMap* self, Object_39* object) {
    const float x_0 = object->field_0;
    u32 local[3]{};
    auto* result = callVirtual<float*>(self->field_4.get(), 49, {local});
    auto* child_4 = self->field_4.get();
    const float x_4 = object->field_4;
    if (!(x_0 > *result)) {
        auto* result2 = callVirtual<Object_41*>(child_4, 49, {local});
        if (result2->field_8 > x_4) return 1;
        return 3;
    }
    auto* result3 = callVirtual<Object_42*>(child_4, 49, {local});
    if (!(result3->field_8 > x_4)) return 2;
    return 0;
}

// 59A9B0
void HudMapIcon_SetColor(HudMapIcon* self, Object_44* rgba) {
    auto* diffuseColor = exe::Material_GetDiffuseColor(self->material_134, 0);
    diffuseColor->field_0 = rgba->field_0;
    diffuseColor->field_4 = rgba->field_4;
    diffuseColor->field_8 = rgba->field_8;
    diffuseColor->field_C = rgba->field_C;
    auto* material_138 = self->material_138.get();
    if (!material_138) return;
    auto* diffuseColor2 = exe::Material_GetDiffuseColor(material_138, 0);
    diffuseColor2->field_0 = rgba->field_0;
    diffuseColor2->field_4 = rgba->field_4;
    diffuseColor2->field_8 = rgba->field_8;
    diffuseColor2->field_C = rgba->field_C;
}

// 59D150
// to polish: block left with break
void HudMapIcon_QueryUnitStatusFlags(HudMapIcon* self, u8* first, u8* second, u8* third, u8* fourth) {
    *fourth = 0;
    *third = 0;
    *second = 0;
    *first = 0;
    if (!callVirtual<bool>(self->field_4.get(), 23, {8})) {
        *fourth = self->field_4->field_9E5;
    }
    else {
        *fourth = self->field_4->field_122C == 2;
    }
    do {
        auto* child_48 = self->field_4->field_48.get();
        if (!child_48) {
            if (!(exe::function_939F80(&self->field_4->field_A20) > 0.9f)) break;
        }
        else {
            bool leave = false;
            do {
                if (callVirtual<bool>(child_48, 23, {32}) && child_48->field_5D != 0) {
                    leave = true;
                    break;
                }
                child_48 = child_48->field_44.get();
            } while (child_48);
            if (!leave) {
                if (!(exe::function_939F80(&self->field_4->field_A20) > 0.9f)) break;
            }
            else {
                *third = 1;
                if (!(exe::function_939F80(&self->field_4->field_A20) > 0.9f)) break;
            }
        }
        *first = 1;
    } while (false);
    if (exe::function_939F70(&self->field_4->field_A20) > 0.9f) *second = 1;
}

// 59D2A0
// to polish: 4 places without a name
void HudMapIcon_RefreshSideTexture(HudMapIcon* self) {
    if (self->field_C != 0) {
        auto* frontEnd = g_E188A8.get();
        auto* child_4 = self->field_4.get();
        Recon* recon = pointer<Recon>(at<s32>(pointer<u8>(at<s32>(frontEnd, frontEnd->field_18EC * 4 + 6348)), 40));
        s32 value_54 = child_4->field_54;
        if (exe::Recon_RelationIfIdentified(recon, child_4) == 3) value_54 = 2;
        exe::Material_SetTextureSlot(self->material_134, 0, self->field_14.get()[value_54]);
        auto* material_138 = self->material_138.get();
        if (material_138) exe::Material_SetTextureSlot(material_138, 0, self->field_14.get()[value_54]);
    }
}

// 59D350
void HudMapLabel_CenterOnWidget(HudMapLabel* self) {
    auto* textContext_124 = self->textContext_124.get();
    const float x = textContext_124->field_114 / 9.6e+02f;
    const float normalizedTextHeight = exe::TextContext_GetNormalizedTextHeight(textContext_124);
    auto* size = exe::GuiWidget_GetSize(self->guiWidget_120);
    const float x2 = (size->field_0 - x) * 0.5f;
    auto* size2 = exe::GuiWidget_GetSize(self->guiWidget_120);
    const float x3 = (size2->field_4 - normalizedTextHeight) * 0.5f;
    u32 local[3]{};
    auto* resolvedPosition = exe::GuiWidget_GetResolvedPosition(self->guiWidget_120, local);
    auto* textContext_1242 = self->textContext_124.get();
    const float x4 = resolvedPosition->y + x3;
    const float x5 = resolvedPosition->z - 1e+01f;
    Vec3 place{};
    place.x = resolvedPosition->x + x2;
    place.y = x4;
    place.z = x5;
    exe::GuiWidget_SetResolvedPosition(textContext_1242, &place);
}

// 59D410
bool HudMap_IsPointInsideMapArea(Object_53* point) {
    const float x_0 = point->field_0;
    bool yes{};
    if (g_109CF04->field_D == 0) {
        if (!(x_0 > 0.060416667411724724)) return false;
        yes = !(0.9395833214124044 > x_0);
    }
    else {
        if (!(x_0 > -0.10000001f)) return false;
        yes = !(1.1f > x_0);
    }
    if (!yes) {
        const float x_4 = point->field_4;
        if (x_4 > 0.05f && 0.95f > x_4) return true;
    }
    return false;
}

// 59D4A0
// to polish: block left with break
void HudMapIcon_PlaceWidget(HudMapIcon* self, Object_55* object) {
    const float x = object->field_28 == 0 ? -12.0f : -2.0f;
    Vec3 place{};
    struct { Object_56 part; u8 rest[8]; } local_{};
    Object_56& local = local_.part;
    float x_4{};
    float x_0{};
    do {
        checked::checkIndex<4>(advance(object, 232), 0);
        auto* size = exe::GuiWidget_GetSize(*object->field_EC.get());
        x_0 = size->field_0;
        const s32 value_11C = object->field_11C;
        x_4 = size->field_4;
        float x_42{};
        if (value_11C == 0) {
            const float x2 = (self->field_554 - self->field_54C) / self->field_30 + g_E08890;
            local.field_0 = x2;
            const float x3 = (self->field_550 - self->field_558) / self->field_34 + g_E08894;
            local.field_4 = x3;
            place.x = local.field_0;
            x_42 = local.field_4;
        }
        else {
            if (value_11C != 1) break;
            auto* result = callVirtual<Object_57*>(object->field_4.get(), 49, {&local});
            x_42 = (self->field_550 - result->field_8) / self->field_34 + g_E08894;
            auto* result2 = callVirtual<float*>(object->field_4.get(), 49, {&local.field_C});
            const float x4 = (*result2 - self->field_54C) / self->field_30 + g_E08890;
            place.x = x4;
        }
        place.y = x_42;
        place.z = x;
    } while (false);
    const s32 value_120 = object->field_120;
    float x5{};
    float x6{};
    switch (value_120) {
    case 0: {
        place.x += 0.02f;
        x6 = place.y + 0.03f;
        place.y = x6;
        place.z += 0.0f;
        checked::checkIndex<4>(advance(object, 232), 0);
        exe::GuiWidget_SetResolvedPosition(*object->field_EC.get(), &place);
        return;
    }
    case 1: {
        local.field_0 = -(x_0 + 0.02f);
        place.x = local.field_0 + place.x;
        x6 = place.y + 0.03f;
        place.y = x6;
        place.z += 0.0f;
        checked::checkIndex<4>(advance(object, 232), 0);
        exe::GuiWidget_SetResolvedPosition(*object->field_EC.get(), &place);
        return;
    }
    case 2: {
        local.field_4 = -(x_4 + 0.03f);
        x5 = place.x + 0.02f;
        break;
    }
    case 3: {
        local.field_0 = -(x_0 + 0.02f);
        local.field_4 = -(x_4 + 0.03f);
        x5 = local.field_0 + place.x;
        break;
    }
    default: {
        checked::checkIndex<4>(advance(object, 232), 0);
        exe::GuiWidget_SetResolvedPosition(*object->field_EC.get(), &place);
        return;
    }
    }
    place.x = x5;
    x6 = local.field_4 + place.y;
    place.y = x6;
    place.z += 0.0f;
    checked::checkIndex<4>(advance(object, 232), 0);
    exe::GuiWidget_SetResolvedPosition(*object->field_EC.get(), &place);
}

x32::Rep rows[] = {
    {EXE_ROW(fn::script::BSP_MainMenuScreen_ReturnToSelectedMissionList), "auto_menu", "MainMenuScreen_ReturnToSelectedMissionList", GAME_MEMBER(MainMenuScreen_ReturnToSelectedMissionList)},
    {EXE_ROW(fn::menu::MainMenuWidgetListener_Current04), "auto_menu", "MainMenuWidgetListener_Current04", GAME_MEMBER(MainMenuWidgetListener_Current04)},
    {EXE_ROW(fn::menu::MainMenuScreen_Update), "auto_menu", "MainMenuScreen_Update", GAME_MEMBER(MainMenuScreen_Update)},
    {EXE_ROW(fn::hud::BSP_HudMap_WorldToMapX), "auto_menu", "HudMap_WorldToMapX", GAME_MEMBER(HudMap_WorldToMapX)},
    {EXE_ROW(fn::hud::BSP_HudMap_WorldToMapY), "auto_menu", "HudMap_WorldToMapY", GAME_MEMBER(HudMap_WorldToMapY)},
    {EXE_ROW(fn::menu::HudMap_ClassifyOffscreenEdge), "auto_menu", "HudMap_ClassifyOffscreenEdge", GAME_MEMBER(HudMap_ClassifyOffscreenEdge)},
    {EXE_ROW(fn::hud::BSP_HudMapIcon_SetColor), "auto_menu", "HudMapIcon_SetColor", GAME_MEMBER(HudMapIcon_SetColor)},
    {EXE_ROW(fn::hud::BSP_HudMapIcon_QueryUnitStatusFlags), "auto_menu", "HudMapIcon_QueryUnitStatusFlags", GAME_MEMBER(HudMapIcon_QueryUnitStatusFlags)},
    {EXE_ROW(fn::render::BSP_HudMapIcon_RefreshSideTexture), "auto_menu", "HudMapIcon_RefreshSideTexture", GAME_MEMBER(HudMapIcon_RefreshSideTexture)},
    {EXE_ROW(fn::hud::BSP_HudMapLabel_CenterOnWidget), "auto_menu", "HudMapLabel_CenterOnWidget", GAME_MEMBER(HudMapLabel_CenterOnWidget)},
    {EXE_ROW(fn::hud::BSP_HudMap_IsPointInsideMapArea), "auto_menu", "HudMap_IsPointInsideMapArea", GAME_STDCALL(HudMap_IsPointInsideMapArea)},
    {EXE_ROW(fn::hud::BSP_HudMapIcon_PlaceWidget), "auto_menu", "HudMapIcon_PlaceWidget", GAME_MEMBER(HudMapIcon_PlaceWidget)},
};
extern "C" const x32::Fn k3a_0059D410 = GAME_STDCALL(HudMap_IsPointInsideMapArea); extern "C" void k3_0059D410(x32::Cpu& c) { k3a_0059D410(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00599340 = GAME_MEMBER(MainMenuScreen_ReturnToSelectedMissionList); extern "C" void k3_00599340(x32::Cpu& c) { k3a_00599340(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0059D2A0 = GAME_MEMBER(HudMapIcon_RefreshSideTexture); extern "C" void k3_0059D2A0(x32::Cpu& c) { k3a_0059D2A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
