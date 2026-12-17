#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb8b980_types.h"

namespace game::hb8b980 {

namespace exe {
inline Buffer* Geometry_GetVertexStream(Word self, Word a1) { return callVia<Buffer*>(k3_00B73260, game::exe::fn::effects::vertexStream, self, {a1}); }
}
}
