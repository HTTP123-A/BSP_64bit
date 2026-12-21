#pragma once
#include "../generated_shared_layouts/xlayout688c70e_calls.h"

namespace game::xlayout688c70e::exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
inline s32 function_693830(Word self) { return callVia<s32>(k3_00693830, game::exe::fn::other::fn_693830, self); }
inline s32 function_695940() { return callVia<s32>(k3_00695940, game::exe::fn::scene::fn_695940, 0); }
}
