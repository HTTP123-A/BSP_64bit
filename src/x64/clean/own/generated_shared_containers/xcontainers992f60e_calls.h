#pragma once
#include "../generated_shared_layouts/xlayout992f60e_calls.h"

namespace game::xlayout992f60e::exe {
inline s32 function_992FC0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00992FC0, game::exe::fn::network::fn_992FC0, 0, {a1, a2, a3}); }
inline s32 function_9938F0(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_009938F0, game::exe::fn::other::fn_9938F0, self, edx_, {a1, a2, a3, a4}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
}
