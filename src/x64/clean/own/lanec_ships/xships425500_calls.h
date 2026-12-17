// xships425500_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships425500_types.h"

namespace game::xships425500 {
constexpr u32 kText_MPakScenes = game::exe::var::text::MPakScenes;   // "MPakScenes."
constexpr u32 kText_MPakScenes_Modes = game::exe::var::text::MPakScenes_Modes;   // "MPakScenes.Modes."
constexpr u32 kText_SCRIPTS_datatables_MPakScenes_lua = game::exe::var::text::SCRIPTS_datatables_MPakScenes_lua;   // "SCRIPTS/datatables/MPakScenes.lua"
constexpr u32 kText_class_enumeration = game::exe::var::text::class_enumeration;   // "class_enumeration()"
inline s32* const table_E08048 = &global<s32>(game::exe::var::data::data_E08048);
inline u8& g_E08070 = global<u8>(game::exe::var::data::data_E08070);
inline u8& g_E17659 = global<u8>(game::exe::var::data::data_E17659);
inline s32& g_E1765C = global<s32>(game::exe::var::data::data_E1765C);
inline Ref<EngineMovie>& g_E188A8 = global<Ref<EngineMovie>>(game::exe::var::theGame);
inline Ref<Object_36>& g_E18D48 = global<Ref<Object_36>>(game::exe::var::moviePlayer);
inline s32& g_E19558 = global<s32>(game::exe::var::data::data_E19558);
inline s32* const table_E1955C = &global<s32>(game::exe::var::data::data_E1955C);
inline Ref<Object_21>& g_E198AC = global<Ref<Object_21>>(game::exe::var::menus::main);
inline Ref<Object_31>& g_E198B4 = global<Ref<Object_31>>(game::exe::var::menus::network);
inline Ref<Object_34>& g_E198C4 = global<Ref<Object_34>>(game::exe::var::view);
inline Ref<RecordVector>& g_F8A304 = global<Ref<RecordVector>>(game::exe::var::data::onlineEntry);
namespace exe {
inline s32 ShipAi_ClearPathPlan(Word self) { return callVia<s32>(k3_009DA4E0, game::exe::fn::ships::BSP_ShipAi_ClearPathPlan, self); }
inline u8 function_A6D020(Word self, Word edx_, Word a1) { return callRegistersVia<u8>(k3_00A6D020, game::exe::fn::script::fn_A6D020, self, edx_, {a1}); }
inline Object_14* luaM_realloc(Word self, Word a1, Word a2) { return callVia<Object_14*>(k3_00A70A10, game::exe::fn::script::luaM_realloc, self, {a1, a2}); }
inline s32 GuiListbox_SelectIndex(Word self, Word a1) { return callVia<s32>(k3_00A9C7C0, game::exe::fn::listbox::selectRow, self, {a1}); }
inline s32 GuiListbox_SelectFirstItem(Word self, Word a1) { return callVia<s32>(k3_00A9C860, game::exe::fn::hud::BSP_GuiListbox_SelectFirstItem, self, {a1}); }
inline s32 GuiListbox_GetSelectedIndex(Word self) { return callVia<s32>(k3_00A9C920, game::exe::fn::listbox::selectedRow, self); }
inline s32 GuiListbox_GetSelectedData(Word self) { return callVia<s32>(k3_00A9C990, game::exe::fn::listbox::rowData, self); }
inline s32 GuiMovie_Skip(Word self) { return callVia<s32>(k3_00AB04A0, game::exe::fn::hud::BSP_GuiMovie_Skip, self); }
inline s32 PlaneSet_SetCount(Word self, Word a1) { return callVia<s32>(k3_00B65070, game::exe::fn::planes::BSP_PlaneSet_SetCount, self, {a1}); }
inline s32 PlaneSet_Append(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B65990, game::exe::fn::planes::BSP_PlaneSet_Append, self, {a1, a2}); }
inline u8 LuaObject_IsNil(Word self) { return callVia<u8>(k3_00B65FB0, game::exe::fn::planes::luaIsNil, self); }
inline bool LuaObject_IsTable(Word self) { return callVia<bool>(k3_00B661B0, game::exe::fn::luaObject::isTable, self); }
inline char* LuaObject_GetInteger(Word self) { return callVia<char*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline bool LuaObject_IsInteger(Word self) { return callVia<bool>(k3_00B66A60, game::exe::fn::mission::isWhole, self); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_GetByIndex(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67720, game::exe::fn::lua::byIndex, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline char* LuaObject_ResolveDotPath(Word self, Word a1, Word a2, Word a3) { return callVia<char*>(k3_00B68D70, game::exe::fn::script::BSP_LuaObject_ResolveDotPath, self, {a1, a2, a3}); }
inline s32 LuaStateOwner_RunScriptWithOverrides(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B69D40, game::exe::fn::mission::runFile, self, {a1, a2}); }
inline s32 STL_Allocate8ByteElements(Word self) { return callVia<s32>(k3_00B86F90, game::exe::fn::other::STL_Allocate8ByteElements, self); }
inline s32 STL_PairRange_UninitializedCopy(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00B87640, game::exe::fn::app::STL_PairRange_UninitializedCopy, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_B886B0() { return callVia<s32>(k3_00B886B0, game::exe::fn::scene::fn_B886B0, 0); }
inline s32 STL_PairVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_00B887D0, game::exe::fn::other::STL_PairVector_CopyConstruct, self, {a1}); }
inline Object_49* STL_ResourceInstanceTypeTree_InsertHint(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_49*>(k3_00B89A50, game::exe::fn::files::STL_ResourceInstanceTypeTree_InsertHint, self, {a1, a2, a3, a4}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 AutoTest_FocusLobby(Word self) { return callVia<s32>(k3_00425500, game::exe::fn::network::BSP_AutoTest_FocusLobby, self); }
inline s32 AutoTest_SelectMpakScenes(Word self) { return callVia<s32>(k3_00425570, game::exe::fn::files::BSP_AutoTest_SelectMpakScenes, self); }
inline s32 RecordVector_CountFlagged(Word self) { return callVia<s32>(k3_00425B20, game::exe::fn::other::BSP_RecordVector_CountFlagged, self); }
inline ProfileManager* ProfileManager_GetSingleton(Word self) { return callVia<ProfileManager*>(k3_00425C20, game::exe::fn::mission::checkpoints, self); }
inline MenuPromptScreen* MenuPromptScreen_GetSingleton(Word self) { return callVia<MenuPromptScreen*>(k3_00425D10, game::exe::fn::mission::promptScreen, self); }
inline s32 STL_inst(Word self) { return callVia<s32>(k3_00425E50, game::exe::fn::other::STL_inst_00425e50, self); }
inline bool AutoTest_SelectListboxItem(Word a1, Word a2, Word a3, Word a4) { return callVia<bool>(k3_00425EB0, game::exe::fn::other::BSP_AutoTest_SelectListboxItem, 0, {a1, a2, a3, a4}); }
inline String* NativeString_Concat(Word self, Word a1, Word a2) { return callVia<String*>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline bool AutoTest_EnsureScreen(Word a1) { return callVia<bool>(k3_00426350, game::exe::fn::other::BSP_AutoTest_EnsureScreen, 0, {a1}); }
inline String* NativeString_ConcatInt(Word self, Word a1, Word a2) { return callVia<String*>(k3_004263B0, game::exe::fn::other::BSP_NativeString_ConcatInt, self, {a1, a2}); }
inline s32 AutoTest_NextMpakScene(Word self) { return callVia<s32>(k3_00426650, game::exe::fn::files::BSP_AutoTest_NextMpakScene, self); }
inline s32 AutoLog_Memory() { return callVia<s32>(k3_00427040, game::exe::fn::other::BSP_AutoLog_Memory, 0); }
inline s32 ProfileManager_RefreshCheckpointState(Word self) { return callVia<s32>(k3_004374F0, game::exe::fn::mission::refreshCheckpoint, self); }
inline s32 NativeString_ConstructCopy(Word self, Word edx_) { return callRegistersVia<s32>(k3_0044BCB0, game::exe::fn::other::BSP_NativeString_ConstructCopy, self, edx_); }
inline s32 EngineMovie_Stop(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::planes::BSP_EngineMovie_Stop, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 Game_SelectSceneRecord(Word self, Word a1) { return callVia<s32>(k3_004C6890, game::exe::fn::other::BSP_Game_SelectSceneRecord, self, {a1}); }
inline s32 Game_EnterMissionState(Word self) { return callVia<s32>(k3_004DA6C0, game::exe::fn::script::BSP_Game_EnterMissionState, self); }
inline s32 Game_TogglePauseMenu(Word self) { return callVia<s32>(k3_004DB030, game::exe::fn::hud::BSP_Game_TogglePauseMenu, self); }
inline s32 function_4F8960(Word self) { return callVia<s32>(k3_004F8960, game::exe::fn::menu::fn_4F8960, self); }
inline s32 FrontEnd_ShowDifficultySelect(Word self) { return callVia<s32>(k3_004FF6F0, game::exe::fn::other::BSP_FrontEnd_ShowDifficultySelect, self); }
inline s32 MenuPromptScreen_Complete(Word self, Word a1) { return callVia<s32>(k3_00532C50, game::exe::fn::menu::finishPrompt, self, {a1}); }
inline bool Game_IsLoadingState() { return callVia<bool>(k3_0057D430, game::exe::fn::other::BSP_Game_IsLoadingState, 0); }
inline s32 MainMenu_BuildTopLevelPage(Word self, Word a1) { return call<s32>(game::exe::fn::hud::BSP_MainMenu_BuildTopLevelPage, self, {a1}); }
inline s32 MainMenu_OpenTacticalLibraryWithSelection() { return callVia<s32>(k3_005885D0, game::exe::fn::hud::BSP_MainMenu_OpenTacticalLibraryWithSelection, 0); }
inline s32 MainMenu_PlaySelectedMission(Word self, Word ebx_) { return callWith<s32>(game::exe::fn::script::BSP_MainMenu_PlaySelectedMission, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {}); }
inline s32 MainMenu_BuildObjectiveRows(Word self) { return callVia<s32>(k3_00594BF0, game::exe::fn::script::BSP_MainMenu_BuildObjectiveRows, self); }
inline s32 MainMenuScreen_ReturnToSelectedMissionList(Word self) { return callVia<s32>(k3_00599340, game::exe::fn::script::BSP_MainMenuScreen_ReturnToSelectedMissionList, self); }
inline s32 LobbySettings_MenuRowForSlot(Word self) { return callVia<s32>(k3_005D5500, game::exe::fn::hud::BSP_LobbySettings_MenuRowForSlot, self); }
inline s32 MultiGameLobbyScreen_SetEditable(Word self, Word a1) { return callVia<s32>(k3_005D5870, game::exe::fn::network::BSP_MultiGameLobbyScreen_SetEditable, self, {a1}); }
inline s32 MultiGameLobby_SetSettingForRow1(Word self, Word a1) { return callVia<s32>(k3_005D6350, game::exe::fn::network::BSP_MultiGameLobby_SetSettingForRow1, self, {a1}); }
inline s32 MultiGameLobby_SetFocus(Word self, Word a1) { return callVia<s32>(k3_005D67E0, game::exe::fn::network::BSP_MultiGameLobby_SetFocus, self, {a1}); }
inline bool MultiGameLobby_CheckClientCompatibility(Word self) { return callVia<bool>(k3_005D71B0, game::exe::fn::network::BSP_MultiGameLobby_CheckClientCompatibility, self); }
inline s32 MultiGameLobby_ApplySelectedMap(Word self) { return callVia<s32>(k3_005DA530, game::exe::fn::network::BSP_MultiGameLobby_ApplySelectedMap, self); }
inline s32 MultiGameLobby_StepSetting(Word self, Word a1) { return callVia<s32>(k3_005E1CF0, game::exe::fn::network::BSP_MultiGameLobby_StepSetting, self, {a1}); }
inline s32 MultiModeSelectorScreen_GoBack(Word self) { return callVia<s32>(k3_005ECA90, game::exe::fn::other::BSP_MultiModeSelectorScreen_GoBack, self); }
inline s32 TitleScreen_Skip() { return callVia<s32>(k3_0068D8A0, game::exe::fn::other::BSP_TitleScreen_Skip, 0); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 MissionLuaResultSink_Construct(Word self) { return callVia<s32>(k3_008875D0, game::exe::fn::ships::BSP_MissionLuaResultSink_Construct, self); }
inline s32 LuaVariantVector_Tidy(Word self) { return callVia<s32>(k3_00887670, game::exe::fn::luaVariantVector::tidy, self); }
}
}
