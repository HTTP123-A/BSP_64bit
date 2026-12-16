// xscript74d4a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript74d4a0e_types.h"

namespace game::xscript74d4a0e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
constexpr u32 kText_ExplosionEfx = 0xCE44AC;   // "ExplosionEfx"
constexpr u32 kText_Smoke = 0xCE72E4;   // "Smoke"
constexpr u32 kText_Wreck = 0xCEA758;   // "Wreck"
namespace exe {
inline bool LuaObject_IsNil(Word self) { return call<bool>(0xB65FB0, self); }
inline s32 LuaObject_GetInteger(Word self) { return call<s32>(0xB66290, self); }
inline s32 LuaObject_GetString(Word self) { return call<s32>(0xB662B0, self); }
inline bool LuaObject_IsInteger(Word self) { return call<bool>(0xB66A60, self); }
inline s32 LuaObject_Destruct(Word self, Word eax_) { return callWith<s32>(0xB67700, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline char* LuaObject_GetByName(Word self, Word a1, Word a2) { return call<char*>(0xB67800, self, {a1, a2}); }
inline char* SizedStoragePool_ReturnBlock(Word self, Word eax_, Word a1, Word a2, Word a3) { return callWith<char*>(0xBD1510, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline SizedStoragePool* SizedStoragePool_GetSingleton(Word self) { return call<SizedStoragePool*>(0x419CC0, self); }
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32 WreckClass_GetOrCreateActivated(Word self) { return callVia<s32>(k3_004B3F10, 0x4B3F10, self); }
inline Ref<Object_4>* EffectHandle_Acquire(Word self, Word edx_, Word a1) { return callRegistersVia<Ref<Object_4>*>(k3_00870CD0, 0x870CD0, self, edx_, {a1}); }
inline s32 variant_clear(Word self) { return callVia<s32>(k3_00886920, 0x886920, self); }
inline s32 VehicleClass_ReadLuaFields(Word self, Word a1) { return call<s32>(0x960230, self, {a1}); }
}
}
