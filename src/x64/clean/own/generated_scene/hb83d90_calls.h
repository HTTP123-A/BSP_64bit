#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb83d90_types.h"

namespace game::hb83d90 {

namespace exe {
inline s32 SceneRegistry_EraseListEntry(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00B827C0, game::exe::fn::other::BSP_SceneRegistry_EraseListEntry, self, {a1, a2, a3}); }
inline s32 SceneRegistry_ClearAndReset(Word self) { return callVia<s32>(k3_00B83BE0, game::exe::fn::other::BSP_SceneRegistry_ClearAndReset, self); }
}
}
