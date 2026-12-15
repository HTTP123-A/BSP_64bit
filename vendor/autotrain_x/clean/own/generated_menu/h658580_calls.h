#pragma once
#include "h658580_types.h"

namespace game::h658580 {
inline Ref<Object_4>& g_E198C4 = global<Ref<Object_4>>(0xE198C4);
namespace exe {
inline Object_3* GuiWidget_GetSize(Word self) { return call<Object_3*>(0xAA6740, self); }
}
}
