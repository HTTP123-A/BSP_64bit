// xweapons6e2a20e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons6e2a20e_types.h"

namespace game::xweapons6e2a20e {
constexpr u32 kTable_BombProjectile = game::exe::vtable::Bomb;   // table of functions
constexpr u32 kTable_BombProjectile_ = game::exe::vtable::Bomb_at10;   // table of functions
constexpr u32 kTable_BombProjectile__ = game::exe::vtable::Bomb_at24;   // table of functions
constexpr u32 kTable_BombProjectile___ = game::exe::vtable::Bomb_at170;   // table of functions
constexpr u32 kTable_BombProjectile____ = game::exe::vtable::Bomb_at1E4;   // table of functions
constexpr u32 kText_P_n = game::exe::vtable::Bomb_step;   // "P'n"
constexpr u32 kText_p_n = game::exe::vtable::Bomb_at310;   // "p'n"
namespace exe {
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 ProjectileShot_Destruct(Word self) { return callVia<s32>(k3_006E25A0, game::exe::fn::other::BSP_ProjectileShot_Destruct, self); }
inline s32 Gun_SetupFromDescriptor(Word self) { return callVia<s32>(k3_0072E6D0, game::exe::fn::gun::setUp, self); }
inline s32 SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<s32>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return callVia<s32>(k3_0077E380, game::exe::fn::other::BSP_UnitOwnerEntity_Destruct, self); }
inline s32 UnitTickElement_Destruct(Word self) { return callVia<s32>(k3_00875490, game::exe::fn::other::BSP_UnitTickElement_Destruct, self); }
}
}
