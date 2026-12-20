#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_powerup_manager_screen_update_powerup_bars_types.h"

namespace game::menu_hud_powerup_manager_screen_update_powerup_bars {
inline Ref<Object_6>& g_E188A8 = owners::game<Ref<Object_6>>();
inline Ref<Object_3>& g_E198C4 = owners::view<Ref<Object_3>>();
inline s32& g_F88C30 = owners::modifiers<s32>();
namespace exe {
inline s32 GuiWidget_SetQuadFloats(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00ABE6E0, game::exe::fn::hud::BSP_GuiWidget_SetQuadFloats, self, {a1, a2, a3, a4}); }
inline PowerupSlotRecord* STL_Map_Subscript(Word self, Word a1) { return callVia<PowerupSlotRecord*>(k3_00617030, game::exe::fn::mission::slotOfClass, self, {a1}); }
inline float PowerupSlotRecord_GetCooldownFraction(Word self) { return callFloatVia(k3_008E4BB0, game::exe::fn::other::BSP_PowerupSlotRecord_GetCooldownFraction, self); }
}
}
