// xmenu588640e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu588640e_types.h"

namespace game::xmenu588640e {
constexpr u32 kFunction_41F5D0 = game::exe::fn::other::destroyVector;
constexpr u32 kFunction_4214E0 = game::exe::fn::shared::fn_4214E0;
constexpr u32 kFunction_MainMenu_OnMissionMovieFinished = game::exe::fn::script::BSP_MainMenu_OnMissionMovieFinished;
constexpr u32 kFunction_MainMenu_QuitConfirmCallback = game::exe::fn::hud::BSP_MainMenu_QuitConfirmCallback;
constexpr u32 kTable_BriefingScreen = game::exe::vtable::ListListener;   // table of functions
constexpr u32 kTable_BriefingScreen_ = game::exe::vtable::WidgetListener;   // table of functions
constexpr u32 kTable_CheatMenuScreen = game::exe::vtable::CheatMenuScreen;   // table of functions
constexpr u32 kTable_DebugTextList = game::exe::var::rdata::rdata_CEFC00;   // table of functions
constexpr u32 kTable_MainMenuScreen = game::exe::var::rdata::mainMenuScreenVtable;   // table of functions
constexpr u32 kTable_MainMenuScreen_ = game::exe::var::rdata::mainMenuListVtable;   // table of functions
constexpr u32 kTable_MainMenuScreen__ = game::exe::var::rdata::mainMenuTextVtable;   // table of functions
constexpr u32 kTable_MainMenuScreen___ = game::exe::var::rdata::mainMenuPageVtable;   // table of functions
constexpr u32 kText_BG_01_Group = game::exe::var::text::BG_01_Group;   // "BG_01_Group"
constexpr u32 kText_FE_pc_main_quit_confirm = game::exe::var::text::FE_pc_main_quit_confirm;   // "FE_pc.main_quit_confirm"
constexpr u32 kText__1_pri_Group = game::exe::var::text::n1_pri_Group;   // "1_pri_Group"
constexpr u32 kText__1_pri_objective_Group = game::exe::var::text::n1_pri_objective_Group;   // "1_pri_objective_Group"
constexpr u32 kText__1_sec_Group = game::exe::var::text::n1_sec_Group;   // "1_sec_Group"
constexpr u32 kText__1_sec_objective_Group = game::exe::var::text::n1_sec_objective_Group;   // "1_sec_objective_Group"
constexpr u32 kText_bik = game::exe::var::text::bik;   // ".bik"
constexpr u32 kText_luaLoadControlFunctionNames = game::exe::var::text::luaLoadControlFunctionNames;   // "luaLoadControlFunctionNames()"
constexpr u32 kText_movies_FE_bg_0 = game::exe::var::text::movies_FE_bg_0;   // "movies\FE_bg_0"
constexpr u32 kText_pri_Group = game::exe::var::text::pri_Group;   // "_pri_Group"
constexpr u32 kText_pri_objective_Group = game::exe::var::text::pri_objective_Group;   // "_pri_objective_Group"
constexpr u32 kText_sec_Group = game::exe::var::text::sec_Group;   // "_sec_Group"
constexpr u32 kText_sec_objective_Group = game::exe::var::text::sec_objective_Group;   // "_sec_objective_Group"
inline s32& g_E08874 = global<s32>(game::exe::var::menu::menuState);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<FrontEndScreen>& g_E18D48 = global<Ref<FrontEndScreen>>(game::exe::var::moviePlayer);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(game::exe::var::helpBar);
inline s32& g_E194C4 = global<s32>(game::exe::var::data::lastTopRow);
inline s32& g_E194C8 = global<s32>(game::exe::var::data::rowOfPage1);
inline s32& g_E194CC = global<s32>(game::exe::var::data::rowOfPage2);
inline s32& g_E194D0 = global<s32>(game::exe::var::data::rowOfPage3);
inline s32& g_E19650 = global<s32>(game::exe::var::data::optionsPage);
inline Ref<Object_15>& g_E198AC = global<Ref<Object_15>>(game::exe::var::menus::main);
inline s32& g_E198B0 = global<s32>(game::exe::var::data::data_E198B0);
inline Ref<Object_40>& g_E198B8 = global<Ref<Object_40>>(game::exe::var::menus::options);
inline Ref<MetricsSystem>& g_E1AED4 = global<Ref<MetricsSystem>>(game::exe::var::data::data_E1AED4);
inline Ref<Object_30>& g_F8A2FC = global<Ref<Object_30>>(game::exe::var::networkSession);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(game::exe::var::users);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, game::exe::fn::other::BSP_XenonSystemManager_GetActiveUserSlot, self); }
inline s32 function_A4D446(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00A4D446, game::exe::fn::menu::fn_A4D446, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D44C(Word a1) { return callVia<s32>(k3_00A4D44C, game::exe::fn::menu::fn_A4D44C, 0, {a1}); }
inline s32 SoundStream_RequestFade(Word self) { return callVia<s32>(k3_00A85C00, game::exe::fn::files::BSP_SoundStream_RequestFade, self); }
inline s32 InputManager_Update(Word self, Word a1) { return callVia<s32>(k3_00A92C40, game::exe::fn::input::update, self, {a1}); }
inline s32 TextListenerBase_Construct(Word self) { return callVia<s32>(k3_00A97260, game::exe::fn::hud::BSP_TextListenerBase_Construct, self); }
inline s32 GuiListbox_GetSelectedData(Word self) { return callVia<s32>(k3_00A9C990, game::exe::fn::listbox::rowData, self); }
inline char* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return callVia<char*>(k3_00AA7E00, game::exe::fn::widget::findChild, self, {a1, a2}); }
inline s32 GuiMovie_Stop(Word self, Word eax_) { return callWith<s32>(game::exe::fn::menu::stopMovie, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return callVia<s32>(k3_00AAE320, game::exe::fn::hud::BSP_GuiMovie_SetSource, self, {a1, a2}); }
inline s32 GuiMovie_Start(Word self) { return callVia<s32>(k3_00AB0EB0, game::exe::fn::guiMovie::start, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 time64(Word a1) { return call<s32>(game::exe::fn::other::time64, 0, {a1}); }
inline s32 unmatched(Word a1) { return callVia<s32>(k3_00BF98C2, game::exe::fn::other::LIBCRT_unmatched_00bf98c2, 0, {a1}); }
inline s32 rand() { return callVia<s32>(k3_00BF98CF, game::exe::fn::other::rand, 0); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, game::exe::fn::other::BSP_LegacySboString_AssignSubstring, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 ProfileManager_GetSingleton(Word self) { return callVia<s32>(k3_00425C20, game::exe::fn::mission::checkpoints, self); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return callVia<String*>(k3_004260B0, game::exe::fn::other::BSP_NativeString_FromInt, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 ProfileManager_ClearCheckpointAndRewrite() { return callVia<s32>(k3_00437C70, game::exe::fn::mission::clearCheckpoint, 0); }
inline Object_35* VehicleClassRegistry_GetSingleton(Word self) { return callVia<Object_35*>(k3_00437F50, game::exe::fn::mission::unitClasses, self); }
inline s32 Game_RequestMissionStart() { return callVia<s32>(k3_00439020, game::exe::fn::script::BSP_Game_RequestMissionStart, 0); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(game::exe::fn::other::BSP_NativeString_ConstructPrefixedHeader, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline InputManager* InputManager_GetSingleton(Word self) { return callVia<InputManager*>(k3_004BEC00, game::exe::fn::input::get, self); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_Game_ClearPendingMissionName, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, game::exe::fn::menu::requestState, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return callVia<AwardTracker*>(k3_004E1CA0, game::exe::fn::hud::awards, self); }
inline s32 Game_SetPendingScene(Word self, Word a1, Word a2) { return callVia<s32>(k3_004E2770, game::exe::fn::other::BSP_Game_SetPendingScene, self, {a1, a2}); }
inline s32 FrontEndScreen_Construct(Word self) { return callVia<s32>(k3_004F7180, game::exe::fn::other::BSP_FrontEndScreen_Construct, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return callVia<s32>(k3_004F83B0, game::exe::fn::screen::commitVisibility, self); }
inline s32 MoviePlayer_SetCompletion(Word self, Word a1) { return callVia<s32>(k3_004F8970, game::exe::fn::mission::whenFilmEnds, self, {a1}); }
inline s32 MoviePlayer_Play(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004F8A20, game::exe::fn::mission::playFilm, self, {a1, a2, a3, a4}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, game::exe::fn::other::BSP_StringVector_Assign, self, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00518D60, game::exe::fn::app::BSP_FrontEndFrame_Select, self, edx_, {a1, a2}); }
inline s32 function_51AEB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0051AEB0, game::exe::fn::other::fn_51AEB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_51C5F0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_0051C5F0, game::exe::fn::other::fn_51C5F0, self, {a1, a2, a3, a4}); }
inline Ref<GuiWidget>* STL_BriefingPageMap_Index(Word self, Word a1) { return callVia<Ref<GuiWidget>*>(k3_0051CC90, game::exe::fn::other::STL_BriefingPageMap_Index_0051cc90, self, {a1}); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return callVia<s32>(k3_00530C20, game::exe::fn::frontEndPrompt::focusLastNavigation, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, game::exe::fn::menuPromptScreen::raise, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 TMPL_ByteSboPair_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00543C20, game::exe::fn::other::TMPL_ByteSboPair_DestroyRange_00543c20, self, edx_, {a1, a2}); }
inline s32 DebugTextList_Clear(Word self) { return callVia<s32>(k3_00544A70, game::exe::fn::hud::BSP_DebugTextList_Clear, self); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return callVia<s32>(k3_00549620, game::exe::fn::hud::BSP_MainMenuCommandOwner_SetHelpVariant, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return callVia<s32>(k3_0054B530, game::exe::fn::hud::BSP_MainMenuCommandBar_Rebuild, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 LoadingScreen_SetMissionText(Word self) { return callVia<s32>(k3_0057D060, game::exe::fn::script::BSP_LoadingScreen_SetMissionText, self); }
inline MissionRecord* MainMenu_GetSelectedMission() { return callVia<MissionRecord*>(k3_005806A0, game::exe::fn::script::BSP_MainMenu_GetSelectedMission, 0); }
inline s32 STL_ObjectiveWidgetList_AllocateSentinel() { return callVia<s32>(k3_00582280, game::exe::fn::script::STL_ObjectiveWidgetList_AllocateSentinel_0058228, 0); }
inline s32 MainMenuScreen_ReleaseMissionPreview(Word self) { return callVia<s32>(k3_005830A0, game::exe::fn::script::BSP_MainMenuScreen_ReleaseMissionPreview, self); }
inline s32 MainMenu_BuildTopLevelPage(Word self, Word a1) { return call<s32>(game::exe::fn::hud::BSP_MainMenu_BuildTopLevelPage, self, {a1}); }
inline s32 MainMenu_BuildSinglePlayerPage(Word self) { return callVia<s32>(k3_00584F50, game::exe::fn::hud::BSP_MainMenu_BuildSinglePlayerPage, self); }
inline s32 MainMenu_BuildMultiplayerPage(Word self) { return callVia<s32>(k3_005853C0, game::exe::fn::hud::BSP_MainMenu_BuildMultiplayerPage, self); }
inline bool MainMenu_CheckAccountGate(Word self) { return callVia<bool>(k3_00585810, game::exe::fn::hud::BSP_MainMenu_CheckAccountGate, self); }
inline bool MainMenu_CheckConnectionGate(Word ebx_) { return callWith<bool>(game::exe::fn::hud::BSP_MainMenu_CheckConnectionGate, {{&Cpu::ebx, ebx_}}, {}); }
inline LegacySboStringPair* LegacySboStringPair_Construct(Word self, Word a1) { return callVia<LegacySboStringPair*>(k3_00588640, game::exe::fn::other::BSP_LegacySboStringPair_Construct_00588640, self, {a1}); }
inline s32 MainMenu_BuildTacticalLibraryPage(Word self) { return callVia<s32>(k3_005886F0, game::exe::fn::hud::BSP_MainMenu_BuildTacticalLibraryPage, self); }
inline s32 MainMenu_StartSelectedMission() { return callVia<s32>(k3_0058BDF0, game::exe::fn::mainMenu::startSelectedMission, 0); }
inline s32 MainMenu_BuildMissionDetailPage(Word self) { return callVia<s32>(k3_0058C010, game::exe::fn::mainMenu::buildMissionDetailPage, self); }
inline s32 MainMenuScreen_BuildMissionMapIcons(Word self, Word a1) { return callVia<s32>(k3_0058D9E0, game::exe::fn::mainMenuScreen::buildMissionMapIcons, self, {a1}); }
inline s32 MainMenuScreen_ScalarDeletingDtor(Word self, Word a1) { return callVia<s32>(k3_00590D60, game::exe::fn::hud::BSP_MainMenuScreen_ScalarDeletingDtor, self, {a1}); }
inline s32 MainMenu_PlaySelectedMission(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_MainMenu_PlaySelectedMission, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline MissionScore* STL_MissionScoreMap_Index(Word self, Word a1) { return callVia<MissionScore*>(k3_00594A70, game::exe::fn::script::STL_MissionScoreMap_Index_00594a70, self, {a1}); }
inline s32 MainMenu_BuildObjectiveRows(Word self) { return callVia<s32>(k3_00594BF0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows, self); }
inline s32 MainMenuScreen_BuildMissionListPage(Word self, Word a1) { return callVia<s32>(k3_00597870, game::exe::fn::script::BSP_MainMenuScreen_BuildMissionListPage, self, {a1}); }
inline s32 MissionRecord_SideIndex(Word self) { return callVia<s32>(k3_005C27E0, game::exe::fn::script::BSP_MissionRecord_SideIndex, self); }
inline s32 OptionsScreen_SyncProfileValues(Word self) { return callVia<s32>(k3_005F6EF0, game::exe::fn::optionsScreen::syncProfileValues, self); }
inline s32 MissionStats_ResetForMission(Word self) { return callVia<s32>(k3_00626930, game::exe::fn::script::BSP_MissionStats_ResetForMission, self); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, game::exe::fn::menu::constructScroller, self); }
inline s32 AwardTracker_RebuildHintHistory(Word self) { return callVia<s32>(k3_00690CD0, game::exe::fn::other::BSP_AwardTracker_RebuildHintHistory, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 MetricsSystem_ReportMissionStart(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::script::BSP_MetricsSystem_ReportMissionStart, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Session_SetMode(Word self, Word a1) { return callVia<s32>(k3_0076FAD0, game::exe::fn::menu::setSession, self, {a1}); }
inline bool function_7F8D60(Word self, Word a1) { return callVia<bool>(k3_007F8D60, game::exe::fn::script::hasCheckpointCall, self, {a1}); }
inline s32 ProfileCheckpointMap_GetCopy(Word self, Word a1, Word a2) { return callVia<s32>(k3_007FC490, game::exe::fn::other::BSP_ProfileCheckpointMap_GetCopy, self, {a1, a2}); }
inline bool MissionScore_IsCompleted(Word self) { return callVia<bool>(k3_009052D0, game::exe::fn::script::BSP_MissionScore_IsCompleted, self); }
}
}
