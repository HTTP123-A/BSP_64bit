#pragma once
#include "h9a75c0_types.h"

namespace game::h9a75c0 {

namespace exe {
inline float Random_UniformFloatRange(Word self, Word a1, Word a2) { return callFloat(game::exe::fn::random::between, self, {a1, a2}); }
}
}
