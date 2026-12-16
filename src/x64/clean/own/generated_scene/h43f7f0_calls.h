#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h43f7f0_types.h"

namespace game::h43f7f0 {

namespace exe {
inline bool UnitInstance_ApplyHitRecord(Word self, Word a1) { return call<bool>(game::exe::fn::unitInstance::applyHitRecord, self, {a1}); }
}
}
