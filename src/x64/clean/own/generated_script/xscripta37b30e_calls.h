// xscripta37b30e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscripta37b30e_types.h"

namespace game::xscripta37b30e {
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline float* const table_F8A8BC = &global<float>(0xF8A8BC);
inline s32& g_F8AB9C = global<s32>(0xF8AB9C);
inline u8& g_F8ABA0 = global<u8>(0xF8ABA0);
inline s32& g_F8ABA4 = global<s32>(0xF8ABA4);
inline u8& g_F8ABA8 = global<u8>(0xF8ABA8);
namespace exe {
inline s32 Ai_EffectiveGameModeIndex() { return callVia<s32>(k3_009FFC80, 0x9FFC80, 0); }
inline s32 AiHintWeight_SetGlobal(Word self, Word a1) { return call<s32>(0xA07F60, self, {a1}); }
inline s32 AiHintWeight_SetForParty(Word self, Word edx_, Word a1) { return callRegistersVia<s32>(k3_00A07F80, 0xA07F80, self, edx_, {a1}); }
inline float LuaObject_GetNumber(Word self) { return callFloat(0xB66270, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 NativeTaggedB6_ReadDword0C(Word self) { return call<s32>(0xB663F0, self); }
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline LuaObject* LuaObject_ArgumentAt(Word self, Word a1, Word a2) { return call<LuaObject*>(0xB677E0, self, {a1, a2}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline AiHintWeight* LuaTable_GetPtrField(Word self) { return callVia<AiHintWeight*>(k3_00888D20, 0x888D20, self); }
}
}
