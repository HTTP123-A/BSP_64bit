#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h45dca0_types.h"

namespace game::h45dca0 {
constexpr u32 kText_CameraPosition_01 = 0xCE4DA4;   // "CameraPosition 01"
namespace exe {
inline s32 stricmp(Word a1, Word a2) { return call<s32>(0xBF7FBF, 0, {a1, a2}); }
inline Object_4* MovieTrack_CopyName(Word self, Word a1) { return callVia<Object_4*>(k3_0045D840, 0x45D840, self, {a1}); }
}
}
