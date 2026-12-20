// xships425500_01.cpp - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "own/auto/checked_iterators.h"
#include "xships425500_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xships425500 {
namespace {
// 425500
void AutoTest_FocusLobby(AutoTest* self) {
    exe::MultiGameLobby_SetFocus(self, self->field_8C);
    exe::MultiGameLobbyScreen_SetEditable(self, 1);
}

// 425B20
s32 RecordVector_CountFlagged(RecordVector* self) {
    s32 value_8 = self->field_8;
    if (value_8 <= 0) return 0;
    u8* p = pointer<u8>(self->field_4 + 17);
    s32 value = 0;
    for (;;) {
        auto* p2 = p + 24;
        value = value + (*p != 0);
        const s32 value2 = value_8 - 1;
        if (value_8 == 1) return value;
        p = p2;
        value_8 = value2;
    }
}

// 425E50
s32 STL_inst(Object_7* self) {
    auto* object = as<Object_8>(advance(self, 252));
    auto* child_4 = object->field_4.get();
    checked::checkIteratorOwner(at<u32>(self, 264), addressOf(object));
    if (self->field_10C.get() == child_4) return 0;
    checked::checkIteratorNode(at<u32>(self, 264), self->field_10C.address);
    return self->field_10C->field_8;
}

// 425EB0
bool AutoTest_SelectListboxItem(Object_18* object, GuiListbox* guiListbox, s32 arg3, s32 arg4) {
    if (u8(arg4) == 0) {
        if (exe::GuiListbox_GetSelectedIndex(guiListbox) != arg3) {
            exe::GuiListbox_SelectIndex(guiListbox, arg3);
            return false;
        }
        callVirtual(object, 1, {exe::STL_inst(guiListbox), guiListbox});
        return true;
    }
    if (exe::GuiListbox_GetSelectedData(guiListbox) != arg3) {
        exe::GuiListbox_SelectFirstItem(guiListbox, arg3);
        return false;
    }
    callVirtual(object, 1, {exe::STL_inst(guiListbox), guiListbox});
    return true;
}

// 426350
bool AutoTest_EnsureScreen(s32 arg1) {
    auto* object_21 = g_E198AC.get();
    auto* object = !object_21->mainMenu_58 ? nullptr : as<Object_23>(advance(object_21->mainMenu_58.get(), 8));
    auto* guiListbox_1B8 = object_21->mainMenu_58->guiListbox_1B8.get();
    if (exe::GuiListbox_GetSelectedData(guiListbox_1B8) != arg1) {
        exe::GuiListbox_SelectFirstItem(guiListbox_1B8, arg1);
        return false;
    }
    callVirtual(object, 1, {exe::STL_inst(guiListbox_1B8), guiListbox_1B8});
    return true;
}

// 427190
// to polish: block left with break, long
bool AutoTest_Step(AutoTest* self, s32 arg1) {
    auto* profileManager_8 = self->profileManager_8.get();
    if (!profileManager_8) return false;
    const s32 value = arg1 - 12;
    EngineMovie* engineMovie{};
    if (arg1 == 12) {
        engineMovie = g_E188A8.get();
        if (engineMovie->engineMovie_38) {
            engineMovie = engineMovie->engineMovie_38.get();
            if (engineMovie->field_60 == 1) {
                ++self->field_10;
                if (self->field_10 > 2) exe::EngineMovie_Stop(g_E188A8->engineMovie_38, 1);
                return false;
            }
        }
        self->field_10 = 0;
        if (profileManager_8 == pointer<ProfileManager>(0x3)) ++self->field_30;
    }
    else {
        engineMovie = pointer<EngineMovie>(value - 2);
        self->field_10 = 0;
        if (value == 2) return true;
    }
    --self->field_C;
    if (self->field_C > 0) return false;
    self->field_C = 50;
    String string{};
    struct { String part; u8 rest[20]; } string2_{};
    String& string2 = string2_.part;
    MultiModeSelectorScreen* multiModeSelectorScreen_44{};
    GuiListbox* guiListbox_20{};
    Object_18* object{};
    s32 value2{};
    switch (arg1) {
    case 0: {
        exe::ProfileManager_RefreshCheckpointState(exe::ProfileManager_GetSingleton(profileManager_8));
        exe::TitleScreen_Skip();
        return false;
    }
    case 1: {
        if (g_E08070 != 0) {
            exe::NativeString_Assign(&string2, kText_SCRIPTS_datatables_MPakScenes_lua);
            exe::LuaStateOwner_RunScriptWithOverrides(&g_E188A8->field_1A0C, &string2, 0);
            exe::NativeString_DestroyStorage(&string2);
            g_E08070 = 0;
        }
        if (advance(self->profileManager_8.get(), -2) > pointer<ProfileManager>(0x1)) {
            if (!exe::Game_IsLoadingState() || self->field_18 == 2) {
                exe::AutoTest_EnsureScreen(6);
                return false;
            }
            exe::MainMenu_BuildTopLevelPage(g_E198AC->mainMenu_58, 0);
            exe::AutoTest_EnsureScreen(6);
            return false;
        }
        do {
            exe::AutoTest_NextMpakScene(self);
            if (g_E17659 != 0) {
                if (self->field_18 < 6) break;
                exe::AutoTest_SelectMpakScenes(self);
                exe::AutoTest_NextMpakScene(self);
                ++g_E1765C;
            }
            if (self->field_18 >= 6) {
                if (!exe::Game_IsLoadingState() || self->field_18 == 2) {
                    exe::AutoTest_EnsureScreen(6);
                    return false;
                }
                exe::MainMenu_BuildTopLevelPage(g_E198AC->mainMenu_58, 0);
                exe::AutoTest_EnsureScreen(6);
                return false;
            }
        } while (false);
        if (exe::Game_IsLoadingState()) {
            const s32 value_18 = self->field_18;
            switch (value_18) {
            case 0: {
                exe::AutoTest_EnsureScreen(1);
                return false;
            }
            case 1:
                break;
            case 2: {
                exe::AutoTest_EnsureScreen(5);
                return false;
            }
            case 3: {
                exe::AutoTest_EnsureScreen(4);
                return false;
            }
            case 4: {
                exe::AutoTest_EnsureScreen(2);
                return false;
            }
            case 5: {
                exe::AutoTest_EnsureScreen(3);
                return false;
            }
            default: {
                if (!exe::Game_IsLoadingState() || self->field_18 == 2) {
                    exe::AutoTest_EnsureScreen(6);
                    return false;
                }
                exe::MainMenu_BuildTopLevelPage(g_E198AC->mainMenu_58, 0);
                exe::AutoTest_EnsureScreen(6);
                return false;
            }
            }
        }
        exe::AutoTest_EnsureScreen(0);
        return false;
    }
    case 2: {
        auto* singleton = exe::MenuPromptScreen_GetSingleton(profileManager_8);
        if (singleton->field_1D0 == 0) {
            exe::MenuPromptScreen_Complete(exe::MenuPromptScreen_GetSingleton(0), 1);
            return false;
        }
        exe::MenuPromptScreen_Complete(exe::MenuPromptScreen_GetSingleton(0), 0);
        return false;
    }
    case 3: {
        exe::AutoTest_NextMpakScene(self);
        if (exe::AutoTest_EnsureScreen(self->field_1C)) ++self->field_1C;
        return false;
    }
    case 4: {
        exe::MainMenu_BuildObjectiveRows(g_E198AC->mainMenu_58);
        return false;
    }
    case 5: {
        if (self->field_18 == 2) {
            exe::MainMenuScreen_ReturnToSelectedMissionList(g_E198AC->mainMenu_58);
            return false;
        }
        exe::MainMenu_OpenTacticalLibraryWithSelection();
        self->field_C = 200;
        return false;
    }
    case 6: {
        exe::FrontEnd_ShowDifficultySelect(g_E198AC->frontEnd_70);
        return false;
    }
    case 7: {
        exe::MainMenu_PlaySelectedMission(g_E198AC->mainMenu_58, 1);
        return false;
    }
    case 8: {
        exe::AutoTest_NextMpakScene(self);
        if (self->field_18 != 2 || self->field_1C >= 100) {
            exe::MultiModeSelectorScreen_GoBack(g_E198B4->multiModeSelectorScreen_44);
            return false;
        }
        const s32 value_28 = self->field_28;
        self->field_20 = 0;
        switch (value_28) {
        case 0: {
            auto* object_31 = g_E198B4.get();
            if (!object_31->multiModeSelectorScreen_44) {
                multiModeSelectorScreen_44 = object_31->multiModeSelectorScreen_44.get();
                object = nullptr;
                value2 = 3;
                guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
                exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
                return false;
            }
            multiModeSelectorScreen_44 = object_31->multiModeSelectorScreen_44.get();
            object = &object_31->multiModeSelectorScreen_44->field_8;
            value2 = 3;
            guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
            exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
            return false;
        }
        case 1: {
            auto* object_312 = g_E198B4.get();
            if (!object_312->multiModeSelectorScreen_44) {
                multiModeSelectorScreen_44 = object_312->multiModeSelectorScreen_44.get();
                object = nullptr;
                value2 = 0;
                guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
                exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
                return false;
            }
            multiModeSelectorScreen_44 = object_312->multiModeSelectorScreen_44.get();
            object = &object_312->multiModeSelectorScreen_44->field_8;
            value2 = 0;
            guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
            exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
            return false;
        }
        case 2: {
            auto* object_313 = g_E198B4.get();
            if (!object_313->multiModeSelectorScreen_44) {
                multiModeSelectorScreen_44 = object_313->multiModeSelectorScreen_44.get();
                object = nullptr;
                value2 = 1;
                guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
                exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
                return false;
            }
            multiModeSelectorScreen_44 = object_313->multiModeSelectorScreen_44.get();
            object = &object_313->multiModeSelectorScreen_44->field_8;
            value2 = 1;
            guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
            exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
            return false;
        }
        case 3: {
            auto* object_314 = g_E198B4.get();
            if (!object_314->multiModeSelectorScreen_44) {
                multiModeSelectorScreen_44 = object_314->multiModeSelectorScreen_44.get();
                object = nullptr;
                value2 = 2;
                guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
                exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
                return false;
            }
            multiModeSelectorScreen_44 = object_314->multiModeSelectorScreen_44.get();
            object = &object_314->multiModeSelectorScreen_44->field_8;
            value2 = 2;
            guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
            exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
            return false;
        }
        case 4: case 5: case 6: {
            auto* object_315 = g_E198B4.get();
            if (!object_315->multiModeSelectorScreen_44) {
                multiModeSelectorScreen_44 = object_315->multiModeSelectorScreen_44.get();
                object = nullptr;
            }
            else {
                multiModeSelectorScreen_44 = object_315->multiModeSelectorScreen_44.get();
                object = &object_315->multiModeSelectorScreen_44->field_8;
            }
            break;
        }
        default: {
            return false;
        }
        }
        break;
    }
    case 9: {
        if (u32(self->field_28) <= 6u) {
            if (self->field_20 == 0) {
                exe::AutoTest_FocusLobby(g_E198B4->autoTest_48);
                return false;
            }
            auto* object_316 = g_E198B4.get();
            if (object_316->autoTest_48 && exe::MultiGameLobby_CheckClientCompatibility(object_316->autoTest_48)) {
                ++self->field_28;
                self->field_C = 200;
            }
        }
        return false;
    }
    case 10: {
        const s32 value_282 = self->field_28;
        self->field_20 = 1;
        switch (value_282) {
        case 0: case 1: case 2: case 3:
            break;
        case 4: case 5: case 6: {
            self->field_20 = 1;
            exe::MultiGameLobby_SetSettingForRow1(g_E198B4->autoTest_48, value_282 - 4);
            break;
        }
        default: {
            return false;
        }
        }
        exe::Game_SelectSceneRecord(g_E188A8, self->field_1C);
        exe::GuiListbox_SelectIndex(g_E198B4->autoTest_48->guiListbox_228, 0);
        exe::MultiGameLobby_StepSetting(g_E198B4->autoTest_48, 0);
        exe::MultiGameLobby_ApplySelectedMap(g_E198B4->autoTest_48);
        callVirtual(g_E198B4->autoTest_48.get(), 8, {0});
        return false;
    }
    case 11: {
        exe::Game_EnterMissionState(g_E188A8);
        self->field_C = 200;
        return false;
    }
    case 12: {
        void* p = as<void>(advance(profileManager_8, -1));
        if (profileManager_8 == pointer<ProfileManager>(0x1)) {
            exe::MissionLuaResultSink_Construct(advance(&string2, 8));
            string.length = 0;
            string.characters.address = 0;
            exe::LuaMachine_RunString(g_E188A8->field_1A08->luaMachine_4, kText_class_enumeration, advance(&string2, 8), &string, 2);
            exe::NativeString_DestroyStorage(&string);
            exe::LuaVariantVector_Tidy(advance(&string2, 8));
        }
        else if (p == pointer<void>(0x2)) {
            self->field_18 = 666;
            self->field_1C = 666;
            exe::AutoLog_Memory();
            exe::Game_TogglePauseMenu(g_E188A8);
            return false;
        }
        exe::Game_TogglePauseMenu(g_E188A8);
        return false;
    }
    case 13: {
        exe::function_4F8960(g_E18D48);
        return false;
    }
    case 15: {
        if (self->field_24 < 2 && profileManager_8 != pointer<ProfileManager>(0x1)) {
            auto* recordVector = g_F8A304.get();
            if (!recordVector || exe::RecordVector_CountFlagged(recordVector) <= 0) {
                auto* object_34 = g_E198C4.get();
                auto* object2 = !object_34->field_D8 ? nullptr : &object_34->field_D8->field_8;
                exe::AutoTest_SelectListboxItem(object2, object_34->field_D8->guiListbox_13C, 4, 0);
                ++self->field_24;
                return false;
            }
        }
        auto* object_342 = g_E198C4.get();
        object = !object_342->field_D8 ? nullptr : &object_342->field_D8->field_8;
        guiListbox_20 = object_342->field_D8->guiListbox_13C.get();
        value2 = 5;
        exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
        return false;
    }
    case 16: {
        auto* object_343 = g_E198C4.get();
        object = !object_343->multiModeSelectorScreen_E4 ? nullptr : &object_343->multiModeSelectorScreen_E4->field_8;
        multiModeSelectorScreen_44 = object_343->multiModeSelectorScreen_E4.get();
        break;
    }
    default: {
        return false;
    }
    }
    value2 = 4;
    guiListbox_20 = multiModeSelectorScreen_44->guiListbox_20.get();
    exe::AutoTest_SelectListboxItem(object, guiListbox_20, value2, 0);
    return false;
}

// 432050
void STL_NativeStringRange_Destroy(String* self, String* string, u32, u32) {
    for (; self != string; ++self) self->destroy();
}

// 44CE20
void STL_NativeString_UninitializedFill(String* self, s32 extra, s32 arg1, u32, u32, u32) {
    for (;;) {
        if (extra == 0) return;
        exe::NativeString_ConstructCopy(self, arg1);
        --extra;
        ++self;
    }
}

// 4B47E0
void function_4B47E0() {

}

// 4F8960
void function_4F8960(Object_36* self) {
    exe::GuiMovie_Skip(self->guiMovie_20);
}

// 5D6350
void MultiGameLobby_SetSettingForRow1(MultiGameLobby* self, s32 arg1) {
    LobbySettings* lobbySettings = nullptr;
    for (;;) {
        if (exe::LobbySettings_MenuRowForSlot(lobbySettings) == 1) {
            table_E1955C[s32(addressOf(lobbySettings))] = arg1;
            self->field_10 = 2;
            return;
        }
        lobbySettings = advance(lobbySettings, 1);
        if (s32(addressOf(lobbySettings)) >= 14) {
            g_E19558 = arg1;
            self->field_10 = 2;
            return;
        }
    }
}

// 77BAC0
Object_15* SessionDeferred_AllocateMessageNode(s32 arg1, s32 arg2, s32* to) {
    auto* allocate2 = as<Object_15>(allocate(12u));
    if (allocate2) allocate2->field_0 = arg1;
    auto* p = &allocate2->field_4;
    if (p) *p = arg2;
    auto* p2 = &allocate2->field_8;
    if (p2) *p2 = *to;
    return allocate2;
}

// 8356D0
float function_8356D0(Object_4* self) {
    return self->field_244;
}

// 8356E0
float function_8356E0(Object_5* self) {
    return self->field_244;
}

// 835AC0
void WeaponDirector_LatchCruiseFields(WeaponDirector* self, float x1, float x2, float x3) {
    const float x = !(x1 > 0.0f) ? -0.0f - x1 : x1;
    const bool yes = 0.01f > x;
    self->field_243 = yes;
    if (!yes) {
        self->field_244 = x1;
        self->field_248 = x3;
        return;
    }
    self->field_244 = x2;
    self->field_248 = x3;
}

// 9DFFB0
void ShipAi_SetDesiredSteering(ShipAi* self, float x1) {
    ShipAi* shipAi = pointer<ShipAi>(self->turnBudget08 + 8);
    if (shipAi->field_1C4 != 0) {
        shipAi->field_368 = 0.0f;
        shipAi->field_360 = 0.0f;
        shipAi->field_1C4 = 0;
    }
    exe::ShipAi_ClearPathPlan(shipAi);
    if (-1.0f > x1) {
        x1 = -1.0f;
    }
    else if (x1 > 1.0f) x1 = 1.0f;
    shipAi->field_1D4 = x1;
}

// A6FED0
Object_14* luaF_newCclosure(s32 value, s32 extra, s32 arg1) {
    auto* result = exe::luaM_realloc(value, 0, extra * 16 + 24);
    exe::function_A6D020(value, result, 6);
    result->field_7 = u8(extra);
    result->field_6 = 1;
    result->field_C = arg1;
    return result;
}

// A9C860
void GuiListbox_SelectFirstItem(GuiListbox* self, s32 arg1) {
    auto* object = &self->items;
    self->selection.address = addressOf(object);
    self->field_10C.address = self->items.field_4.address;
    auto* child_0 = object->field_4->field_0.get();
    for (;;) {
        auto* child_4 = object->field_4.get();
        checked::checkIterator(addressOf(object) == addressOf(object));
        if (child_0 == child_4) {
            callVirtual(self, 32 /* RefreshSelection */, {0});
            return;
        }
        checked::checkIterator(addressOf(child_0) != object->field_4.address);
        if (arg1 == child_0->field_8->field_D8) break;
        checked::checkIterator(addressOf(child_0) != object->field_4.address);
        child_0 = child_0->field_0.get();
    }
    checked::checkIterator(addressOf(child_0) != object->field_4.address);
    if (child_0->field_8->field_77 != 0) {
        callVirtual(self, 32 /* RefreshSelection */, {0});
        return;
    }
    self->selection.address = addressOf(object);
    self->field_10C.address = addressOf(child_0);
    callVirtual(self, 32 /* RefreshSelection */, {0});
}

// B65990
void PlaneSet_Append(PlaneSet* self, Object_12* object, s32 arg2) {
    const s32 count = self->count;
    self->count = count + 1;
    auto* object2 = as<Object_11>(advance(self, count * 20));
    object2->field_0 = object->field_0;
    object2->field_4 = object->field_4;
    object2->field_8 = object->field_8;
    object2->field_C = object->field_C;
    object2->field_10 = arg2;
}

// B70410
void Camera_SetExtraClipPlane(Camera* self, Object_12* object) {
    auto* planeSet = &self->planes;
    self->field_2E0 = object->field_0;
    self->field_2E4 = object->field_4;
    self->field_2E8 = object->field_8;
    self->field_2EC = object->field_C;
    exe::PlaneSet_SetCount(planeSet, 6);
    exe::PlaneSet_Append(planeSet, object, 3);
    self->state |= 0x40u;
}

// B87640
Object_42* STL_PairRange_UninitializedCopy(Object_41* self, Object_41* object, Object_42* object2, u32, u32, u32) {
    for (; self != object; ++self) {
        if (object2) {
            object2->field_0 = self->field_0;
            object2->field_4 = self->field_4;
        }
        object2 = advance(object2, 8);
    }
    return object2;
}

// B887D0
Object_43* STL_PairVector_CopyConstruct(Object_43* self, Object_44* src) {
    const u32 value_4 = src->field_4;
    const u32 value = value_4 != 0u ? u32(src->field_8 - s32(value_4) >> 3) : 0u;
    self->field_4 = 0;
    self->field_8 = 0;
    self->field_C = 0;
    if (value == 0u) return self;
    if (value > 0x1FFFFFFFu) exe::function_B886B0();
    const s32 allocate8ByteElements = exe::STL_Allocate8ByteElements(value);
    self->field_4 = allocate8ByteElements;
    self->field_8 = allocate8ByteElements;
    self->field_C = allocate8ByteElements + s32(value * 8);
    const s32 value_8 = src->field_8;
    checked::checkIteratorRange(src->field_4, value_8);
    const u32 value_42 = src->field_4;
    checked::checkIteratorRange(value_42, src->field_8);
    const s32 value2 = value_42 & 0xFFFFFF00u;
    self->field_8 = exe::STL_PairRange_UninitializedCopy(value_42, value_8, self->field_4, self, value2, value2);
    return self;
}

// B89C50
void* STL_ResourceInstanceTypeTree_Subscript(Object_45* self, u32* to) {
    auto* child_4 = self->field_4.get();
    auto* child_42 = child_4->field_4.get();
    if (child_42->field_21 == 0) {
        const u32 to2 = *to;
        do {
            if (child_42->field_C >= to2) {
                auto* child_0 = child_42->field_0.get();
                child_4 = child_42;
                child_42 = child_0;
            }
            else {
                child_42 = child_42->field_8.get();
            }
        } while (child_42->field_21 == 0);
    }
    u32 local[2]{};
    Object_46 local2{};
    struct { Object_47 part; u8 rest[8]; } local3_{};
    Object_47& local3 = local3_.part;
    if (child_4 == self->field_4.get() || *to < child_4->field_C) {
        local2.field_4 = 0;
        local2.field_8 = 0;
        local2.field_C = 0;
        local3.field_0 = *to;
        exe::STL_PairVector_CopyConstruct(&local3.field_4, &local2);
        auto* insertHint = exe::STL_ResourceInstanceTypeTree_InsertHint(self, local, self, child_4, &local3);
        self = insertHint->field_0.get();
        child_4 = insertHint->field_4.get();
        const s32 value_8 = local3.field_8;
        if (value_8 != 0) exe::free(value_8);
        const s32 value_4 = local2.field_4;
        if (value_4 != 0) exe::free(value_4);
    }
    checked::checkIteratorNode(addressOf(self), addressOf(child_4));
    return &child_4->field_10;
}

// BEC230
s32 Platform_GetWindow_Provisional(Platform* self) {
    return self->field_30;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_AutoTest_FocusLobby), "lanec_ships", "AutoTest_FocusLobby", GAME_MEMBER(AutoTest_FocusLobby)},
    {EXE_ROW(fn::other::BSP_RecordVector_CountFlagged), "lanec_ships", "RecordVector_CountFlagged", GAME_MEMBER(RecordVector_CountFlagged)},
    {EXE_ROW(fn::other::STL_inst_00425e50), "lanec_ships", "STL_inst", GAME_MEMBER(STL_inst)},
    {EXE_ROW(fn::other::BSP_AutoTest_SelectListboxItem), "lanec_ships", "AutoTest_SelectListboxItem", GAME_STDCALL(AutoTest_SelectListboxItem)},
    {EXE_ROW(fn::other::BSP_AutoTest_EnsureScreen), "lanec_ships", "AutoTest_EnsureScreen", GAME_STDCALL(AutoTest_EnsureScreen)},
    {EXE_ROW(fn::autoTest::step), "lanec_ships", "AutoTest_Step", GAME_MEMBER(AutoTest_Step)},
    {EXE_ROW(fn::other::STL_NativeStringRange_Destroy_00432050), "lanec_ships", "STL_NativeStringRange_Destroy", GAME_REGISTERS(STL_NativeStringRange_Destroy)},
    {EXE_ROW(fn::ships::STL_NativeString_UninitializedFill), "lanec_ships", "STL_NativeString_UninitializedFill", GAME_REGISTERS(STL_NativeString_UninitializedFill)},
    {EXE_ROW(fn::render::fn_4B47E0), "lanec_ships", "function_4B47E0", GAME_STDCALL(function_4B47E0)},
    {EXE_ROW(fn::menu::fn_4F8960), "lanec_ships", "function_4F8960", GAME_MEMBER(function_4F8960)},
    {EXE_ROW(fn::network::BSP_MultiGameLobby_SetSettingForRow1), "lanec_ships", "MultiGameLobby_SetSettingForRow1", GAME_MEMBER(MultiGameLobby_SetSettingForRow1)},
    {EXE_ROW(fn::network::BSP_SessionDeferred_AllocateMessageNode), "lanec_ships", "SessionDeferred_AllocateMessageNode", GAME_STDCALL(SessionDeferred_AllocateMessageNode)},
    {EXE_ROW(fn::ai::theCall2), "lanec_ships", "function_8356D0", GAME_MEMBER(function_8356D0)},
    {EXE_ROW(fn::ai::stepCruiseCall2), "lanec_ships", "function_8356E0", GAME_MEMBER(function_8356E0)},
    {EXE_ROW(fn::director::latchCruise), "lanec_ships", "WeaponDirector_LatchCruiseFields", GAME_MEMBER(WeaponDirector_LatchCruiseFields)},
    {EXE_ROW(fn::shipAi::setDesiredSteering), "lanec_ships", "ShipAi_SetDesiredSteering", GAME_MEMBER(ShipAi_SetDesiredSteering)},
    {EXE_ROW(fn::ships::luaF_newCclosure), "lanec_ships", "luaF_newCclosure", GAME_REGISTERS(luaF_newCclosure)},
    {EXE_ROW(fn::hud::BSP_GuiListbox_SelectFirstItem), "lanec_ships", "GuiListbox_SelectFirstItem", GAME_MEMBER(GuiListbox_SelectFirstItem)},
    {EXE_ROW(fn::planes::BSP_PlaneSet_Append), "lanec_ships", "PlaneSet_Append", GAME_MEMBER(PlaneSet_Append)},
    {EXE_ROW(fn::planes::BSP_Camera_SetExtraClipPlane), "lanec_ships", "Camera_SetExtraClipPlane", GAME_MEMBER(Camera_SetExtraClipPlane)},
    {EXE_ROW(fn::app::STL_PairRange_UninitializedCopy), "lanec_ships", "STL_PairRange_UninitializedCopy", GAME_REGISTERS(STL_PairRange_UninitializedCopy)},
    {EXE_ROW(fn::other::STL_PairVector_CopyConstruct), "lanec_ships", "STL_PairVector_CopyConstruct", GAME_MEMBER(STL_PairVector_CopyConstruct)},
    {EXE_ROW(fn::scene::bindingsForType), "lanec_ships", "STL_ResourceInstanceTypeTree_Subscript", GAME_MEMBER(STL_ResourceInstanceTypeTree_Subscript)},
    {EXE_ROW(fn::application::window), "lanec_ships", "Platform_GetWindow_Provisional", GAME_MEMBER(Platform_GetWindow_Provisional)},
};
extern "C" const x32::Fn k3a_00425500 = GAME_MEMBER(AutoTest_FocusLobby); extern "C" void k3_00425500(x32::Cpu& c) { k3a_00425500(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425B20 = GAME_MEMBER(RecordVector_CountFlagged); extern "C" void k3_00425B20(x32::Cpu& c) { k3a_00425B20(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425E50 = GAME_MEMBER(STL_inst); extern "C" void k3_00425E50(x32::Cpu& c) { k3a_00425E50(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00425EB0 = GAME_STDCALL(AutoTest_SelectListboxItem); extern "C" void k3_00425EB0(x32::Cpu& c) { k3a_00425EB0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00426350 = GAME_STDCALL(AutoTest_EnsureScreen); extern "C" void k3_00426350(x32::Cpu& c) { k3a_00426350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00427190 = GAME_MEMBER(AutoTest_Step); extern "C" void k3_00427190(x32::Cpu& c) { k3a_00427190(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00432050 = GAME_REGISTERS(STL_NativeStringRange_Destroy); extern "C" void k3_00432050(x32::Cpu& c) { k3a_00432050(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004B47E0 = GAME_STDCALL(function_4B47E0); extern "C" void k3_004B47E0(x32::Cpu& c) { k3a_004B47E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_004F8960 = GAME_MEMBER(function_4F8960); extern "C" void k3_004F8960(x32::Cpu& c) { k3a_004F8960(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005D6350 = GAME_MEMBER(MultiGameLobby_SetSettingForRow1); extern "C" void k3_005D6350(x32::Cpu& c) { k3a_005D6350(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077BAC0 = GAME_STDCALL(SessionDeferred_AllocateMessageNode); extern "C" void k3_0077BAC0(x32::Cpu& c) { k3a_0077BAC0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A9C860 = GAME_MEMBER(GuiListbox_SelectFirstItem); extern "C" void k3_00A9C860(x32::Cpu& c) { k3a_00A9C860(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B87640 = GAME_REGISTERS(STL_PairRange_UninitializedCopy); extern "C" void k3_00B87640(x32::Cpu& c) { k3a_00B87640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00B887D0 = GAME_MEMBER(STL_PairVector_CopyConstruct); extern "C" void k3_00B887D0(x32::Cpu& c) { k3a_00B887D0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00BEC230 = GAME_MEMBER(Platform_GetWindow_Provisional); extern "C" void k3_00BEC230(x32::Cpu& c) { k3a_00BEC230(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
