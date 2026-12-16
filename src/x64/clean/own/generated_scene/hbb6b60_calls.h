#pragma once
#include "hbb6b60_types.h"

namespace game::hbb6b60 {

namespace exe {
inline s32 function_AAE2A0(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::shared::fn_BB6800, 0, {a1, a2, a3}); }
}
}
