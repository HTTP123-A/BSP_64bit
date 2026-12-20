#pragma once
#include "../shared/owners.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_engine_movie_screen_update_black_bars_types.h"

namespace game::menu_hud_engine_movie_screen_update_black_bars {
inline Ref<RenderService>& g_F8D39C = owners::renderService<Ref<RenderService>>();
namespace exe {
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 RenderService_SetValue224(Word self, Word a1) { return callVia<s32>(k3_00B0D0B0, game::exe::fn::render::BSP_RenderService_SetValue224, self, {a1}); }
}
}
