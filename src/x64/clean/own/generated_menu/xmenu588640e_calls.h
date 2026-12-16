// xmenu588640e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu588640e_types.h"

namespace game::xmenu588640e {
constexpr u32 kFunction_41F5D0 = 0x41F5D0;
constexpr u32 kFunction_4214E0 = 0x4214E0;
constexpr u32 kFunction_MainMenu_OnMissionMovieFinished = 0x58D9D0;
constexpr u32 kFunction_MainMenu_QuitConfirmCallback = 0x57D3B0;
constexpr u32 kTable_BriefingScreen = 0xCEB0FC;   // table of functions
constexpr u32 kTable_BriefingScreen_ = 0xCEB110;   // table of functions
constexpr u32 kTable_CheatMenuScreen = 0xCECA24;   // table of functions
constexpr u32 kTable_DebugTextList = 0xCEFC00;   // table of functions
constexpr u32 kTable_MainMenuScreen = 0xCEFC5C;   // table of functions
constexpr u32 kTable_MainMenuScreen_ = 0xCEFC48;   // table of functions
constexpr u32 kTable_MainMenuScreen__ = 0xCEFC24;   // table of functions
constexpr u32 kTable_MainMenuScreen___ = 0xCEFC04;   // table of functions
constexpr u32 kText_BG_01_Group = 0xCEC880;   // "BG_01_Group"
constexpr u32 kText_FE_pc_main_quit_confirm = 0xCE76D4;   // "FE_pc.main_quit_confirm"
constexpr u32 kText__1_pri_Group = 0xCEC85C;   // "1_pri_Group"
constexpr u32 kText__1_pri_objective_Group = 0xCEC868;   // "1_pri_objective_Group"
constexpr u32 kText__1_sec_Group = 0xCEC814;   // "1_sec_Group"
constexpr u32 kText__1_sec_objective_Group = 0xCEC820;   // "1_sec_objective_Group"
constexpr u32 kText_bik = 0xCEC130;   // ".bik"
constexpr u32 kText_luaLoadControlFunctionNames = 0xCEC110;   // "luaLoadControlFunctionNames()"
constexpr u32 kText_movies_FE_bg_0 = 0xCEF7C0;   // "movies\FE_bg_0"
constexpr u32 kText_pri_Group = 0xCEC838;   // "_pri_Group"
constexpr u32 kText_pri_objective_Group = 0xCEC844;   // "_pri_objective_Group"
constexpr u32 kText_sec_Group = 0xCEC7F0;   // "_sec_Group"
constexpr u32 kText_sec_objective_Group = 0xCEC7FC;   // "_sec_objective_Group"
inline s32& g_E08874 = global<s32>(0xE08874);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<FrontEndScreen>& g_E18D48 = global<Ref<FrontEndScreen>>(0xE18D48);
inline Ref<MainMenuCommandBar>& g_E1930C = global<Ref<MainMenuCommandBar>>(0xE1930C);
inline s32& g_E194C4 = global<s32>(0xE194C4);
inline s32& g_E194C8 = global<s32>(0xE194C8);
inline s32& g_E194CC = global<s32>(0xE194CC);
inline s32& g_E194D0 = global<s32>(0xE194D0);
inline s32& g_E19650 = global<s32>(0xE19650);
inline Ref<Object_15>& g_E198AC = global<Ref<Object_15>>(0xE198AC);
inline s32& g_E198B0 = global<s32>(0xE198B0);
inline Ref<Object_40>& g_E198B8 = global<Ref<Object_40>>(0xE198B8);
inline Ref<MetricsSystem>& g_E1AED4 = global<Ref<MetricsSystem>>(0xE1AED4);
inline Ref<Object_30>& g_F8A2FC = global<Ref<Object_30>>(0xF8A2FC);
inline Ref<XenonSystemManager>& g_F8ABE8 = global<Ref<XenonSystemManager>>(0xF8ABE8);
namespace exe {
inline s32 XenonSystemManager_GetActiveUserSlot(Word self) { return callVia<s32>(k3_00A3EAC0, 0xA3EAC0, self); }
inline s32 function_A4D446(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xA4D446, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_A4D44C(Word a1) { return call<s32>(0xA4D44C, 0, {a1}); }
inline s32 SoundStream_RequestFade(Word self) { return callVia<s32>(k3_00A85C00, 0xA85C00, self); }
inline s32 InputManager_Update(Word self, Word a1) { return call<s32>(0xA92C40, self, {a1}); }
inline s32 TextListenerBase_Construct(Word self) { return callVia<s32>(k3_00A97260, 0xA97260, self); }
inline s32 GuiListbox_GetSelectedData(Word self) { return call<s32>(0xA9C990, self); }
inline char* GuiWidget_FindChildByName(Word self, Word a1, Word a2) { return call<char*>(0xAA7E00, self, {a1, a2}); }
inline s32 GuiMovie_Stop(Word self, Word eax_) { return callWith<s32>(0xAAC870, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 GuiMovie_SetSource(Word self, Word a1, Word a2) { return call<s32>(0xAAE320, self, {a1, a2}); }
inline s32 GuiMovie_Start(Word self) { return callVia<s32>(k3_00AB0EB0, 0xAB0EB0, self); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 time64(Word a1) { return call<s32>(0xBF9886, 0, {a1}); }
inline s32 unmatched(Word a1) { return call<s32>(0xBF98C2, 0, {a1}); }
inline s32 rand() { return call<s32>(0xBF98CF, 0); }
inline s32 LegacySboString_AssignSubstring(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00408120, 0x408120, self, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 ProfileManager_GetSingleton(Word self) { return call<s32>(0x425C20, self); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline String* NativeString_FromInt(Word self, Word a1) { return call<String*>(0x4260B0, self, {a1}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline s32 ProfileManager_ClearCheckpointAndRewrite() { return callVia<s32>(k3_00437C70, 0x437C70, 0); }
inline Object_35* VehicleClassRegistry_GetSingleton(Word self) { return call<Object_35*>(0x437F50, self); }
inline s32 Game_RequestMissionStart() { return callVia<s32>(k3_00439020, 0x439020, 0); }
inline String* NativeString_ConstructPrefixedHeader(Word self, Word edx_, Word ebx_, Word a1) { return callWith<String*>(0x43C130, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1}); }
inline InputManager* InputManager_GetSingleton(Word self) { return call<InputManager*>(0x4BEC00, self); }
inline s32 Game_ClearPendingMissionName(Word self, Word ebx_) { return callWith<s32>(0x4D2A80, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Game_RequestState(Word self, Word a1) { return callVia<s32>(k3_004D7920, 0x4D7920, self, {a1}); }
inline AwardTracker* AwardTracker_GetSingleton(Word self) { return call<AwardTracker*>(0x4E1CA0, self); }
inline s32 Game_SetPendingScene(Word self, Word a1, Word a2) { return call<s32>(0x4E2770, self, {a1, a2}); }
inline s32 FrontEndScreen_Construct(Word self) { return call<s32>(0x4F7180, self); }
inline s32 FrontEndScreen_CommitVisibility(Word self) { return call<s32>(0x4F83B0, self); }
inline s32 MoviePlayer_SetCompletion(Word self, Word a1) { return call<s32>(0x4F8970, self, {a1}); }
inline s32 MoviePlayer_Play(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_004F8A20, 0x4F8A20, self, {a1, a2, a3, a4}); }
inline s32 StringVector_Assign(Word self, Word a1) { return callVia<s32>(k3_00506C80, 0x506C80, self, {a1}); }
inline s32 FrontEndFrame_Select(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x518D60, self, edx_, {a1, a2}); }
inline s32 function_51AEB0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x51AEB0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_51C5F0(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x51C5F0, self, {a1, a2, a3, a4}); }
inline Ref<GuiWidget>* STL_BriefingPageMap_Index(Word self, Word a1) { return call<Ref<GuiWidget>*>(0x51CC90, self, {a1}); }
inline s32 FrontEndPrompt_FocusLastNavigation(Word self) { return call<s32>(0x530C20, self); }
inline s32 MenuPromptScreen_Raise(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11) { return callVia<s32>(k3_00531B00, 0x531B00, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11}); }
inline s32 TMPL_ByteSboPair_DestroyRange(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00543C20, 0x543C20, self, edx_, {a1, a2}); }
inline s32 DebugTextList_Clear(Word self) { return callVia<s32>(k3_00544A70, 0x544A70, self); }
inline s32 MainMenuCommandOwner_SetHelpVariant(Word self, Word a1) { return call<s32>(0x549620, self, {a1}); }
inline s32 MainMenuCommandBar_Rebuild(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9, Word a10, Word a11, Word a12, Word a13, Word a14, Word a15) { return call<s32>(0x54B530, self, {a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, a11, a12, a13, a14, a15}); }
inline s32 LoadingScreen_SetMissionText(Word self) { return callVia<s32>(k3_0057D060, 0x57D060, self); }
inline MissionRecord* MainMenu_GetSelectedMission() { return call<MissionRecord*>(0x5806A0, 0); }
inline s32 STL_ObjectiveWidgetList_AllocateSentinel() { return call<s32>(0x582280, 0); }
inline s32 MainMenuScreen_ReleaseMissionPreview(Word self) { return callVia<s32>(k3_005830A0, 0x5830A0, self); }
inline s32 MainMenu_BuildTopLevelPage(Word self, Word a1) { return call<s32>(0x584AE0, self, {a1}); }
inline s32 MainMenu_BuildSinglePlayerPage(Word self) { return call<s32>(0x584F50, self); }
inline s32 MainMenu_BuildMultiplayerPage(Word self) { return callVia<s32>(k3_005853C0, 0x5853C0, self); }
inline bool MainMenu_CheckAccountGate(Word self) { return callVia<bool>(k3_00585810, 0x585810, self); }
inline bool MainMenu_CheckConnectionGate(Word ebx_) { return callWith<bool>(0x585B40, {{&Cpu::ebx, ebx_}}, {}); }
inline LegacySboStringPair* LegacySboStringPair_Construct(Word self, Word a1) { return callVia<LegacySboStringPair*>(k3_00588640, 0x588640, self, {a1}); }
inline s32 MainMenu_BuildTacticalLibraryPage(Word self) { return call<s32>(0x5886F0, self); }
inline s32 MainMenu_StartSelectedMission() { return call<s32>(0x58BDF0, 0); }
inline s32 MainMenu_BuildMissionDetailPage(Word self) { return call<s32>(0x58C010, self); }
inline s32 MainMenuScreen_BuildMissionMapIcons(Word self, Word a1) { return call<s32>(0x58D9E0, self, {a1}); }
inline s32 MainMenuScreen_ScalarDeletingDtor(Word self, Word a1) { return call<s32>(0x590D60, self, {a1}); }
inline s32 MainMenu_PlaySelectedMission(Word self, Word ebx_) { return callWith<s32>(0x5922F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline MissionScore* STL_MissionScoreMap_Index(Word self, Word a1) { return callVia<MissionScore*>(k3_00594A70, 0x594A70, self, {a1}); }
inline s32 MainMenu_BuildObjectiveRows(Word self) { return call<s32>(0x594BF0, self); }
inline s32 MainMenuScreen_BuildMissionListPage(Word self, Word a1) { return call<s32>(0x597870, self, {a1}); }
inline s32 MissionRecord_SideIndex(Word self) { return callVia<s32>(k3_005C27E0, 0x5C27E0, self); }
inline s32 OptionsScreen_SyncProfileValues(Word self) { return callVia<s32>(k3_005F6EF0, 0x5F6EF0, self); }
inline s32 MissionStats_ResetForMission(Word self) { return callVia<s32>(k3_00626930, 0x626930, self); }
inline s32 GuiScroller_Construct(Word self) { return callVia<s32>(k3_00683610, 0x683610, self); }
inline s32 AwardTracker_RebuildHintHistory(Word self) { return callVia<s32>(k3_00690CD0, 0x690CD0, self); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 MetricsSystem_ReportMissionStart(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x753810, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
inline s32 Session_SetMode(Word self, Word a1) { return call<s32>(0x76FAD0, self, {a1}); }
inline bool function_7F8D60(Word self, Word a1) { return callVia<bool>(k3_007F8D60, 0x7F8D60, self, {a1}); }
inline s32 ProfileCheckpointMap_GetCopy(Word self, Word a1, Word a2) { return callVia<s32>(k3_007FC490, 0x7FC490, self, {a1, a2}); }
inline bool MissionScore_IsCompleted(Word self) { return callVia<bool>(k3_009052D0, 0x9052D0, self); }
}
}
