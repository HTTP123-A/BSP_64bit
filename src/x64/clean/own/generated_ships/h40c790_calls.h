#pragma once
#include "h40c790_types.h"

namespace game::h40c790 {

namespace exe {
inline s32 DYN_ConvexHull_OrthogonalVector(Word self, Word eax_) { return callWith<s32>(0xC517D0, {{&Cpu::ecx, self}, {&Cpu::eax, eax_}}, {}); }
inline s32 DYN_ConvexHull_FilteredSupportVertex(Word edx_, Word ebx_, Word a1, Word a2) { return callWith<s32>(0x40EF40, {{&Cpu::edx, edx_}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
