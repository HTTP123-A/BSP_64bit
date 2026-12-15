#pragma once
#include "h801400_types.h"

namespace game::h801400 {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(0xE188A8);
inline float& g_F87470 = global<float>(0xF87470);
namespace exe {
inline void Transform_RefreshWorldMatrix(Word self) { call(0xB6DB70, self); }
inline float Random_UniformFloatRange(Word self, float low, float high) { return callFloat(0xBD2F10, self, {low, high}); }
inline void RetainedReference_Assign(Word self, Word a1) { call(0x4845D0, self, {a1}); }
inline void PointEffect_StopChildren(Word self) { call(0x867B10, self); }
inline Word PointEffect_CreateWithParentMatrix(Word result, Word parent, Word kind, Word matrix) { return callRegisters<s32>(0x8687C0, result, parent, {kind, matrix, 1, 0, 0}); }
}
}
