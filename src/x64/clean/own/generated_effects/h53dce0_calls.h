#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h53dce0_types.h"

namespace game::h53dce0 {
constexpr u32 kTable_FreeCameraEffectEntry = game::exe::var::rdata::rdata_CEDC60;   // table of functions
namespace exe {
inline s32 PointEffect_StopChildren(Word self) { return callVia<s32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
}
}
