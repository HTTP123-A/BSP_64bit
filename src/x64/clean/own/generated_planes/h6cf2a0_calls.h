#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6cf2a0_types.h"

namespace game::h6cf2a0 {
constexpr u32 kTable_MotherShipSite = game::exe::vtable::Watcher;   // table of functions
constexpr u32 kText_lastLandingTime = game::exe::var::text::lastLandingTime;   // "lastLandingTime"
constexpr u32 kText_planes = game::exe::var::text::planes;   // "planes"
constexpr u32 kText_readyPlane = game::exe::var::text::readyPlane;   // "readyPlane"
namespace exe {
inline s32 FollowObserverMember_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_006CE8A0, game::exe::fn::other::BSP_FollowObserverMember_CopyConstruct, self, {a1}); }
inline void SaveWriter_WriteObserverRef_placed(Word self, Word a1, Word a2, const void* observer) { callPlaced(game::exe::fn::other::BSP_SaveWriter_WriteObserverRef, {{&Cpu::ecx, self}}, {a1, a2}, observer); }
}
}
