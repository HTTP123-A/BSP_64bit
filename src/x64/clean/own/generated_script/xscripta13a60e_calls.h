// xscripta13a60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta13a60e_types.h"

namespace game::xscripta13a60e {
constexpr u32 kText_aggressiveRatio = game::exe::var::text::aggressiveRatio;   // "aggressiveRatio"
constexpr u32 kText_attackRatio = game::exe::var::text::attackRatio;   // "attackRatio"
constexpr u32 kText_autoGrouping = game::exe::var::text::autoGrouping;   // "autoGrouping"
constexpr u32 kText_capture = game::exe::var::text::capture;   // "[capture]"
constexpr u32 kText_command = game::exe::var::text::command;   // "command"
constexpr u32 kText_commandType = game::exe::var::text::commandType;   // "commandType"
constexpr u32 kText_defend = game::exe::var::text::defend;   // "[defend]"
constexpr u32 kText_leader = game::exe::var::text::leader;   // "leader"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
constexpr u32 kText_members = game::exe::var::text::members;   // "members"
constexpr u32 kText_objectiveMembers = game::exe::var::text::objectiveMembers;   // "objectiveMembers"
constexpr u32 kText_party = game::exe::var::text::party;   // "party"
constexpr u32 kText_playerIndex = game::exe::var::text::playerIndex;   // "playerIndex"
constexpr u32 kText_reconRatio = game::exe::var::text::reconRatio;   // "reconRatio"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
constexpr u32 kText_unitTypes = game::exe::var::text::unitTypes;   // "unitTypes"
inline s32* const table_E0B590 = &global<s32>(game::exe::var::ship::categoryNamed);
inline s32* const table_E0E308 = &global<s32>(game::exe::var::ai::commandNameValue);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline Ref<Object_11>* const table_F8A89C = &global<Ref<Object_11>>(game::exe::var::ai::brainOfValue);
inline s32& g_F8AB6C = global<s32>(game::exe::var::data::data_F8AB6C);
inline u8& g_F8AB70 = global<u8>(game::exe::var::data::data_F8AB70);
inline s32& g_F8AB74 = global<s32>(game::exe::var::data::data_F8AB74);
inline u8& g_F8AB78 = global<u8>(game::exe::var::data::data_F8AB78);
namespace exe {
inline s32 Unit_LossCountingSlot(Word self) { return callVia<s32>(k3_009FFD20, game::exe::fn::mission::lossSlot, self); }
inline s32 AiPlanner_OrderDefendGroup(Word a1, Word a2) { return callVia<s32>(k3_00A1A6D0, game::exe::fn::ai::BSP_AiPlanner_OrderDefendGroup, 0, {a1, a2}); }
inline s32 AiPlanner_OrderCaptureGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A1A720, game::exe::fn::ai::BSP_AiPlanner_OrderCaptureGroup, self, {a1, a2}); }
inline s32 AiPlanner_ClaimGroup(Word self, Word a1) { return callVia<s32>(k3_00A22750, game::exe::fn::ai::BSP_AiPlanner_ClaimGroup, self, {a1}); }
inline s32 AiGroup_IssueDefendPosition(Word self) { return callVia<s32>(k3_00A2BE20, game::exe::fn::other::BSP_AiGroup_IssueDefendPosition, self); }
inline float AiGroup_ReconRatio(Word self) { return callFloatVia(k3_00A2C3D0, game::exe::fn::other::BSP_AiGroup_ReconRatio, self); }
inline s32 AiGroup_AddEntity(Word self, Word a1) { return callVia<s32>(k3_00A2D8E0, game::exe::fn::other::BSP_AiGroup_AddEntity, self, {a1}); }
inline s32 AiGroup_CollectMembersInWorldSet(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2DEF0, game::exe::fn::other::BSP_AiGroup_CollectMembersInWorldSet, self, {a1, a2}); }
inline AiGroup* AiGroup_Construct(Word self, Word a1) { return callVia<AiGroup*>(k3_00A2DFA0, game::exe::fn::aiGroup::construct, self, {a1}); }
inline s32 AiGroup_CountUnitTypes(Word self, Word a1) { return callVia<s32>(k3_00A2E1E0, game::exe::fn::other::BSP_AiGroup_CountUnitTypes, self, {a1}); }
inline s32 AiController_Create() { return callVia<s32>(k3_00A32350, game::exe::fn::hud::BSP_AiController_Create, 0); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline Object_6* LuaObject_GetInteger(Word self) { return callVia<Object_6*>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, game::exe::fn::luaReference::getFloatOrDefault, self, {a1}); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline Object_6* LuaObject_ResultCount(Word self) { return callVia<Object_6*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline Object_6* LuaObject_SetObjectAtIndex(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_00B666C0, game::exe::fn::mission::setValueAtIndex, self, {a1, a2}); }
inline s32 LuaObject_SetCString(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B66790, game::exe::fn::mission::setTextAtName, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, game::exe::fn::lua::setBool, self, {a1, a2}); }
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67460, game::exe::fn::scriptArgs::setField, self, {a1, a2}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return callVia<s32>(k3_00B67580, game::exe::fn::mission::setTableAtName, self, {a1}); }
inline Object_6* LuaObject_SetObject(Word self, Word a1, Word a2) { return callVia<Object_6*>(k3_00B675D0, game::exe::fn::mission::setValueAtName, self, {a1, a2}); }
inline Object_6* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_6*>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return callVia<LuaReference*>(k3_00B67800, game::exe::fn::lua::byName, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_6* free(Word a1) { return call<Object_6*>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline EntityHandleTable* function_BF8417(Word a1) { return callVia<EntityHandleTable*>(k3_00BF8417, game::exe::fn::other::fn_BF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return callVia<SizedStoragePool*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, game::exe::fn::other::BSP_NativeString_DestroyStorage, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, game::exe::fn::nativeString::equalsCStringInsensitive, self, {a1}); }
inline EntityHandleTable* NativeString_ToLong(Word self) { return callVia<EntityHandleTable*>(k3_00425BD0, game::exe::fn::other::BSP_NativeString_ToLong, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return callVia<String*>(k3_00469840, game::exe::fn::other::BSP_NativeString_Substring, self, {a1, a2, a3}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline Object_15* function_4C1630() { return callVia<Object_15*>(k3_004C1630, game::exe::fn::other::fn_4C1630, 0); }
inline s32 EntityHandleTable_Resolve(Word self) { return callVia<s32>(k3_00521E30, game::exe::fn::entity::ofHandle, self); }
inline s32 function_57F4A0(Word self) { return callVia<s32>(k3_0057F4A0, game::exe::fn::other::fn_57F4A0, self); }
inline char* function_5827F0() { return callVia<char*>(k3_005827F0, game::exe::fn::other::fn_5827F0, 0); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0058AD40, game::exe::fn::script::STL_MissionScalarTree_EraseRange_0058ad40, self, {a1, a2, a3, a4, a5}); }
inline Object_6* ObjectHandle_FromLuaTable(Word self) { return callVia<Object_6*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
inline s32 MissionEntity_LuaSelfObject(Word self, Word a1) { return callVia<s32>(k3_00927B40, game::exe::fn::scriptArgs::thisTableOf, self, {a1}); }
}
}
