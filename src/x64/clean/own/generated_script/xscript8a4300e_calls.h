// xscript8a4300e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8a4300e_types.h"

namespace game::xscript8a4300e {
constexpr u32 kText_luaMW_GetPosition_failed = 0xD13230;   // "luaMW_GetPosition failed:"
constexpr u32 kText_luaMW_PilotRetreat_failed = 0xD12E58;   // "luaMW_PilotRetreat failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<World>& g_E188A8 = global<Ref<World>>(0xE188A8);
inline s32& g_F87F98 = global<s32>(0xF87F98);
inline u8& g_F87F9C = global<u8>(0xF87F9C);
inline s32& g_F88090 = global<s32>(0xF88090);
inline u8& g_F88094 = global<u8>(0xF88094);
namespace exe {
inline EntityPose* LuaObject_ResultCount(Word self) { return call<EntityPose*>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline EntityPose* LuaObject_Destruct(Word self, Word eax_) { return callWith<EntityPose*>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline ObjectHandle* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<ObjectHandle*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_NewTable(Word self, Word a1) { return call<s32>(0xB67930, self, {a1}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline EntityPose* function_12526A3(Word self) { return call<EntityPose*>(0x12526A3, self); }
inline s32 EntityPose_RefreshWorld(Word self, Word eax_) { return callWith<s32>(0x414DB0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline Object_8* World_FindClosestBorderZone(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_8*>(0x4C7730, self, {a1, a2, a3, a4}); }
inline s32 Entity_IssueCommand(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0077D600, 0x77D600, self, {a1, a2, a3}); }
inline EntityPose* ObjectHandle_FromLuaTable(Word self) { return callVia<EntityPose*>(k3_00888AA0, 0x888AA0, self); }
inline s32 LuaObject_SetVector3Fields(Word self, Word edx_) { return callRegisters<s32>(0x88BA30, self, edx_); }
}
}
