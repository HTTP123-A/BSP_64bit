#pragma once
#include "../generated_shared_layouts/xlayout76e710e_calls.h"

namespace game::xlayout76e710e::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
