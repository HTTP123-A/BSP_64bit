#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "queue_rows_resize_types.h"

namespace game::render_queue_rows_resize {

namespace exe {
inline void RenderQueueRows_Reserve(Word self, Word a1) { callVia<u32>(k3_00B1DB30, game::exe::fn::render::BSP_RenderQueueRows_Reserve, self, {a1}); }
}
}
