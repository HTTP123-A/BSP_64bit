#pragma once
#include "h5cbd90_types.h"

namespace game::h5cbd90 {
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(game::exe::var::ship::updateSubmarine);
namespace exe {
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 RenderService_SetValue224(Word self, Word a1) { return call<s32>(game::exe::fn::render::BSP_RenderService_SetValue224, self, {a1}); }
}
}
