#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha4d0a0_types.h"

namespace game::ha4d0a0 {

namespace exe {
inline s32 MovieTextureBase_ScalarDelete(Word self, Word a1) { return callVia<s32>(k3_00A4D2F0, game::exe::fn::render::BSP_MovieTextureBase_ScalarDelete, self, {a1}); }
}
}
