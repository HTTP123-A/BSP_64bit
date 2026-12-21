#pragma once
#include "../generated_shared_layouts/xlayout786be0e_calls.h"

namespace game::xlayout786be0e::exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_8* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_8*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_786EB0(Word self, Word a1) { return callVia<s32>(k3_00786EB0, game::exe::fn::other::fn_786EB0, self, {a1}); }
inline Object_8* function_786FE0(Word self) { return callVia<Object_8*>(k3_00786FE0, game::exe::fn::other::fn_786FE0, self); }
inline Object_8* function_787000(Word self) { return callVia<Object_8*>(k3_00787000, game::exe::fn::other::fn_787000, self); }
inline s32 function_7870D0(Word self) { return callVia<s32>(k3_007870D0, game::exe::fn::other::fn_7870D0, self); }
inline s32 function_787210(Word self) { return callVia<s32>(k3_00787210, game::exe::fn::other::fn_787210, self); }
inline s32 function_7875C0(Word self, Word a1) { return callVia<s32>(k3_007875C0, game::exe::fn::other::fn_7875C0, self, {a1}); }
inline s32 function_787790(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00787790, game::exe::fn::network::fn_787790, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_787810(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00787810, game::exe::fn::network::fn_787810, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_787E70(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00787E70, game::exe::fn::other::fn_787E70, 0, {a1, a2, a3}); }
inline s32 function_7880A0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_007880A0, game::exe::fn::network::fn_7880A0, 0, {a1, a2, a3}); }
inline s32 function_788190(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00788190, game::exe::fn::other::fn_788190, self, {a1, a2, a3}); }
inline s32 function_788340(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00788340, game::exe::fn::other::fn_788340, self, {a1, a2, a3}); }
inline s32 function_78A360() { return callVia<s32>(k3_0078A360, game::exe::fn::network::fn_78A360, 0); }
}
