#pragma once
#include "hbb6440_types.h"

namespace game::hbb6440 {

namespace exe {
inline s32 function_AAE230(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::shared::fn_BB5EA0, 0, {a1, a2, a3}); }
}
}
