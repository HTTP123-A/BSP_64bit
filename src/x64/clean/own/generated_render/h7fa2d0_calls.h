#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7fa2d0_types.h"

namespace game::h7fa2d0 {
inline Ref<Device>& g_F8D394 = global<Ref<Device>>(0xF8D394);
namespace exe {
inline void NoseArt_GetTexturePathRet(Word self, Word result, Word part) { callVia<u32>(k3_007F9F70, 0x7F9F70, self, {result, part}); }
}
}
