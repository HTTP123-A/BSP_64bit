#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "nose_art_load_textures_types.h"

namespace game::render_nose_art_load_textures {
inline Ref<Device>& g_F8D394 = owners::renderer<Ref<Device>>();
namespace exe {
inline void NoseArt_GetTexturePathRet(Word self, Word result, Word part) { callVia<u32>(k3_007F9F70, game::exe::fn::render::BSP_NoseArt_GetTexturePathRet, self, {result, part}); }
}
}
