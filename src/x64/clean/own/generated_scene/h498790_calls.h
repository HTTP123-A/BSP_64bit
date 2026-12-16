#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h498790_types.h"

namespace game::h498790 {
inline Ref<Object_8>& g_E188A8 = global<Ref<Object_8>>(0xE188A8);
constexpr Matrix kNoChange = {{{1, 0, 0, 0}, {0, 1, 0, 0}, {0, 0, 1, 0}, {0, 0, 0, 1}}};
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 Matrix_Copy4x4X87(Word self, Word a1) { return call<s32>(0x4134F0, self, {a1}); }
inline s32 NumberList_Append(Word self, Word a1) { return call<s32>(0x442190, self, {a1}); }
inline s32 Matrix_SetRotationFromEuler(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x467050, self, {a1, a2, a3}); }
inline s32 WeightedIndex_PickBySeed(Word self, Word edx_) { return callRegisters<s32>(0x480A90, self, edx_); }
inline s32 NumberList_Hash(Word self) { return callVia<s32>(k3_00484660, 0x484660, self); }
}
}
