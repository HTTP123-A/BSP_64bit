#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hb35110_types.h"

namespace game::hb35110 {
constexpr u32 kLineBuffer = 0x108D6F8;
namespace exe {
inline s32 vsprintf(Word a1, Word a2, Word list) { return call<s32>(0xC03CEE, 0, {a1, a2, list}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(0x41DD40, self, {a1, a2}); }
}
}
