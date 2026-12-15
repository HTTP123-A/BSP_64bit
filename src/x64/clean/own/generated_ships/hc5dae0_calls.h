#pragma once
#include "hc5dae0_types.h"

namespace game::hc5dae0 {

namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 DYN_ConvexHull_CompactVertices(Word eax_, Word esi_, Word a1, Word a2, Word a3, Word a4) { return callWith<s32>(0xC32510, {{&Cpu::eax, eax_}, {&Cpu::esi, esi_}}, {a1, a2, a3, a4}); }
inline bool DYN_ConvexHull_CleanupPoints(Word edx_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callRegisters<bool>(0xC35E80, 0, edx_, {a1, a2, a3, a4, a5, a6}); }
inline s32 DYN_ConvexHull_CollectTriangles(Word self, Word edx_, Word a1, Word a2, Word a3) { return callRegisters<s32>(0xC5D900, self, edx_, {a1, a2, a3}); }
}
}
