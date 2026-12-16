// xscripta13a60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta13a60e_types.h"

namespace game::xscripta13a60e {
constexpr u32 kText_aggressiveRatio = 0xD23B6C;   // "aggressiveRatio"
constexpr u32 kText_attackRatio = 0xD23B7C;   // "attackRatio"
constexpr u32 kText_autoGrouping = 0xD230BC;   // "autoGrouping"
constexpr u32 kText_capture = 0xD22CA8;   // "[capture]"
constexpr u32 kText_command = 0xD186C4;   // "command"
constexpr u32 kText_commandType = 0xD22A88;   // "commandType"
constexpr u32 kText_defend = 0xD22C9C;   // "[defend]"
constexpr u32 kText_leader = 0xCFD760;   // "leader"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_members = 0xD230CC;   // "members"
constexpr u32 kText_objectiveMembers = 0xD2309C;   // "objectiveMembers"
constexpr u32 kText_party = 0xD14754;   // "party"
constexpr u32 kText_playerIndex = 0xCF9D28;   // "playerIndex"
constexpr u32 kText_reconRatio = 0xD230B0;   // "reconRatio"
constexpr u32 kText_target = 0xCFD964;   // "target"
constexpr u32 kText_unitTypes = 0xD23090;   // "unitTypes"
inline s32* const table_E0B590 = &global<s32>(0xE0B590);
inline s32* const table_E0E308 = &global<s32>(0xE0E308);
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline Ref<Object_11>* const table_F8A89C = &global<Ref<Object_11>>(0xF8A89C);
inline s32& g_F8AB6C = global<s32>(0xF8AB6C);
inline u8& g_F8AB70 = global<u8>(0xF8AB70);
inline s32& g_F8AB74 = global<s32>(0xF8AB74);
inline u8& g_F8AB78 = global<u8>(0xF8AB78);
namespace exe {
inline s32 Unit_LossCountingSlot(Word self) { return callVia<s32>(k3_009FFD20, 0x9FFD20, self); }
inline s32 AiPlanner_OrderDefendGroup(Word a1, Word a2) { return call<s32>(0xA1A6D0, 0, {a1, a2}); }
inline s32 AiPlanner_OrderCaptureGroup(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A1A720, 0xA1A720, self, {a1, a2}); }
inline s32 AiPlanner_ClaimGroup(Word self, Word a1) { return callVia<s32>(k3_00A22750, 0xA22750, self, {a1}); }
inline s32 AiGroup_IssueDefendPosition(Word self) { return callVia<s32>(k3_00A2BE20, 0xA2BE20, self); }
inline float AiGroup_ReconRatio(Word self) { return callFloatVia(k3_00A2C3D0, 0xA2C3D0, self); }
inline s32 AiGroup_AddEntity(Word self, Word a1) { return callVia<s32>(k3_00A2D8E0, 0xA2D8E0, self, {a1}); }
inline s32 AiGroup_CollectMembersInWorldSet(Word self, Word a1, Word a2) { return call<s32>(0xA2DEF0, self, {a1, a2}); }
inline AiGroup* AiGroup_Construct(Word self, Word a1) { return call<AiGroup*>(0xA2DFA0, self, {a1}); }
inline s32 AiGroup_CountUnitTypes(Word self, Word a1) { return callVia<s32>(k3_00A2E1E0, 0xA2E1E0, self, {a1}); }
inline s32 AiController_Create() { return call<s32>(0xA32350, 0); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline Object_6* LuaObject_GetInteger(Word self) { return call<Object_6*>(0xB66290, self); }
inline float LuaReference_GetFloatOrDefault(Word self, Word a1) { return callFloatVia(k3_00B66330, 0xB66330, self, {a1}); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline Object_6* LuaObject_ResultCount(Word self) { return call<Object_6*>(0xB66400, self); }
inline Object_6* LuaObject_SetObjectAtIndex(Word self, Word a1, Word a2) { return call<Object_6*>(0xB666C0, self, {a1, a2}); }
inline s32 LuaObject_SetCString(Word self, Word a1, Word a2) { return call<s32>(0xB66790, self, {a1, a2}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_SetBoolean(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B673A0, 0xB673A0, self, {a1, a2}); }
inline s32 LuaObject_SetNativeStringInteger(Word self, Word a1, Word a2) { return call<s32>(0xB67460, self, {a1, a2}); }
inline s32 LuaObject_SetNewTable(Word self, Word a1) { return call<s32>(0xB67580, self, {a1}); }
inline Object_6* LuaObject_SetObject(Word self, Word a1, Word a2) { return call<Object_6*>(0xB675D0, self, {a1, a2}); }
inline Object_6* LuaObject_Destruct(Word self, Word eax_) { return callWith<Object_6*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline LuaReference* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<LuaReference*>(0xB67800, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline Object_6* free(Word a1) { return call<Object_6*>(0xBF65AC, 0, {a1}); }
inline EntityHandleTable* function_BF8417(Word a1) { return call<EntityHandleTable*>(0xBF8417, 0, {a1}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_DestroyStorage(Word self) { return callVia<s32>(k3_0041DD20, 0x41DD20, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline u8 NativeString_EqualsCStringInsensitive(Word self, Word a1) { return callVia<u8>(k3_00425850, 0x425850, self, {a1}); }
inline EntityHandleTable* NativeString_ToLong(Word self) { return callVia<EntityHandleTable*>(k3_00425BD0, 0x425BD0, self); }
inline String* NativeString_Substring(Word self, Word a1, Word a2, Word a3) { return call<String*>(0x469840, self, {a1, a2, a3}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, 0x4BCA50, self); }
inline Object_15* function_4C1630() { return call<Object_15*>(0x4C1630, 0); }
inline s32 EntityHandleTable_Resolve(Word self) { return call<s32>(0x521E30, self); }
inline s32 function_57F4A0(Word self) { return call<s32>(0x57F4A0, self); }
inline char* function_5827F0() { return call<char*>(0x5827F0, 0); }
inline s32 STL_MissionScalarTree_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x58AD40, self, {a1, a2, a3, a4, a5}); }
inline Object_6* ObjectHandle_FromLuaTable(Word self) { return callVia<Object_6*>(k3_00888AA0, 0x888AA0, self); }
inline s32 MissionEntity_LuaSelfObject(Word self, Word a1) { return call<s32>(0x927B40, self, {a1}); }
}
}
