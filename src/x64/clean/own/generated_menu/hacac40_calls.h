#pragma once
#include "hacac40_types.h"

namespace game::hacac40 {

namespace exe {
inline s32 function_AAE230(Word a1, Word a2, Word a3) { return call<s32>(game::exe::fn::shared::fn_ACAA10, 0, {a1, a2, a3}); }
}
}
