#pragma once
#include "hc58eb0_types.h"

namespace game::hc58eb0 {
constexpr u32 kTable_Shape_Dyn = 0xD7A04C;   // table of functions
constexpr u32 kTable_TriangleShape_Dyn = 0xD7A1B0;   // table of functions
namespace exe {
inline ShapeSource& noSource = global<ShapeSource>(0);
inline bool DYN_GeneralConvex_IntersectComposed(Word self, Word edx_, Word eax_, Word a1, Word a2, Word a3) { return callWith<bool>(0xC53010, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Math_AbsFloat(Word a1) { return callFloat(0x401170, 0, {a1}); }
}
}
