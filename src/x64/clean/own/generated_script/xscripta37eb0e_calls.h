// xscripta37eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta37eb0e_types.h"

namespace game::xscripta37eb0e {
constexpr u32 kText_luakod = game::exe::var::text::luakod;   // "luakod"
inline s32* const table_E0CD80 = &global<s32>(game::exe::var::data::data_E0CD80);
inline float& g_E0E35C = global<float>(game::exe::var::ai::weightMul);
inline s32& g_F8ABAC = global<s32>(game::exe::var::data::data_F8ABAC);
inline u8& g_F8ABB0 = global<u8>(game::exe::var::data::data_F8ABB0);
inline s32& g_F8ABB4 = global<s32>(game::exe::var::data::data_F8ABB4);
inline u8& g_F8ABB8 = global<u8>(game::exe::var::data::data_F8ABB8);
inline s32& g_F8ABBC = global<s32>(game::exe::var::data::data_F8ABBC);
inline u8& g_F8ABC0 = global<u8>(game::exe::var::data::data_F8ABC0);
inline s32& g_F8ABC4 = global<s32>(game::exe::var::data::data_F8ABC4);
inline u8& g_F8ABC8 = global<u8>(game::exe::var::data::data_F8ABC8);
inline s32& g_F8ABCC = global<s32>(game::exe::var::data::data_F8ABCC);
inline u8& g_F8ABD0 = global<u8>(game::exe::var::data::data_F8ABD0);
inline s32& g_F8ABD4 = global<s32>(game::exe::var::data::data_F8ABD4);
inline u8& g_F8ABD8 = global<u8>(game::exe::var::data::data_F8ABD8);
namespace exe {
inline float Ai_TargetWeight(Word self, Word edx_, Word a1, Word a2) { return callFloatRegistersVia(k3_00A08460, game::exe::fn::ai::targetWeight, self, edx_, {a1, a2}); }
inline s32 AiGroup_AddEntity(Word self, Word a1) { return callVia<s32>(k3_00A2D8E0, game::exe::fn::other::BSP_AiGroup_AddEntity, self, {a1}); }
inline s32 AiGroup_RemoveEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2D9D0, game::exe::fn::other::BSP_AiGroup_RemoveEntity, self, {a1, a2}); }
inline AiGroup* AiGroup_Construct(Word self, Word a1) { return callVia<AiGroup*>(k3_00A2DFA0, game::exe::fn::aiGroup::construct, self, {a1}); }
inline s32 Ai_ForcedTargetWeightInsert(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A32500, game::exe::fn::ai::BSP_Ai_ForcedTargetWeightInsert, self, edx_, {a1}); }
inline s32 AiGlobals_Reload() { return callVia<s32>(k3_00A371C0, game::exe::fn::other::BSP_AiGlobals_Reload, 0); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, game::exe::fn::luaObject::construct, self); }
inline bool LuaObject_IsString(Word self) { return callVia<bool>(k3_00B660A0, game::exe::fn::script::BSP_LuaObject_IsString, self); }
inline bool LuaObject_GetBoolean(Word self) { return callVia<bool>(k3_00B66250, game::exe::fn::mission::yesNo, self); }
inline float LuaObject_GetNumber(Word self) { return callFloatVia(k3_00B66270, game::exe::fn::scriptArgs::toNumber, self); }
inline s32 LuaObject_GetInteger(Word self) { return callVia<s32>(k3_00B66290, game::exe::fn::scriptArgs::toInteger, self); }
inline u32 LuaObject_GetString(Word self) { return callVia<u32>(k3_00B662B0, game::exe::fn::lua::text, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return callVia<s32>(k3_00B663F0, game::exe::fn::other::BSP_NativeTaggedB6_ReadDword0C_00b663f0, self); }
inline s32 LuaObject_ResultCount(Word self) { return callVia<s32>(k3_00B66400, game::exe::fn::script::BSP_LuaObject_ResultCount, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, game::exe::fn::mission::pairsOver, 0, {a1}); }
inline s32 LuaObject_PushFloat(Word self, Word a1) { return callVia<s32>(k3_00B66480, game::exe::fn::script::BSP_LuaObject_PushFloat, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return callVia<s32>(k3_00B669A0, game::exe::fn::mission::endScripts, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return callVia<s32>(k3_00B66C00, game::exe::fn::script::BSP_LuaStateOwner_ConstructBorrowed, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, game::exe::fn::mission::firstPair, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67190, game::exe::fn::mission::nextPair, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(game::exe::fn::lua::end, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B677E0, game::exe::fn::scriptArgs::argument, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return callVia<s32>(k3_00B679B0, game::exe::fn::script::BSP_LuaObject_OpenCallFrame, self, {a1}); }
inline u32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return callVia<u32>(k3_00BD1120, game::exe::fn::other::BSP_SizedStoragePool_AllocateBlock, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(game::exe::fn::other::BSP_SizedStoragePool_ReturnBlock, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 strcmp(Word a1, Word a2) { return callVia<s32>(k3_00C05920, game::exe::fn::other::strcmp, 0, {a1, a2}); }
inline s32 NativeString_DataOrEmpty(Word self) { return callVia<s32>(k3_00419CA0, game::exe::fn::other::BSP_NativeString_DataOrEmpty, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return callVia<char*>(k3_00419CC0, game::exe::fn::app::BSP_SizedStoragePool_GetSingleton, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32 function_647A10(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00647A10, game::exe::fn::other::fn_647A10, self, {a1, a2, a3, a4}); }
inline s32 LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<s32>(k3_00888760, game::exe::fn::script::BSP_LuaObject_ReadVector3, self, edx_); }
inline AiGroup* LuaTable_GetPtrField(Word self) { return callVia<AiGroup*>(k3_00888D20, game::exe::fn::script::BSP_LuaTable_GetPtrField, self); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(game::exe::fn::unitClass::byNumber, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
