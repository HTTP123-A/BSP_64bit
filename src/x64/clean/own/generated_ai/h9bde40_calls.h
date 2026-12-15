#pragma once
#include "h9bde40_types.h"

namespace game::h9bde40 {

namespace exe {
inline s32 Plane_ClearTurboByte(Word self) { return call<s32>(0x7B8A90, self); }
}
}
