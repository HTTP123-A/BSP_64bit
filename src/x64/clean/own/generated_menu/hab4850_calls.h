#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hab4850_types.h"

namespace game::hab4850 {

namespace exe {
inline s32 GuiNamedValueArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_00AB4720, game::exe::fn::hud::BSP_GuiNamedValueArray_Reserve, self, {a1}); }
}
}
