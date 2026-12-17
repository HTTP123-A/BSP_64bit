#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "dyn_convex_hull_generate_triangles_types.h"

namespace game::ships_dyn_convex_hull_generate_triangles {

namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(game::exe::fn::memory::takeBytes, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 DYN_ConvexHull_CompactVertices(Word eax_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_CompactVertices_00C32510, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline bool DYN_ConvexHull_CleanupPoints(Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegistersVia<bool>(k3_00C35E80, game::exe::fn::ships::DYN_ConvexHull_CleanupPoints_00C35E80, 0, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 DYN_ConvexHull_CollectTriangles(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegistersVia<s32>(k3_00C5D900, game::exe::fn::ships::DYN_ConvexHull_CollectTriangles_00C5D900, self, edx_, {a1, a2, a3}); }
}
}
