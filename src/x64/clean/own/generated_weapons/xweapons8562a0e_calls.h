// xweapons8562a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons8562a0e_types.h"

namespace game::xweapons8562a0e {
constexpr u32 kTable_TorpedoProjectile = 0xD0C3E8;   // table of functions
constexpr u32 kTable_TorpedoProjectile_ = 0xD0C3CC;   // table of functions
constexpr u32 kTable_TorpedoProjectile__ = 0xD0C3C4;   // table of functions
constexpr u32 kTable_TorpedoProjectile___ = 0xD0C3C0;   // table of functions
constexpr u32 kTable_TorpedoProjectile____ = 0xD0C3B8;   // table of functions
constexpr u32 kTable_TorpedoProjectile_____ = 0xD0C378;   // table of functions
constexpr u32 kTable_TorpedoProjectile______ = 0xD0C35C;   // table of functions
inline s32& g_F89A0C = global<s32>(0xF89A0C);
inline s32& g_F89A10 = global<s32>(0xF89A10);
inline Ref<Object_8>& g_F89A54 = global<Ref<Object_8>>(0xF89A54);
inline s32& g_F89A60 = global<s32>(0xF89A60);
inline Ref<Object_8>& g_F89AA8 = global<Ref<Object_8>>(0xF89AA8);
namespace exe {
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, 0x42BCA0, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, 0x4B7EF0, self); }
inline Observer* Observer_RegisterPair(Word self, Word edx_) { return callRegisters<Observer*>(0x694A60, self, edx_); }
inline Observer* Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<Observer*>(0x6952A0, self, edx_); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, 0x6E2A20, self); }
}
}
