#pragma once
#include "h454a50_types.h"

namespace game::h454a50 {

namespace exe {
inline float Random_UniformFloatRange(Word self, float low, float high) { return callFloat(0xBD2F10, self, {low, high}); }
}
}
