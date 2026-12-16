// xscript898490e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript898490e_types.h"

namespace game::xscript898490e {
constexpr u32 kTable_LuaBinding = 0xD11138;   // table of functions
constexpr u32 kTable_LuaBinding_ = 0xD11120;   // table of functions
constexpr u32 kTable_LuaBinding__ = 0xD11118;   // table of functions
constexpr u32 kTable_LuaBinding___ = 0xD11114;   // table of functions
constexpr u32 kText_luaMW_ClearThink_failed = 0xD1208C;   // "luaMW_ClearThink failed:"
constexpr u32 kText_luaMW_CreateScript_failed = 0xD120C0;   // "luaMW_CreateScript failed:"
constexpr u32 kText_luaMW_JoinFormation_failed = 0xD12200;   // "luaMW_JoinFormation failed:"
constexpr u32 kText_luaMW_Order_failed = 0xD12298;   // "luaMW_Order failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
constexpr u32 kText_thisTable = 0xCE7494;   // "thisTable"
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
inline float& g_F87574 = global<float>(0xF87574);
inline float& g_F87578 = global<float>(0xF87578);
inline float& g_F8757C = global<float>(0xF8757C);
inline s32& g_F87C70 = global<s32>(0xF87C70);
inline u8& g_F87C74 = global<u8>(0xF87C74);
inline s32& g_F87C80 = global<s32>(0xF87C80);
inline u8& g_F87C84 = global<u8>(0xF87C84);
inline s32& g_F87CD8 = global<s32>(0xF87CD8);
inline u8& g_F87CDC = global<u8>(0xF87CDC);
inline s32& g_F87D00 = global<s32>(0xF87D00);
inline u8& g_F87D04 = global<u8>(0xF87D04);
namespace exe {
inline s32 LuaStateOwner_GetTop(Word self) { return call<s32>(0xB65EB0, self); }
inline CommandRegistry* LuaObject_GetString(Word self) { return call<CommandRegistry*>(0xB662B0, self); }
inline char* LuaObject_PushValue(Word self) { return call<char*>(0xB663D0, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline char* LuaObject_ResultCount(Word self) { return call<char*>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline char* LuaObject_Destruct(Word self, Word eax_) { return callWith<char*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<ObjectHandle*>(0xB677E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByNativeString(Word self, Word a1, Word a2) { return callVia<LuaObject*>(k3_00B678E0, 0xB678E0, self, {a1, a2}); }
inline LuaObject* LuaObject_GetByLiteral(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB67910, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline GameEntity* operator_new(Word a1) { return call<GameEntity*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 NativeString_FromInt(Word self, Word a1) { return call<s32>(0x4260B0, self, {a1}); }
inline char* CommandRegistry_FindByName(Word self) { return callVia<char*>(k3_00467170, 0x467170, self); }
inline s32 Entity_RequestJoinFormation(Word self, Word a1) { return call<s32>(0x77C8D0, self, {a1}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline char* ObjectHandle_FromLuaTable(Word self) { return callVia<char*>(k3_00888AA0, 0x888AA0, self); }
inline char* LuaObject_ReadCommandTarget(Word self, Word edx_) { return callRegistersVia<char*>(k3_0088A810, 0x88A810, self, edx_); }
inline s32 SentityInitNow(Word self, Word edx_) { return callRegistersVia<s32>(k3_00927610, 0x927610, self, edx_); }
inline s32 GameEntity_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_00928630, 0x928630, self, {a1, a2}); }
inline s32 MissionEntity_RegisterLuaScript(Word self, Word ebx_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0x9290A0, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2, a3, a4}); }
}
}
