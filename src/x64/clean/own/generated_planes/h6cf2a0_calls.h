#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h6cf2a0_types.h"

namespace game::h6cf2a0 {
constexpr u32 kTable_MotherShipSite = 0xCF89B4;   // table of functions
constexpr u32 kText_lastLandingTime = 0xCF89D8;   // "lastLandingTime"
constexpr u32 kText_planes = 0xCF8880;   // "planes"
constexpr u32 kText_readyPlane = 0xCF89E8;   // "readyPlane"
namespace exe {
inline s32 FollowObserverMember_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_006CE8A0, 0x6CE8A0, self, {a1}); }
inline void SaveWriter_WriteObserverRef_placed(Word self, Word a1, Word a2, const void* observer) { callPlaced(0x6CEAD0, {{&Cpu::ecx, self}}, {a1, a2}, observer); }
}
}
