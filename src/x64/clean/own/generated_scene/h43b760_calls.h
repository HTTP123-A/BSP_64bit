#pragma once
#include "h43b760_types.h"

namespace game::h43b760 {

namespace exe {
inline u8 function_BF924E(Word a1) { return call<u8>(game::exe::fn::other::fn_BF924E, 0, {a1}); }
}
}
