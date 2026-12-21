#pragma once
#include "../generated_shared_layouts/xlayout4bb8a0e_calls.h"

namespace game::xlayout4bb8a0e::exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
