// xscript89faf0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript89faf0e_types.h"

namespace game::xscript89faf0e {
constexpr u32 kText_luaMW_EntityTurnToEntity_failed = game::exe::var::text::luaMW_EntityTurnToEntity_failed;   // "luaMW_EntityTurnToEntity failed:"
constexpr u32 kText_luaMW_SquadronSetBaseUnsupported_failed = game::exe::var::text::luaMW_SquadronSetBaseUnsupported_failed;   // "luaMW_SquadronSetBaseUnsupported failed:"
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline Ref<Object_11>& g_E188A8 = global<Ref<Object_11>>(game::exe::var::theGame);
inline s32& g_F87E70 = global<s32>(game::exe::var::data::data_F87E70);
inline u8& g_F87E74 = global<u8>(game::exe::var::data::data_F87E74);
inline s32& g_F87EB8 = global<s32>(game::exe::var::data::data_F87EB8);
inline u8& g_F87EBC = global<u8>(game::exe::var::data::data_F87EBC);
namespace exe {
inline u8 LuaObject_GetBoolean(Word self) { return callVia<u8>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline EntityPose* NativeTaggedB6_ReadDword0C(Word self) { return callVia<EntityPose*>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline EntityPose* LuaObject_ResultCount(Word self) { return callVia<EntityPose*>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<ObjectHandle*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 function_C336C0(Word self, Word a1) { return callVia<s32>(k3_00C336C0, game::exe::fn::planes::makePhysicsPose, self, {a1}); }
inline s32 function_C56CF0(Word self, Word a1) { return callVia<s32>(k3_00C56CF0, game::exe::fn::planes::setPhysicsPose, self, {a1}); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(game::exe::fn::entity::refreshWorld, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 AirOpsBlock_PushBackB8List(Word self, Word a1) { return callVia<s32>(k3_006CA730, game::exe::fn::airOpsBlock::pushBackB8List, self, {a1}); }
template <class... A> bool Unit_IsFormationFollower(Word self, A... a) { return callVia<bool>(k3_007788B0, game::exe::fn::unit::isFormationFollower, self, {Word(a)...}); }
inline s32 Session_RouteMessage(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077C2A0, game::exe::fn::message::sendToHost, self, {a1, a2, a3}); }
inline float Vector3_CompassHeading(Word self) { return callFloatVia(k3_007B4E90, game::exe::fn::other::BSP_Vector3_CompassHeading, self); }
inline s32 SessionMessage_ENTITY_RELOCATE_ConstructHeading(Word self, Word a1, Word a2) { return callVia<s32>(k3_007EDEB0, game::exe::fn::place::sendHeading, self, {a1, a2}); }
inline Object_12* UnitInstance_GetPartsObject(Word self) { return callVia<Object_12*>(k3_0080E490, game::exe::fn::unitInstance::getPartsObject, self); }
inline s32 Matrix_OrthonormalizeBasisRows(Word self) { return callVia<s32>(k3_0085DC80, game::exe::fn::math::makeSquare, self); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, game::exe::fn::script::BSP_ObjectHandle_FromLuaTable, self); }
}
}
