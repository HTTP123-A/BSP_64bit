#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha3ff20_types.h"

namespace game::ha3ff20 {

namespace exe {
inline s32 XLiveGetUpdateInformation(Word a1) { return call<s32>(game::exe::fn::ai::XLiveGetUpdateInformation, 0, {a1}); }
inline s32 NativeString_ConstructFromWideLowBytes(Word self, Word a1) { return call<s32>(game::exe::fn::other::BSP_NativeString_ConstructFromWideLowBytes, self, {a1}); }
}
}
