#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_support_manager_screen_world_to_map_types.h"

namespace game::menu_hud_support_manager_screen_world_to_map {
inline Ref<Object_4>& g_E198C4 = owners::view<Ref<Object_4>>();
namespace exe {
inline Object_3* GuiWidget_GetSize(Word self) { return callVia<Object_3*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
}
}
