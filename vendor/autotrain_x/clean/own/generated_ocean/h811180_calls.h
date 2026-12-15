#pragma once
#include "h811180_types.h"

namespace game::h811180 {

namespace exe {
inline void Geometry_NormalizeVectorWithFloor(Word self) { call(0x42B260, self); }
}
}
