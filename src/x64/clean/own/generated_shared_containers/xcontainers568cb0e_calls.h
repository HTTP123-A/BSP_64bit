#pragma once
#include "../generated_shared_layouts/xlayout568cb0e_calls.h"

namespace game::xlayout568cb0e::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_BF672C(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF672C, game::exe::fn::other::fn_BF672C, 0, {a1, a2, a3, a4}); }
inline Object_23* function_567EE0(Word self) { return callVia<Object_23*>(k3_00567EE0, game::exe::fn::text::allocateWideCharacters, self); }
}
