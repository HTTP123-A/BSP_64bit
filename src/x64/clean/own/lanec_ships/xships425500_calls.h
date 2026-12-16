// xships425500_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships425500_types.h"

namespace game::xships425500 {
constexpr u32 kText_MPakScenes = 0xCE3A64;   // "MPakScenes."
constexpr u32 kText_MPakScenes_Modes = 0xCE3A50;   // "MPakScenes.Modes."
constexpr u32 kText_SCRIPTS_datatables_MPakScenes_lua = 0xCE3AB0;   // "SCRIPTS/datatables/MPakScenes.lua"
constexpr u32 kText_class_enumeration = 0xCE3A9C;   // "class_enumeration()"
inline s32* const table_E08048 = &global<s32>(0xE08048);
inline u8& g_E08070 = global<u8>(0xE08070);
inline u8& g_E17659 = global<u8>(0xE17659);
inline s32& g_E1765C = global<s32>(0xE1765C);
inline Ref<EngineMovie>& g_E188A8 = global<Ref<EngineMovie>>(0xE188A8);
inline Ref<Object_36>& g_E18D48 = global<Ref<Object_36>>(0xE18D48);
inline s32& g_E19558 = global<s32>(0xE19558);
inline s32* const table_E1955C = &global<s32>(0xE1955C);
inline Ref<Object_21>& g_E198AC = global<Ref<Object_21>>(0xE198AC);
inline Ref<Object_31>& g_E198B4 = global<Ref<Object_31>>(0xE198B4);
inline Ref<Object_34>& g_E198C4 = global<Ref<Object_34>>(0xE198C4);
inline Ref<RecordVector>& g_F8A304 = global<Ref<RecordVector>>(0xF8A304);
namespace exe {
inline s32 ShipAi_ClearPathPlan(Word self) { return call<s32>(0x9DA4E0, self); }
inline u8 function_A6D020(Word self, Word edx_, Word a1) { return callRegisters<u8>(0xA6D020, self, edx_, {a1}); }
inline Object_14* luaM_realloc(Word self, Word a1, Word a2) { return call<Object_14*>(0xA70A10, self, {a1, a2}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return call<s32>(0xA9C7C0, self, {a1}); }
inline s32 GuiListbox_SelectFirstItem(Word self, Word a1) { return call<s32>(0xA9C860, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return call<s32>(0xA9C920, self); }
inline s32 GuiListbox_GetSelectedData(Word self) { return call<s32>(0xA9C990, self); }
inline s32 GuiMovie_Skip(Word self) { return call<s32>(0xAB04A0, self); }
inline s32 PlaneSet_SetCount(Word self, Word a1) { return call<s32>(0xB65070, self, {a1}); }
inline s32 PlaneSet_Append(Word self, Word a1, Word a2) { return call<s32>(0xB65990, self, {a1, a2}); }
inline u8 LuaObject_IsNil(Word self) { return call<u8>(0xB65FB0, self); }
inline bool LuaObject_IsTable(Word self) { return call<bool>(0xB661B0, self); }
inline char* LuaObject_GetInteger(Word self) { return call<char*>(0xB66290, self); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return call<s32>(0xB67720, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline char* LuaObject_ResolveDotPath(Word self, Word a1, Word a2, Word a3) { return call<char*>(0xB68D70, self, {a1, a2, a3}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return call<s32>(0xB69D40, self, {a1, a2}); }
inline s32 STL_Allocate8ByteElements(Word self) { return call<s32>(0xB86F90, self); }
inline s32 STL_PairRange_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0xB87640, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_B886B0() { return callVia<s32>(k3_00B886B0, 0xB886B0, 0); }
inline s32 STL_PairVector_CopyConstruct(Word self, Word a1) { return call<s32>(0xB887D0, self, {a1}); }
inline Object_49* STL_ResourceInstanceTypeTree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_49*>(0xB89A50, self, {a1, a2, a3, a4}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 AutoTest_FocusLobby(Word self) { return call<s32>(0x425500, self); }
inline s32 AutoTest_SelectMpakScenes(Word self) { return callVia<s32>(k3_00425570, 0x425570, self); }
inline s32 RecordVector_CountFlagged(Word self) { return call<s32>(0x425B20, self); }
inline ProfileManager* ProfileManager_GetSingleton(Word self) { return call<ProfileManager*>(0x425C20, self); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return call<MenuPromptScreen*>(0x425D10, self); }
inline s32 STL_inst(Word self) { return call<s32>(0x425E50, self); }
inline bool AutoTest_SelectListboxItem(Word a1, Word a2, Word a3, Word a4) { return call<bool>(0x425EB0, 0, {a1, a2, a3, a4}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return call<String*>(0x4261A0, self, {a1, a2}); }
inline bool AutoTest_EnsureScreen(Word a1) { return call<bool>(0x426350, 0, {a1}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return call<String*>(0x4263B0, self, {a1, a2}); }
inline s32 AutoTest_NextMpakScene(Word self) { return call<s32>(0x426650, self); }
inline s32 AutoLog_Memory() { return call<s32>(0x427040, 0); }
inline s32 ProfileManager_RefreshCheckpointState(Word self) { return callVia<s32>(k3_004374F0, 0x4374F0, self); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, 0x44BCB0, self, edx_); }
inline s32 EngineMovie_Stop(Word self, Word ebx_) { return callWith<s32>(0x45F600, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, 0x4C6890, self, {a1}); }
inline s32 Game_EnterMissionState(Word self) { return callVia<s32>(k3_004DA6C0, 0x4DA6C0, self); }
inline s32 Game_TogglePauseMenu(Word self) { return callVia<s32>(k3_004DB030, 0x4DB030, self); }
inline s32 function_4F8960(Word self) { return call<s32>(0x4F8960, self); }
inline s32 FrontEnd_ShowDifficultySelect(Word self) { return callVia<s32>(k3_004FF6F0, 0x4FF6F0, self); }
inline s32 MenuPromptScreen_Complete(Word self, Word a1) { return call<s32>(0x532C50, self, {a1}); }
inline bool Game_IsLoadingState() { return call<bool>(0x57D430, 0); }
inline s32 MainMenu_BuildTopLevelPage(Word self, Word a1) { return call<s32>(0x584AE0, self, {a1}); }
inline s32 MainMenu_OpenTacticalLibraryWithSelection() { return call<s32>(0x5885D0, 0); }
inline s32 MainMenu_PlaySelectedMission(Word self, Word ebx_) { return callWith<s32>(0x5922F0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenu_BuildObjectiveRows(Word self) { return call<s32>(0x594BF0, self); }
inline s32 MainMenuScreen_ReturnToSelectedMissionList(Word self) { return callVia<s32>(k3_00599340, 0x599340, self); }
inline s32 LobbySettings_MenuRowForSlot(Word self) { return callVia<s32>(k3_005D5500, 0x5D5500, self); }
inline s32 MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return callVia<s32>(k3_005D5870, 0x5D5870, self, {a1}); }
inline s32 MultiGameLobby_SetSettingForRow1(Word self, Word a1) { return call<s32>(0x5D6350, self, {a1}); }
inline s32 MultiGameLobby_SetFocus(Word self, Word a1) { return call<s32>(0x5D67E0, self, {a1}); }
inline bool MultiGameLobby_CheckClientCompatibility(Word self) { return callVia<bool>(k3_005D71B0, 0x5D71B0, self); }
inline s32 MultiGameLobby_ApplySelectedMap(Word self) { return call<s32>(0x5DA530, self); }
inline s32 MultiGameLobby_StepSetting(Word self, Word a1) { return call<s32>(0x5E1CF0, self, {a1}); }
inline s32 MultiModeSelectorScreen_GoBack(Word self) { return call<s32>(0x5ECA90, self); }
inline s32 TitleScreen_Skip() { return call<s32>(0x68D8A0, 0); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 MissionLuaResultSink_Construct(Word self) { return callVia<s32>(k3_008875D0, 0x8875D0, self); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, 0x887670, self); }
}
}
