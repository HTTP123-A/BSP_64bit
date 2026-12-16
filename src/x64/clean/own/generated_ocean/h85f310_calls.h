#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h85f310_types.h"

namespace game::h85f310 {
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
namespace exe {
inline WaterMine* operator_new(Word a1) { return call<WaterMine*>(0xBF55BE, 0, {a1}); }
inline void SceneNode_InvalidateSubtreePose(Word self) { call(0x42ED50, self); }
inline void Matrix_OrthonormalizeBasisRows(Word self) { call(0x85DC80, self); }
inline WaterMine* WaterMine_Construct(Word self, Word a1) { return callVia<WaterMine*>(k3_0085E9C0, 0x85E9C0, self, {a1}); }
}
}
