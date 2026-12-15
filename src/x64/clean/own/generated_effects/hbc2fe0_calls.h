#pragma once
#include "hbc2fe0_types.h"

namespace game::hbc2fe0 {

namespace exe {
inline float CloudPuff_GetSortKey(Word self) { return callFloat(0xBC7AA0, self); }
}
}
