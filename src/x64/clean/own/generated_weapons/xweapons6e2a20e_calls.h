// xweapons6e2a20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e2a20e_types.h"

namespace game::xweapons6e2a20e {
constexpr u32 kTable_BombProjectile = 0xCF9438;   // table of functions
constexpr u32 kTable_BombProjectile_ = 0xCF941C;   // table of functions
constexpr u32 kTable_BombProjectile__ = 0xCF9414;   // table of functions
constexpr u32 kTable_BombProjectile___ = 0xCF9410;   // table of functions
constexpr u32 kTable_BombProjectile____ = 0xCF9408;   // table of functions
constexpr u32 kText_P_n = 0xCF93F0;   // "P'n"
constexpr u32 kText_p_n = 0xCF95E0;   // "p'n"
namespace exe {
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429090, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 ProjectileShot_Destruct(Word self) { return call<s32>(0x6E25A0, self); }
inline s32 Gun_SetupFromDescriptor(Word self) { return call<s32>(0x72E6D0, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, 0x75B480, self, {a1}); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return call<s32>(0x77E380, self); }
inline s32 UnitTickElement_Destruct(Word self) { return call<s32>(0x875490, self); }
}
}
