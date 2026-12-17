#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "world_replace_border_bounds_types.h"

namespace game::scene_world_replace_border_bounds {

namespace exe {
inline s32 World_LayoutBorderZoneRecords(Word self) { return callVia<s32>(k3_004C71C0, game::exe::fn::other::BSP_World_LayoutBorderZoneRecords, self); }
}
}
