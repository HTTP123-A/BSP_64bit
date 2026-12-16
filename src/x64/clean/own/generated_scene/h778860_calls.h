#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h778860_types.h"

namespace game::h778860 {

namespace exe {
inline s32 WeaponDirector_SlotPathObject(Word self, Word a1) { return callVia<s32>(k3_0071BFC0, game::exe::fn::planes::pathOfSlot, self, {a1}); }
}
}
