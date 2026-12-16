#pragma once
#include "hc386e0_types.h"

namespace game::hc386e0 {

namespace exe {
inline s32 DYN_ConvexHull_FindSupportVertex(Word eax_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::render::DYN_ConvexHull_FindSupportVertex_00C358A0, {{&Cpu::eax, eax_}}, {a1, a2}); }
}
}
