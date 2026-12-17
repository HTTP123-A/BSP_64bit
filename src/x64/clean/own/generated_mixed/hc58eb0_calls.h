#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hc58eb0_types.h"

namespace game::hc58eb0 {
constexpr u32 kTable_Shape_Dyn = game::exe::vtable::HullBase;   // table of functions
constexpr u32 kTable_TriangleShape_Dyn = game::exe::var::rdata::rdata_D7A1B0;   // table of functions
namespace exe {
inline ShapeSource& noSource = global<ShapeSource>(0);
inline bool DYN_GeneralConvex_IntersectComposed(Word self, Word edx_, Word eax_, Word a1, Word a2, Word a3) { return callWith<bool>(game::exe::fn::dyn::generalConvexIntersectComposed, {{&Cpu::ecx, self}, {&Cpu::edx, edx_}, {&Cpu::eax, eax_}}, {a1, a2, a3}); }
inline float Math_AbsFloat(Word a1) { return callFloatVia(k3_00401170, game::exe::fn::other::BSP_Math_AbsFloat, 0, {a1}); }
}
}
