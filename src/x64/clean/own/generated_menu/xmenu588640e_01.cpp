// xmenu588640e_01.cpp - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#include "xmenu588640e_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::xmenu588640e {
namespace {
// 588640
LegacySboStringPair* LegacySboStringPair_Construct(LegacySboStringPair* self, Object_2* object) {
    self->field_18 = 15u;
    self->field_14 = 0;
    self->field_4 = 0;
    exe::LegacySboString_AssignSubstring(self, object, 0, -1);
    self->field_20 = object->field_20;
    self->field_24 = object->field_24;
    self->field_28 = object->field_28;
    self->field_2C = object->field_2C;
    self->field_30 = object->field_30;
    self->field_34 = object->field_34;
    self->field_38 = object->field_38;
    self->field_39 = object->field_39;
    self->field_3A = object->field_3A;
    self->field_3B = object->field_3B;
    return self;
}

// 588A80
void MainMenu_ActivateTopLevelItem(MainMenu* self, s32 extra) {
    const s32 selectedData = exe::GuiListbox_GetSelectedData(self->guiListbox_1B8);
    g_E194C4 = selectedData;
    if (selectedData == 0) {
        exe::MainMenu_BuildSinglePlayerPage(self);
        return;
    }
    if (selectedData == 1) {
        exe::MainMenu_BuildMultiplayerPage(self);
        return;
    }
    if (selectedData == 3) {
        g_E19650 = 0;
        exe::Game_RequestState(g_E188A8, 6);
        exe::Game_RequestState(g_E188A8, 20);
        return;
    }
    if (selectedData == 2) {
        exe::LuaMachine_RunString(g_E188A8->scriptHost->luaMachine_4, kText_luaLoadControlFunctionNames, 0, 0, 2);
        exe::MainMenu_BuildTacticalLibraryPage(self);
        return;
    }
    if (selectedData == 4) {
        exe::function_A4D44C(0);
        return;
    }
    if (selectedData == 5) {
        if (exe::MainMenu_CheckConnectionGate(extra) && exe::MainMenu_CheckAccountGate(0)) {
            exe::function_A4D446(exe::XenonSystemManager_GetActiveUserSlot(g_F8ABE8), 0, 0, 0, -1);
        }
    }
    else if (selectedData == 6) {
        String string3{};
        exe::NativeString_Assign(&string3, s32(game::exe::var::strings::empty));
        String string2{};
        exe::NativeString_Assign(&string2, kText_FE_pc_main_quit_confirm);
        String string{};
        exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
        auto* singleton = exe::MenuPromptScreen_GetSingleton(0);
        exe::MenuPromptScreen_Raise(singleton, 6, &string2, 1, kFunction_MainMenu_QuitConfirmCallback, 0, &string3, 0, 0, string.length, string.characters, 1);
        exe::NativeString_DestroyStorage(&string2);
        exe::NativeString_DestroyStorage(&string3);
        exe::FrontEndPrompt_FocusLastNavigation(exe::MenuPromptScreen_GetSingleton(0));
    }
}

// 58BDF0
void MainMenu_StartSelectedMission() {
    auto* selectedMission = exe::MainMenu_GetSelectedMission();
    const s32 sideIndex = exe::MissionRecord_SideIndex(selectedMission);
    auto* string = &g_E188A8->field_2198;
    auto* object = &selectedMission->sides[sideIndex];
    string->assign(*as<String>(selectedMission));
    s32 value_24 = selectedMission->field_24;
    if (value_24 == 0) value_24 = game::exe::var::data::data_E19504;
    exe::Game_SetPendingScene(g_E188A8, value_24, 0);
    StringVector stringVector{};
    stringVector.field_4 = 0;
    stringVector.field_8 = 0;
    stringVector.field_C = 0;
    stringVector.field_10.length = 0;
    stringVector.field_10.characters.address = 0;
    stringVector.field_18 = 1;
    exe::StringVector_Assign(&stringVector, &object->field_64);
    auto* string2 = &selectedMission->ranking;
    stringVector.field_10.assign(*string2);
    stringVector.field_18 = at<u8>(&selectedMission->sides[1], 0);
    exe::LoadingScreen_SetMissionText(&stringVector);
    auto* string3 = &g_E188A8->field_6B8;
    string3->assign(*as<String>(selectedMission));
    exe::MissionRecord_SideIndex(selectedMission);
    exe::MissionStats_ResetForMission(selectedMission);
    auto* vehicleClassRegistry_B4 = selectedMission->vehicleClassRegistry_B4.get();
    if (vehicleClassRegistry_B4 == pointer<VehicleClassRegistry>(0x3)) {
        if (g_E198AC->field_58->field_5C == 0) {
            auto* game2 = g_E188A8.get();
            game2->difficulty.address = game2->vehicleClassRegistry_6B0.address;
        }
    }
    else {
        g_E188A8->difficulty.address = addressOf(vehicleClassRegistry_B4);
    }
    if (g_E198AC->field_58->field_5C == 0 && exe::function_7F8D60(&g_E188A8->profile, selectedMission)) {
        exe::ProfileManager_GetSingleton(0);
        exe::ProfileManager_ClearCheckpointAndRewrite();
    }
    exe::Game_RequestMissionStart();
    exe::InputManager_Update(exe::InputManager_GetSingleton(0), 0);
    auto* metricsSystem = g_E1AED4.get();
    if (metricsSystem && g_E188A8->sessionMode == 0) {
        const s32 value = (g_E08874 == 8) * 4 + 1;
        exe::MetricsSystem_ReportMissionStart(metricsSystem, 0, value, g_E198AC->field_58->field_5C);
    }
    exe::Game_ClearPendingMissionName(&stringVector, 0);
}

// 590250
void DebugTextList_Destruct(DebugTextList* self) {
    self->field_0 = kTable_DebugTextList;
    exe::DebugTextList_Clear(self);
    const s32 value_4 = self->lineCount.field_4;
    auto* object = &self->lineCount;
    if (value_4 != 0) {
        exe::TMPL_ByteSboPair_DestroyRange(value_4, object->field_8, object, self);
        exe::free(object->field_4);
    }
    object->field_4 = 0;
    object->field_8 = 0;
    object->field_C = 0;
}

// 5902E0
MainMenuScreen* MainMenuScreen_Construct(MainMenuScreen* self) {
    exe::FrontEndScreen_Construct(self);
    self->listListener = kTable_BriefingScreen;
    auto* textListenerBase = &self->textVtable;
    exe::TextListenerBase_Construct(textListenerBase);
    self->pageListener = kTable_BriefingScreen_;
    self->vtable = kTable_MainMenuScreen;
    self->listListener = kTable_MainMenuScreen_;
    textListenerBase->field_0 = kTable_MainMenuScreen__;
    self->pageListener = kTable_MainMenuScreen___;
    self->items_44[12] = 0;
    self->items_44[13] = 0;
    self->items_44[14] = 0;
    self->items_44[16] = 0;
    self->items_44[17] = 0;
    self->items_44[18] = 0;
    self->items_44[20] = 0;
    self->items_44[21] = 0;
    self->items_44[22] = 0;
    self->items_44[24] = 0;
    self->items_44[25] = 0;
    self->items_44[26] = 0;
    self->items_44[28] = 0;
    self->items_44[29] = 0;
    self->items_44[30] = 0;
    self->items_44[32] = 0;
    self->items_44[33] = 0;
    self->items_44[34] = 0;
    self->items_44[36] = 0;
    self->items_44[37] = 0;
    self->items_44[38] = 0;
    self->items_44[40] = 0;
    self->items_44[41] = 0;
    self->items_44[42] = 0;
    self->items_44[44] = 0;
    self->items_44[45] = 0;
    self->items_44[46] = 0;
    self->items_44[48] = 0;
    self->items_44[49] = 0;
    self->items_44[50] = 0;
    exe::function_BF7CD1(&self->mapPoints, 16, 5, kFunction_4214E0, kFunction_41F5D0);
    exe::GuiScroller_Construct(&self->field_1D4);
    auto* object = &self->field_280;
    object->field_4 = exe::STL_ObjectiveWidgetList_AllocateSentinel();
    object->field_8 = 0;
    auto* object2 = &self->field_298;
    object2->field_4 = exe::STL_ObjectiveWidgetList_AllocateSentinel();
    object2->field_8 = 0;
    auto* object3 = &self->field_2A4;
    object3->field_4 = exe::STL_ObjectiveWidgetList_AllocateSentinel();
    object3->field_8 = 0;
    self->field_2D0 = 0;
    self->field_2D4 = 0;
    self->field_2D8 = 0;
    self->field_2E0 = 0;
    self->field_2E4 = 0;
    self->field_2E8 = 0;
    exe::GuiScroller_Construct(&self->field_354);
    self->listScreen = kTable_CheatMenuScreen;
    self->field_3D0 = 0;
    self->field_3D4 = 0;
    self->field_3D8 = 0;
    self->field_3E4 = 0;
    self->textScreen = kTable_DebugTextList;
    self->field_428 = 0;
    self->field_42C = 0;
    self->field_430 = 0;
    self->field_480 = 0;
    self->field_484 = 0;
    self->field_488 = 0;
    self->field_4F4 = 0;
    self->field_4F8 = 0;
    self->field_4FC = 0;
    self->field_500 = 0;
    self->field_518 = 0;
    self->field_51C = 15;
    self->field_508 = 0;
    self->field_538 = 15;
    self->field_534 = 0;
    self->field_524 = 0;
    self->previews = 0;
    self->field_574 = 0;
    g_E194C4 = 0;
    g_E194C8 = 0;
    g_E194CC = 0;
    g_E194D0 = 0;
    g_E08874 = 1;
    return self;
}

// 5905D0
s32 MainMenuScreen_ScalarDeletingDtor_Adjustor8(MainMenuScreen* self, s32 arg1) {
    return exe::MainMenuScreen_ScalarDeletingDtor(advance(self, -8), arg1);
}

// 590A00
void MainMenu_FinishAsyncTextRequest(MainMenu* self, u32) {
    auto* object_30 = g_F8A2FC.get();
    if (object_30) {
        struct { LegacySboStringPair part; u8 rest[4]; } legacySboStringPair_{};
        LegacySboStringPair& legacySboStringPair = legacySboStringPair_.part;
        exe::LegacySboStringPair_Construct(&legacySboStringPair, callVirtual<Object_2*>(object_30, 15));
        if (legacySboStringPair.field_3B != 0) {
            callVirtual(g_F8A2FC.get(), 14);
            self->field_500 = 1;
        }
        if (legacySboStringPair.field_18 >= 16u) exe::free(at<s32>(&legacySboStringPair, 4));
    }
    exe::MainMenu_BuildTopLevelPage(self, 0);
}

// 5922F0
// to polish: 12 places without a name
void MainMenu_PlaySelectedMission(MainMenu* self) {
    exe::AwardTracker_RebuildHintHistory(exe::AwardTracker_GetSingleton(self));
    auto* p = &exe::MainMenu_GetSelectedMission()->actionPoints;
    if (*p != 0) {
        exe::MainMenuScreen_ReleaseMissionPreview(self);
        exe::SoundStream_RequestFade(g_E198AC->soundStream_50);
        callVirtual(g_E198AC.get(), 3);
        auto* frontEndScreen = g_E18D48.get();
        frontEndScreen->field_4 = 1;
        frontEndScreen->field_5 = 1;
        exe::FrontEndScreen_CommitVisibility(frontEndScreen);
        callVirtual(frontEndScreen, 6 /* BaseEnter */);
        exe::MoviePlayer_Play(g_E18D48, p, 1, -0x3B9E8000, 0);
        g_E18D48->refresh = 1;
        exe::MoviePlayer_SetCompletion(g_E18D48, kFunction_MainMenu_OnMissionMovieFinished);
        return;
    }
    exe::MainMenu_StartSelectedMission();
    struct { String part; u8 rest[32]; } string_{};
    String& string = string_.part;
    exe::NativeString_Assign(advance(&string, 32), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 24), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 16), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(advance(&string, 8), s32(game::exe::var::strings::empty));
    exe::NativeString_Assign(&string, s32(game::exe::var::strings::empty));
    auto* mainMenuCommandBar = g_E1930C.get();
    exe::MainMenuCommandBar_Rebuild(mainMenuCommandBar, 0, &string, 1, 0, advance(&string, 8), 1, 0, advance(&string, 16), 1, 0, advance(&string, 24), 1, 0, advance(&string, 32), 1);
    string.destroy();
    advance(&string, 8)->destroy();
    advance(&string, 16)->destroy();
    advance(&string, 24)->destroy();
    advance(&string, 32)->destroy();
}

