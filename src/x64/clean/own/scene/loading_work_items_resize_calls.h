#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "loading_work_items_resize_types.h"

namespace game::scene_loading_work_items_resize {

namespace exe {
inline s32 ReserveNativeLoadingWorkItems(Word self, Word a1) { return callVia<s32>(k3_005018A0, game::exe::fn::other::BSP_ReserveNativeLoadingWorkItems, self, {a1}); }
}
}
