#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h801400_types.h"

namespace game::h801400 {
constexpr u32 kImport_InterlockedDecrement = game::exe::var::imports::interlockedDecrement;   // import
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
inline float& g_F87470 = global<float>(game::exe::var::data::data_F87470);
namespace exe {
inline void Transform_RefreshWorldMatrix(Word self) { callVia<u32>(k3_00B6DB70, game::exe::fn::node::refreshWorld, self); }
inline float Random_UniformFloatRange(Word self, float low, float high) { return callFloatVia(k3_00BD2F10, game::exe::fn::random::between, self, {low, high}); }
inline void RetainedReference_Assign(Word self, Word a1) { callVia<u32>(k3_004845D0, game::exe::fn::effect::keepEffect, self, {a1}); }
inline void PointEffect_StopChildren(Word self) { callVia<u32>(k3_00867B10, game::exe::fn::pointEffect::stopAllParts, self); }
inline Word PointEffect_CreateWithParentMatrix(Word result, Word parent, Word kind, Word matrix) { return callRegistersVia<s32>(k3_008687C0, game::exe::fn::effect::startOnNode, result, parent, {kind, matrix, 1, 0, 0}); }
}
}
