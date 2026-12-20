#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_submarine_screen_update_types.h"

namespace game::ships_hud_submarine_screen_update {
inline float& g_E08CB0 = global<float>(game::exe::var::data::data_E08CB0);
inline Ref<EntityPose>& g_E188D8 = owners::playerObject<Ref<EntityPose>>();
inline float& g_E19824 = global<float>(game::exe::var::data::data_E19824);
inline u8& g_E19828 = global<u8>(game::exe::var::data::data_E19828);
namespace exe {
inline s32 EntityPose_RefreshWorld(Word self) { return callVia<s32>(k3_00414DB0, game::exe::fn::entity::refreshWorld, self); }
inline s32 HudSubmarineScreen_PulseAlpha(Word self) { return callVia<s32>(k3_006501A0, game::exe::fn::ships::BSP_HudSubmarineScreen_PulseAlpha, self); }
}
}