// 592640
// to polish: 2 places without a name
void MainMenu_OnPlayMissionPromptResult(MainMenu* self, s32 extra, s32 arg1) {
    if (arg1 != 1) {
        self->missions = 0;
        exe::MainMenu_BuildMissionDetailPage(self);
        return;
    }
    self->missions = 1;
    auto* profileCheckpointMap = &g_E188A8->profile;
    Object_34 local{};
    exe::ProfileCheckpointMap_GetCopy(profileCheckpointMap, &local, exe::MainMenu_GetSelectedMission());
    auto* vehicleClassRegistry_0 = local.vehicleClassRegistry_0.get();
    g_E188A8->difficulty.address = addressOf(vehicleClassRegistry_0);
    auto* object = as<Object_36>(exe::VehicleClassRegistry_GetSingleton(vehicleClassRegistry_0)->items_2010);
    VehicleClassRegistry* vehicleClassRegistry = nullptr;
    do {
        at<s32>(object, -8192) = addressOf(vehicleClassRegistry);
        object->vehicleClassRegistry_0.address = addressOf(vehicleClassRegistry);
        vehicleClassRegistry = advance(vehicleClassRegistry, 1);
        object = advance(object, 4);
    } while (vehicleClassRegistry < pointer<VehicleClassRegistry>(0x800));
    auto* singleton = exe::VehicleClassRegistry_GetSingleton(vehicleClassRegistry);
    const s32 value_8 = local.field_8;
    const s32 value_4 = local.field_4;
    at<s32>(singleton, value_4 * 4 + 16) = value_8;
    singleton->items_2010[value_8] = value_4;
    exe::MainMenu_PlaySelectedMission(self, extra);
    local.field_C.destroy();
}

