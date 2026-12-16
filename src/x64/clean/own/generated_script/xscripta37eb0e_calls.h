// xscripta37eb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta37eb0e_types.h"

namespace game::xscripta37eb0e {
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline s32* const table_E0CD80 = &global<s32>(0xE0CD80);
inline float& g_E0E35C = global<float>(0xE0E35C);
inline s32& g_F8ABAC = global<s32>(0xF8ABAC);
inline u8& g_F8ABB0 = global<u8>(0xF8ABB0);
inline s32& g_F8ABB4 = global<s32>(0xF8ABB4);
inline u8& g_F8ABB8 = global<u8>(0xF8ABB8);
inline s32& g_F8ABBC = global<s32>(0xF8ABBC);
inline u8& g_F8ABC0 = global<u8>(0xF8ABC0);
inline s32& g_F8ABC4 = global<s32>(0xF8ABC4);
inline u8& g_F8ABC8 = global<u8>(0xF8ABC8);
inline s32& g_F8ABCC = global<s32>(0xF8ABCC);
inline u8& g_F8ABD0 = global<u8>(0xF8ABD0);
inline s32& g_F8ABD4 = global<s32>(0xF8ABD4);
inline u8& g_F8ABD8 = global<u8>(0xF8ABD8);
namespace exe {
inline float Ai_TargetWeight(Word self, Word edx_, Word a1, Word a2) { return callFloatRegisters(0xA08460, self, edx_, {a1, a2}); }
inline s32 AiGroup_AddEntity(Word self, Word a1) { return callVia<s32>(k3_00A2D8E0, 0xA2D8E0, self, {a1}); }
inline s32 AiGroup_RemoveEntity(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A2D9D0, 0xA2D9D0, self, {a1, a2}); }
inline AiGroup* AiGroup_Construct(Word self, Word a1) { return call<AiGroup*>(0xA2DFA0, self, {a1}); }
inline s32 Ai_ForcedTargetWeightInsert(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A32500, 0xA32500, self, edx_, {a1}); }
inline s32 AiGlobals_Reload() { return callVia<s32>(k3_00A371C0, 0xA371C0, 0); }
inline s32 LuaObject_Construct(Word self) { return callVia<s32>(k3_00B65F50, 0xB65F50, self); }
inline bool LuaObject_IsString(Word self) { return call<bool>(0xB660A0, self); }
inline bool LuaObject_GetBoolean(Word self) { return call<bool>(0xB66250, self); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline u32 LuaObject_GetString(Word self) { return call<u32>(0xB662B0, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline bool LuaObject_IsUnbound(Word a1) { return callVia<bool>(k3_00B66420, 0xB66420, 0, {a1}); }
inline s32 LuaObject_PushFloat(Word self, Word a1) { return call<s32>(0xB66480, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_IterateFirst(Word self, Word a1, Word a2) { return callVia<s32>(k3_00B67080, 0xB67080, self, {a1, a2}); }
inline s32 LuaObject_IterateNext(Word self, Word a1, Word a2) { return call<s32>(0xB67190, self, {a1, a2}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline u32 SizedStoragePool_AllocateBlock(Word self, Word a1, Word a2) { return call<u32>(0xBD1120, self, {a1, a2}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 strcmp(Word a1, Word a2) { return call<s32>(0xC05920, 0, {a1, a2}); }
inline s32 NativeString_DataOrEmpty(Word self) { return call<s32>(0x419CA0, self); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 function_647A10(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x647A10, self, {a1, a2, a3, a4}); }
inline s32 LuaObject_ReadVector3(Word self, Word edx_) { return callRegistersVia<s32>(k3_00888760, 0x888760, self, edx_); }
inline AiGroup* LuaTable_GetPtrField(Word self) { return callVia<AiGroup*>(k3_00888D20, 0x888D20, self); }
inline s32 VehicleClass_GetOrCreate(Word self, Word edx_, Word ebx_) { return callWith<s32>(0x964790, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {}); }
}
}
