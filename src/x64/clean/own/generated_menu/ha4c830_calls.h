#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha4c830_types.h"

namespace game::ha4c830 {

namespace exe {
inline s32 MovieDecoder_PrepareFrame(Word self) { return callVia<s32>(k3_00A4D140, game::exe::fn::app::BSP_MovieDecoder_PrepareFrame, self); }
}
}
