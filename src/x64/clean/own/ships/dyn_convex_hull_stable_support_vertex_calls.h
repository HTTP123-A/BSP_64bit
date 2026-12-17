#pragma once
#include "dyn_convex_hull_stable_support_vertex_types.h"

namespace game::ships_dyn_convex_hull_stable_support_vertex {

namespace exe {
inline s32 DYN_ConvexHull_OrthogonalVector(Word self, Word eax_) { return callWith<s32>(game::exe::fn::ships::DYN_ConvexHull_OrthogonalVector_00C517D0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 DYN_ConvexHull_FilteredSupportVertex(Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::render::DYN_ConvexHull_FilteredSupportVertex_0040EF40, {{&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
