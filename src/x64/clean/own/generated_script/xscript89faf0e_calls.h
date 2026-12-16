// xscript89faf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript89faf0e_types.h"

namespace game::xscript89faf0e {
constexpr u32 kText_luaMW_EntityTurnToEntity_failed = 0xD12A24;   // "luaMW_EntityTurnToEntity failed:"
constexpr u32 kText_luaMW_SquadronSetBaseUnsupported_failed = 0xD12898;   // "luaMW_SquadronSetBaseUnsupported failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(0xE188A8);
inline s32& g_F87E70 = global<s32>(0xF87E70);
inline u8& g_F87E74 = global<u8>(0xF87E74);
inline s32& g_F87EB8 = global<s32>(0xF87EB8);
inline u8& g_F87EBC = global<u8>(0xF87EBC);
namespace exe {
inline u8 LuaObject_GetBoolean(Word self) { return call<u8>(0xB66250, self); }
inline EntityPose* NativeTaggedB6_ReadDword0C(Word self) { return call<EntityPose*>(0xB663F0, self); }
inline EntityPose* LuaObject_ResultCount(Word self) { return call<EntityPose*>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<ObjectHandle*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, 0xC336C0, self, {a1}); }
inline s32 function_C56CF0(Word self, Word a1) { return callVia<s32>(k3_00C56CF0, 0xC56CF0, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 AirOpsBlock_PushBackB8List(Word self, Word a1) { return callVia<s32>(k3_006CA730, 0x6CA730, self, {a1}); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return call<bool>(0x7788B0, self, {Word(a)...}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x77C2A0, self, {a1, a2, a3}); }
inline float Vector3_CompassHeading(Word self) { return callFloatVia(k3_007B4E90, 0x7B4E90, self); }
inline s32 SessionMessage_ENTITY_RELOCATE_ConstructHeading(Word self, Word a1, Word a2) { return callVia<s32>(k3_007EDEB0, 0x7EDEB0, self, {a1, a2}); }
inline Object_12* UnitInstance_GetPartsObject(Word self) { return call<Object_12*>(0x80E490, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return call<s32>(0x85DC80, self); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, 0x888AA0, self); }
}
}
