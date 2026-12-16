// xmenu45f110e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu45f110e_types.h"

namespace game::xmenu45f110e {
constexpr u32 kTable_length_error_std = 0xD69260;   // table of functions
constexpr u32 kText__4 = 0xCE4EC8;   // "4_"
constexpr u32 kText_collectgarbage_collect = 0xCE4DE0;   // "collectgarbage("collect")"
constexpr u32 kText_luaPrecacheUnits = 0xCE4EDC;   // "luaPrecacheUnits"
constexpr u32 kText_luaStageInit = 0xCE4ECC;   // "luaStageInit"
constexpr u32 kText_luaStageInitMulti = 0xCE4EB4;   // "luaStageInitMulti"
constexpr u32 kText_vector_T_too_long = 0xCE37E0;   // "vector<T> too long"
inline Ref<SceneDatabase>& g_E18680 = global<Ref<SceneDatabase>>(0xE18680);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_13>& g_E198C4 = global<Ref<Object_13>>(0xE198C4);
inline Ref<StreamedDialogManager>& g_F8BBCC = global<Ref<StreamedDialogManager>>(0xF8BBCC);
inline Ref<SoundManager>& g_F8BBD8 = global<Ref<SoundManager>>(0xF8BBD8);
namespace exe {
inline s32 StreamedDialogManager_SetAllPaused(Word self, Word a1) { return callVia<s32>(k3_00A77760, 0xA77760, self, {a1}); }
inline s32 SoundManager_ApplyGlobalLevel(Word self, Word a1) { return callVia<s32>(k3_00A7A440, 0xA7A440, self, {a1}); }
inline bool LuaObject_IsFunction(Word self) { return call<bool>(0xB66200, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67800, self, {a1, a2}); }
inline LuaObject* LuaStateOwner_GetGlobals(Word self, Word a1) { return call<LuaObject*>(0xB67980, self, {a1}); }
inline s32 Scene_BuildQuadTreesForType(Word self) { return call<s32>(0xB72030, self); }
inline s32 FileBlock_Destroy(Word self) { return callVia<s32>(k3_00BDCB30, 0xBDCB30, self); }
inline s32 FileBlock_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00BE0A30, 0xBE0A30, self, {a1, a2}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(0xBF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, 0x408720, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, 0x411700, self, {a1}); }
inline String* NativeString_Assign(Word self, Word a1) { return callVia<String*>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_Concat(Word self, Word a1, Word a2) { return call<s32>(0x4261A0, self, {a1, a2}); }
inline s32 DeviceClassRegistry_ClearLuaClassTables() { return call<s32>(0x4423A0, 0); }
inline s32 PanelOwner_Reset(Word self) { return call<s32>(0x4518B0, self); }
inline s32 MovieTrack_Unparent(Word self, Word a1, Word a2) { return callVia<s32>(k3_00458A70, 0x458A70, self, {a1, a2}); }
inline s32 MovieTrack_SetParent(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x458D50, self, {a1, a2, a3, a4}); }
inline MovieTrack* EngineMovie_FindTrackByEntity(Word self, Word a1) { return callVia<MovieTrack*>(k3_0045C690, 0x45C690, self, {a1}); }
inline s32 SceneRecord_DestroyEightStrings(Word self) { return call<s32>(0x45CFC0, self); }
inline s32 MovieRecord_Assign(Word self, Word a1) { return callVia<s32>(k3_0045D230, 0x45D230, self, {a1}); }
inline s32 Game_CallLuaEntryPointThreadSafe(Word self, Word a1, Word a2) { return callVia<s32>(k3_0045F440, 0x45F440, self, {a1, a2}); }
inline s32 Game_CallLuaEntryPointForced(Word self, Word a1, Word a2) { return callVia<s32>(k3_0045F520, 0x45F520, self, {a1, a2}); }
inline s32 function_45FD40(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x45FD40, self, edx_, {a1, a2, a3, a4}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x460750, self, {a1, a2, a3, a4}); }
inline s32 SceneDatabase_KillPass(Word self) { return call<s32>(0x46B730, self); }
inline s32 function_4708A0() { return call<s32>(0x4708A0, 0); }
inline s32 BuoyClass_ResetLuaTable() { return callVia<s32>(k3_00474200, 0x474200, 0); }
inline s32 CloudClass_ResetLuaTable() { return callVia<s32>(k3_00476410, 0x476410, 0); }
inline s32 PlanePartClass_ClearLuaGlobal() { return callVia<s32>(k3_004A7120, 0x4A7120, 0); }
inline s32 SoldierClass_ClearLuaGlobal() { return callVia<s32>(k3_004AF930, 0x4AF930, 0); }
inline s32 WreckClass_ClearLuaGlobal() { return callVia<s32>(k3_004B1890, 0x4B1890, 0); }
inline s32 AllocatorList_TrimAll() { return callVia<s32>(k3_004B46B0, 0x4B46B0, 0); }
inline s32 Game_BuildLocalPlayerUnitLists(Word self) { return call<s32>(0x4C3CB0, self); }
inline s32 Scene_DeriveShortName(Word self, Word edx_, Word a1) { return callRegisters<s32>(0x4CD7F0, self, edx_, {a1}); }
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, 0x6B8AD0, self, {a1, a2, a3, a4}); }
inline s32 MarkerClasses_ResetLuaTable() { return callVia<s32>(k3_006D74B0, 0x6D74B0, 0); }
inline s32 BulletClasses_ReloadFromLua() { return callVia<s32>(k3_006E9C50, 0x6E9C50, 0); }
inline s32 SoundFrame_ServiceInline() { return callVia<s32>(k3_00735B50, 0x735B50, 0); }
inline s32 Stationary_ResetLuaClassTable() { return callVia<s32>(k3_0084EB60, 0x84EB60, 0); }
inline s32 Effects_ClearLuaTable() { return callVia<s32>(k3_00869D20, 0x869D20, 0); }
inline s32 VehicleClassRegistry_ClearLuaClassTables() { return callVia<s32>(k3_0095CA70, 0x95CA70, 0); }
}
}
