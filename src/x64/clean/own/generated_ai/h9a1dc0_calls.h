#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h9a1dc0_types.h"

namespace game::h9a1dc0 {
constexpr u32 kTable_BotApproachCloseToShip = game::exe::var::rdata::rdata_D1F470;   // table of functions
constexpr u32 kTable_LandStateObserverVector = game::exe::var::rdata::rdata_CF5C94;   // table of functions
constexpr u32 kText_beginDist = game::exe::var::text::beginDist;   // "beginDist"
constexpr u32 kText_dropOrdnance = game::exe::var::text::dropOrdnance;   // "dropOrdnance"
constexpr u32 kText_shipName = game::exe::var::text::shipName;   // "shipName"
namespace exe {
inline s32 BotApproach_ConstructSpeedReference(Word self, Word a1, Word a2) { return callVia<s32>(k3_009F9CE0, game::exe::fn::other::BSP_BotApproach_ConstructSpeedReference, self, {a1, a2}); }
inline Object_6* GameTuning_GetSingleton(Word self) { return callVia<Object_6*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
}
}
