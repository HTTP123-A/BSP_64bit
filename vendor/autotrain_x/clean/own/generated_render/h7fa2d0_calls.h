#pragma once
#include "h7fa2d0_types.h"

namespace game::h7fa2d0 {
inline Ref<Device>& g_F8D394 = global<Ref<Device>>(0xF8D394);
namespace exe {
inline void NoseArt_GetTexturePathRet(Word self, Word result, Word part) { call(0x7F9F70, self, {result, part}); }
}
}
