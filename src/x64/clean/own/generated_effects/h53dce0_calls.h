#pragma once
#include "h53dce0_types.h"

namespace game::h53dce0 {
constexpr u32 kTable_FreeCameraEffectEntry = game::exe::var::rdata::rdata_CEDC60;   // table of functions
namespace exe {
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(game::exe::fn::pointEffect::stopAllParts, self); }
}
}
