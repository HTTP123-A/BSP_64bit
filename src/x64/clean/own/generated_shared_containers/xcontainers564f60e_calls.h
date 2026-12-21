#pragma once
#include "../generated_shared_layouts/xlayout564f60e_calls.h"

namespace game::xlayout564f60e::exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
}
