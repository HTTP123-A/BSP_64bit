#pragma once
#include "../lanec_shared_layouts/xlayout6e8320_calls.h"

namespace game::xlayout6e8320::exe {
inline s32 PointerVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_006E8150, game::exe::fn::other::BSP_PointerVector_Reserve_006e8150, self, {a1}); }
}
