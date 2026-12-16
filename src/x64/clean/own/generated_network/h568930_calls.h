#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h568930_types.h"

namespace game::h568930 {

namespace exe {
inline Object_5* GuiWidget_GetSize(Word self) { return call<Object_5*>(game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
inline float* GuiWidget_GetLocalPosition(Word self) { return call<float*>(game::exe::fn::hud::BSP_GuiWidget_GetLocalPosition, self); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(game::exe::fn::widget::setLocalPlace, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, game::exe::fn::hud::BSP_GuiScroller_SetScrollRange, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, game::exe::fn::hud::BSP_GuiScroller_AttachContent, self, {a1}); }
}
}
