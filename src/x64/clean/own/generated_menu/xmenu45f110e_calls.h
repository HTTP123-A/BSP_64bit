// xmenu45f110e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu45f110e_types.h"

namespace game::xmenu45f110e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText__4 = game::exe::var::rdata::rdata_CE4EC8;   // "4_"
constexpr u32 kText_collectgarbage_collect = game::exe::var::text::collectgarbage_collect;   // "collectgarbage("collect")"
constexpr u32 kText_luaPrecacheUnits = game::exe::var::text::luaPrecacheUnits;   // "luaPrecacheUnits"
constexpr u32 kText_luaStageInit = game::exe::var::text::luaStageInit;   // "luaStageInit"
constexpr u32 kText_luaStageInitMulti = game::exe::var::text::luaStageInitMulti;   // "luaStageInitMulti"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(game::exe::var::mission::unitStock);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_13>& g_E198C4 = global<Ref<Object_13>>(game::exe::var::view);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(game::exe::var::mission::dialogs);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(game::exe::var::mission::sounds);
namespace exe {
inline s32 StreamedDialogManager_SetAllPaused(Word self, Word a1) { return callVia<s32>(k3_00A77760, game::exe::fn::mission::pauseDialogs, self, {a1}); }
inline s32 SoundManager_ApplyGlobalLevel(Word self, Word a1) { return callVia<s32>(k3_00A7A440, game::exe::fn::mission::setLoudness, self, {a1}); }
inline bool LuaObject_IsFunction(Word self) { return callVia<bool>(k3_00B66200, game::exe::fn::script::BSP_LuaObject_IsFunction, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return callVia<LuaObject*>(k3_00B67980, game::exe::fn::lua::globals, self, {a1}); }
inline s32 Scene_BuildQuadTreesForType(Word self) { return callVia<s32>(k3_00B72030, game::exe::fn::other::BSP_Scene_BuildQuadTreesForType, self); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, game::exe::fn::other::BSP_FileBlock_Destroy, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, game::exe::fn::other::BSP_FileBlock_Construct, self, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return callVia<s32>(k3_004261A0, game::exe::fn::other::BSP_NativeString_Concat, self, {a1, a2}); }
inline s32 DeviceClassRegistry_ClearLuaClassTables() { return callVia<s32>(k3_004423A0, game::exe::fn::weapons::BSP_DeviceClassRegistry_ClearLuaClassTables, 0); }
inline s32 PanelOwner_Reset(Word self) { return callVia<s32>(k3_004518B0, game::exe::fn::other::BSP_PanelOwner_Reset, self); }
inline s32 MovieTrack_Unparent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00458A70, game::exe::fn::other::BSP_MovieTrack_Unparent, self, {a1, a2}); }
inline s32 MovieTrack_SetParent(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00458D50, game::exe::fn::other::BSP_MovieTrack_SetParent, self, {a1, a2, a3, a4}); }
inline MovieTrack* EngineMovie_FindTrackByEntity(Word self, Word a1) { return callVia<MovieTrack*>(k3_0045C690, game::exe::fn::planes::BSP_EngineMovie_FindTrackByEntity, self, {a1}); }
inline s32 SceneRecord_DestroyEightStrings(Word self) { return callVia<s32>(k3_0045CFC0, game::exe::fn::other::BSP_SceneRecord_DestroyEightStrings, self); }
inline s32 MovieRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0045D230, game::exe::fn::other::BSP_MovieRecord_Assign, self, {a1}); }
inline s32 Game_CallLuaEntryPointThreadSafe(Word self, Word a1, Word a2) { return callVia<s32>(k3_0045F440, game::exe::fn::script::BSP_Game_CallLuaEntryPointThreadSafe, self, {a1, a2}); }
inline s32 Game_CallLuaEntryPointForced(Word self, Word a1, Word a2) { return callVia<s32>(k3_0045F520, game::exe::fn::script::BSP_Game_CallLuaEntryPointForced, self, {a1, a2}); }
inline s32 function_45FD40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_0045FD40, game::exe::fn::other::fn_45FD40, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00460750, game::exe::fn::other::STL_Vector_InsertN_00460750, self, {a1, a2, a3, a4}); }
inline s32 SceneDatabase_KillPass(Word self) { return callVia<s32>(k3_0046B730, game::exe::fn::other::BSP_SceneDatabase_KillPass, self); }
inline s32 function_4708A0() { return callVia<s32>(k3_004708A0, game::exe::fn::menu::fn_4708A0, 0); }
inline s32 BuoyClass_ResetLuaTable() { return callVia<s32>(k3_00474200, game::exe::fn::script::BSP_BuoyClass_ResetLuaTable, 0); }
inline s32 CloudClass_ResetLuaTable() { return callVia<s32>(k3_00476410, game::exe::fn::script::BSP_CloudClass_ResetLuaTable, 0); }
inline s32 PlanePartClass_ClearLuaGlobal() { return callVia<s32>(k3_004A7120, game::exe::fn::planes::BSP_PlanePartClass_ClearLuaGlobal, 0); }
inline s32 SoldierClass_ClearLuaGlobal() { return callVia<s32>(k3_004AF930, game::exe::fn::script::BSP_SoldierClass_ClearLuaGlobal, 0); }
inline s32 WreckClass_ClearLuaGlobal() { return callVia<s32>(k3_004B1890, game::exe::fn::script::BSP_WreckClass_ClearLuaGlobal, 0); }
inline s32 AllocatorList_TrimAll() { return callVia<s32>(k3_004B46B0, game::exe::fn::other::BSP_AllocatorList_TrimAll, 0); }
inline s32 Game_BuildLocalPlayerUnitLists(Word self) { return callVia<s32>(k3_004C3CB0, game::exe::fn::mission::listLocalUnits, self); }
inline s32 Scene_DeriveShortName(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_004CD7F0, game::exe::fn::other::BSP_Scene_DeriveShortName, self, edx_, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
inline s32 MarkerClasses_ResetLuaTable() { return callVia<s32>(k3_006D74B0, game::exe::fn::script::BSP_MarkerClasses_ResetLuaTable, 0); }
inline s32 BulletClasses_ReloadFromLua() { return callVia<s32>(k3_006E9C50, game::exe::fn::weapons::BSP_BulletClasses_ReloadFromLua, 0); }
inline s32 SoundFrame_ServiceInline() { return callVia<s32>(k3_00735B50, game::exe::fn::sound::BSP_SoundFrame_ServiceInline, 0); }
inline s32 Stationary_ResetLuaClassTable() { return callVia<s32>(k3_0084EB60, game::exe::fn::script::BSP_Stationary_ResetLuaClassTable, 0); }
inline s32 Effects_ClearLuaTable() { return callVia<s32>(k3_00869D20, game::exe::fn::script::BSP_Effects_ClearLuaTable, 0); }
inline s32 VehicleClassRegistry_ClearLuaClassTables() { return callVia<s32>(k3_0095CA70, game::exe::fn::script::BSP_VehicleClassRegistry_ClearLuaClassTables, 0); }
}
}
