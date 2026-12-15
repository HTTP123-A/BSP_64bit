#pragma once
#include "hb8b980_types.h"

namespace game::hb8b980 {

namespace exe {
inline Buffer* Geometry_GetVertexStream(Word self, Word a1) { return call<Buffer*>(0xB73260, self, {a1}); }
}
}
