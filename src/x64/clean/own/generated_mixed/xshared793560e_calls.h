// xshared793560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xshared793560e_types.h"

namespace game::xshared793560e {
constexpr u32 kTable_KeyframeEvent = game::exe::vtable::UnitsEvent;   // table of functions
constexpr u32 kTable_NetPath = game::exe::var::rdata::rdata_D054B4;   // table of functions
constexpr u32 kTable_NetPath_ = game::exe::var::rdata::rdata_D054AC;   // table of functions
constexpr u32 kTable_NetPath__ = game::exe::var::rdata::rdata_D054A8;   // table of functions
constexpr u32 kTable_NetPath___ = game::exe::var::rdata::rdata_D054A0;   // table of functions
constexpr u32 kTable_NetPath____ = game::exe::var::rdata::rdata_D0546C;   // table of functions
constexpr u32 kText_P4 = game::exe::var::rdata::rdata_D054D0;   // "P4{"
constexpr u32 kText_Paratrooper = game::exe::var::text::Paratrooper;   // "Paratrooper"
constexpr u32 kText_x = game::exe::var::scene::textX;   // " "{"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return callVia<s32>(k3_0042BCA0, game::exe::fn::ai::BSP_TargetObserver_Destruct, self); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return callVia<s32>(k3_0077E380, game::exe::fn::other::BSP_UnitOwnerEntity_Destruct, self); }
inline s32 HudMovieCamera_Destruct(Word self) { return callVia<s32>(k3_0079A260, game::exe::fn::camera::BSP_HudMovieCamera_Destruct, self); }
inline s32 Point3PtrArray_Destruct(Word self) { return callVia<s32>(k3_007B1A80, game::exe::fn::point3PtrArray::destruct, self); }
}
}
