#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "device_relay_hit_types.h"

namespace game::scene_device_relay_hit {

namespace exe {
inline bool UnitInstance_ApplyHitRecord(Word self, Word a1) { return call<bool>(game::exe::fn::unitInstance::applyHitRecord, self, {a1}); }
}
}
