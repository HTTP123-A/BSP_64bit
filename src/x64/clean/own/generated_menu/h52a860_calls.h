#pragma once
#include "h52a860_types.h"

namespace game::h52a860 {

namespace exe {
inline Object_6* GuiWidget_GetSize(Word self) { return call<Object_6*>(game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline float* GuiWidget_GetResolvedPosition(Word self, Word a1) { return call<float*>(game::exe::fn::widget::place, self, {a1}); }
inline s32 GuiWidget_SetVisibilityRecursive(Word self, Word a1) { return call<s32>(game::exe::fn::hud::BSP_GuiWidget_SetVisibilityRecursive, self, {a1}); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 GuiWidget_SetResolvedPosition(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setPlace, self, {a1}); }
inline s32 GuiText_SetLocalisedSource(Word self, Word ebx_, Word a1, Word a2) { return callWith<s32>(game::exe::fn::widget::setTextSource, {{&Cpu::ecx, self}, {&Cpu::ebx, ebx_}}, {a1, a2}); }
}
}
