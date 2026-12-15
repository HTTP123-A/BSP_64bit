#pragma once
#include "h53dce0_types.h"

namespace game::h53dce0 {
constexpr u32 kTable_FreeCameraEffectEntry = 0xCEDC60;   // table of functions
namespace exe {
inline s32 PointEffect_StopChildren(Word self) { return call<s32>(0x867B10, self); }
}
}
