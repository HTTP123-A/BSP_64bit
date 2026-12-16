// xscript8b19a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript8b19a0e_types.h"

namespace game::xscript8b19a0e {
constexpr u32 kText_luaMW_CountdownCancel_failed = 0xD13C14;   // "luaMW_CountdownCancel failed:"
constexpr u32 kText_luakod = 0xD11294;   // "luakod"
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
inline Ref<Object_5>& g_E198C4 = global<Ref<Object_5>>(0xE198C4);
inline s32& g_F88308 = global<s32>(0xF88308);
inline u8& g_F8830C = global<u8>(0xF8830C);
namespace exe {
inline s32 LuaObject_ResultCount(Word self) { return call<s32>(0xB66400, self); }
inline s32 LuaObject_PushFloat(Word self, Word a1) { return call<s32>(0xB66480, self, {a1}); }
inline s32 LuaStateOwner_Close(Word self) { return call<s32>(0xB669A0, self); }
inline s32 LuaStateOwner_ConstructBorrowed(Word self, Word a1) { return call<s32>(0xB66C00, self, {a1}); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 LuaObject_OpenCallFrame(Word self, Word a1) { return call<s32>(0xB679B0, self, {a1}); }
inline s32 SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<s32>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline char* SizedStoragePool_GetSingleton(Word self) { return call<char*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 HudCounters_CancelCountdown(Word self) { return callVia<s32>(k3_0052AB90, 0x52AB90, self); }
inline s32 MissionCountdown_Stop(Word self, Word a1) { return callVia<s32>(k3_007340A0, 0x7340A0, self, {a1}); }
inline s32 Session_BroadcastCountdownStop(Word self) { return callVia<s32>(k3_00770940, 0x770940, self); }
}
}