// 594B60
void MainMenu_UpdateMissionMedal(MainMenu* self) {
    auto* selectedMission = exe::MainMenu_GetSelectedMission();
    auto* index = exe::STL_MissionScoreMap_Index(g_E188A8->field_6B4, selectedMission);
    const bool isCompleted = exe::MissionScore_IsCompleted(index);
    auto* child_2F8 = self->field_2F8.get();
    const s32 value = isCompleted;
    Object_37 local{};
    part<u8>(local.field_0, 0) = u8(value);
    callVirtual(child_2F8, 13, {local.field_0});
    if (u8(value) == 0) return;
    const s32 value2 = index->field_4 - 1;
    local.field_0 = value2;
    Object_37 local2{};
    local2.field_0 = 0;
    auto* object = value2 > 0 ? &local : &local2;
    callVirtual(self->field_2F8.get(), 34, {part<u16>(object->field_0, 0), 0, 1.0f});
}

// ---- functions whose arguments come in registers
void enter_588A80(Cpu& c) { enterPrivate(c, 0, [&] { return MainMenu_ActivateTopLevelItem(incoming<MainMenu*>(c.ecx), incoming<s32>(c.ebx)); }); }
void enter_592640(Cpu& c) { enterPrivate(c, 1, [&] { return MainMenu_OnPlayMissionPromptResult(incoming<MainMenu*>(c.ecx), incoming<s32>(c.ebx), incomingArgument<s32>(c, 0)); }); }

