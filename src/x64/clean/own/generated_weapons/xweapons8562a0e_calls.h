// xweapons8562a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons8562a0e_types.h"

namespace game::xweapons8562a0e {
constexpr u32 kTable_TorpedoProjectile = game::exe::vtable::Torpedo;   // table of functions
constexpr u32 kTable_TorpedoProjectile_ = game::exe::vtable::Torpedo_at10;   // table of functions
constexpr u32 kTable_TorpedoProjectile__ = game::exe::vtable::Torpedo_at24;   // table of functions
constexpr u32 kTable_TorpedoProjectile___ = game::exe::vtable::Torpedo_at170;   // table of functions
constexpr u32 kTable_TorpedoProjectile____ = game::exe::vtable::Torpedo_at1E4;   // table of functions
constexpr u32 kTable_TorpedoProjectile_____ = game::exe::vtable::Torpedo_at310;   // table of functions
constexpr u32 kTable_TorpedoProjectile______ = game::exe::vtable::Torpedo_step;   // table of functions
inline s32& g_F89A0C = global<s32>(game::exe::var::planes::lowNumbers);
inline s32& g_F89A10 = global<s32>(game::exe::var::data::endOfFirstUnits);
inline Ref<Object_8>& g_F89A54 = global<Ref<Object_8>>(game::exe::var::data::firstUnitTable);
inline s32& g_F89A60 = global<s32>(game::exe::var::planes::highNumbers);
inline Ref<Object_8>& g_F89AA8 = global<Ref<Object_8>>(game::exe::var::data::secondUnitTable);
namespace exe {
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline s32 ObserverLink_DestroyBase(Word self) { return callVia<s32>(k3_004B7EF0, game::exe::fn::mission::endLink, self); }
inline Observer* Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<Observer*>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline Observer* Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<Observer*>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline s32 BombProjectile_Destruct(Word self) { return callVia<s32>(k3_006E2A20, game::exe::fn::weapons::BSP_BombProjectile_Destruct, self); }
}
}
