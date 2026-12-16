#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hbdca80_types.h"

namespace game::hbdca80 {

namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 NativeString_Resize(Word self, Word a1, Word a2) { return call<s32>(game::exe::fn::other::BSP_NativeString_Resize, self, {a1, a2}); }
}
}