x32::Rep rows[] = {
    {EXE_ROW(fn::other::BSP_LegacySboStringPair_Construct_00588640), "auto_menu", "LegacySboStringPair_Construct", GAME_MEMBER(LegacySboStringPair_Construct)},
    {s32(game::exe::fn::hud::BSP_MainMenu_ActivateTopLevelItem), "auto_menu", "MainMenu_ActivateTopLevelItem", enter_588A80},
    {EXE_ROW(fn::mainMenu::startSelectedMission), "auto_menu", "MainMenu_StartSelectedMission", GAME_STDCALL(MainMenu_StartSelectedMission)},
    {EXE_ROW(fn::menu::DebugTextList_Destruct), "auto_menu", "DebugTextList_Destruct", GAME_MEMBER(DebugTextList_Destruct)},
    {EXE_ROW(fn::hud::BSP_MainMenuScreen_Construct), "auto_menu", "MainMenuScreen_Construct", GAME_MEMBER(MainMenuScreen_Construct)},
    {EXE_ROW(fn::menu::MainMenuScreen_ScalarDeletingDtor_Adjustor8), "auto_menu", "MainMenuScreen_ScalarDeletingDtor_Adjustor8", GAME_MEMBER(MainMenuScreen_ScalarDeletingDtor_Adjustor8)},
    {EXE_ROW(fn::mainMenu::finishAsyncTextRequest), "auto_menu", "MainMenu_FinishAsyncTextRequest", GAME_MEMBER(MainMenu_FinishAsyncTextRequest)},
    {EXE_ROW(fn::script::BSP_MainMenu_PlaySelectedMission), "auto_menu", "MainMenu_PlaySelectedMission", GAME_MEMBER(MainMenu_PlaySelectedMission)},
    {s32(game::exe::fn::mainMenu::onPlayMissionPromptResult), "auto_menu", "MainMenu_OnPlayMissionPromptResult", enter_592640},
    {EXE_ROW(fn::script::BSP_MainMenu_UpdateMissionMedal), "auto_menu", "MainMenu_UpdateMissionMedal", GAME_MEMBER(MainMenu_UpdateMissionMedal)},
};
extern "C" const x32::Fn k3a_0058BDF0 = GAME_STDCALL(MainMenu_StartSelectedMission); extern "C" void k3_0058BDF0(x32::Cpu& c) { k3a_0058BDF0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00588640 = GAME_MEMBER(LegacySboStringPair_Construct); extern "C" void k3_00588640(x32::Cpu& c) { k3a_00588640(c); }   // K3 direct target
extern "C" const x32::Fn k3a_005902E0 = GAME_MEMBER(MainMenuScreen_Construct); extern "C" void k3_005902E0(x32::Cpu& c) { k3a_005902E0(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00590A00 = GAME_MEMBER(MainMenu_FinishAsyncTextRequest); extern "C" void k3_00590A00(x32::Cpu& c) { k3a_00590A00(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
