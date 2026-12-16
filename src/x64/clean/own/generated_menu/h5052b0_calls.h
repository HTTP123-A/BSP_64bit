#pragma once
#include "h5052b0_types.h"

namespace game::h5052b0 {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
