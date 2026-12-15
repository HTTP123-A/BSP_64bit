#pragma once
#include "h5cbd90_types.h"

namespace game::h5cbd90 {
inline Ref<RenderService>& g_F8D39C = global<Ref<RenderService>>(0xF8D39C);
namespace exe {
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(0xAA8240, self, {a1}); }
inline s32 RenderService_SetValue224(Word self, Word a1) { return call<s32>(0xB0D0B0, self, {a1}); }
}
}
