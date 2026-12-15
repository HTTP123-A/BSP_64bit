#pragma once
#include "h94db80_types.h"

namespace game::h94db80 {

namespace exe {
inline void Walker_Destroy(Word self) { call(0x94D050, self); }
}
}
