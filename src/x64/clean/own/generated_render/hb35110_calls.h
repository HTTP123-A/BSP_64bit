#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb35110_types.h"

namespace game::hb35110 {
constexpr u32 kLineBuffer = game::exe::var::data::data_108D6F8;
namespace exe {
inline s32 vsprintf(Word a1, Word a2, Word list) { return call<s32>(game::exe::fn::other::fn_C03CEE, 0, {a1, a2, list}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return callVia<s32>(k3_0041DD40, game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
