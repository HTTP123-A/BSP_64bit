#pragma once
#include "engine.h"
#include <span>

namespace game::planes {
std::span<const Vec3> engineMounts(void* planeClass);
void stopEngineEffect(Counted<CountedObject>& effect);
}
