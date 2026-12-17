#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h658580_types.h"

namespace game::h658580 {
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(game::exe::var::view);
namespace exe {
inline Object_3* GuiWidget_GetSize(Word self) { return callVia<Object_3*>(k3_00AA6740, game::exe::fn::hud::BSP_GuiWidget_GetSize, self); }
}
}
