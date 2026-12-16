#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha4c940_types.h"

namespace game::ha4c940 {

namespace exe {
inline s32 MovieFileBase_ScalarDelete(Word self, Word a1) { return callVia<s32>(k3_00A4CA00, 0xA4CA00, self, {a1}); }
}
}
