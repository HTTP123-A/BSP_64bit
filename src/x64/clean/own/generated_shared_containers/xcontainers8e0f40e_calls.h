#pragma once
#include "../generated_shared_layouts/xlayout8e0f40e_calls.h"

namespace game::xlayout8e0f40e::exe {
inline s32 STL_Receive28Range_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_008DE660, game::exe::fn::other::STL_Receive28Range_Destroy_008de660, self, edx_, {a1, a2}); }
inline s32 function_8E09C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_008E09C0, game::exe::fn::network::fn_8E09C0, 0, {a1, a2, a3}); }
inline s32 function_8E0CD0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_008E0CD0, game::exe::fn::other::fn_8E0CD0, self, edx_, {a1, a2, a3, a4}); }
}
