#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "hud_counter_layout_countdown_types.h"

namespace game::menu_hud_counter_layout_countdown {

namespace exe {
inline Object_6* GuiWidget_GetSize(Word self) { return callVia<Object_6*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return callVia<float*>(k3_00AA6750, game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetVisibilityRecursive(Word self, Word a1) { return callVia<s32>(k3_00AA6820, game::exe::fn::hud::BSP_GuiWidget_SetVisibilityRecursive, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return callVia<s32>(k3_00AA7DC0, game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return callVia<s32>(k3_00AA8240, game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
