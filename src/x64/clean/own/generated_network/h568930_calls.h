#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h568930_types.h"

namespace game::h568930 {

namespace exe {
inline Object_5* GuiWidget_GetSize(Word self) { return call<Object_5*>(0xAA6740, self); }
inline float* GuiWidget_GetLocalPosition(Word self) { return call<float*>(0xAA67F0, self); }
inline s32 GuiWidget_SetLocalPositionAndBounds(Word self, Word a1) { return call<s32>(0xAA7DC0, self, {a1}); }
inline s32 GuiScroller_SetScrollRange(Word self, Word a1) { return callVia<s32>(k3_006834A0, 0x6834A0, self, {a1}); }
inline s32 GuiScroller_AttachContent(Word self, Word a1) { return callVia<s32>(k3_00683790, 0x683790, self, {a1}); }
}
}
