// xmission6d6170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission6d6170e_types.h"

namespace game::xmission6d6170e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegistersVia<bool>(k3_00694AF0, game::exe::fn::entity::isWatching, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
inline bool Vec3_LexicographicLess(Word a1, Word a2) { return callVia<bool>(k3_006D6170, game::exe::fn::other::BSP_Vec3_LexicographicLess, 0, {a1, a2}); }
inline bool function_6D6650(Word self, Word a1) { return callVia<bool>(k3_006D6650, game::exe::fn::other::fn_6D6650, self, {a1}); }
inline s32 function_6D7020(Word self) { return callVia<s32>(k3_006D7020, game::exe::fn::other::fn_6D7020, self); }
inline Object_3* function_6D7880(Word self, Word a1) { return callVia<Object_3*>(k3_006D7880, game::exe::fn::mission::fn_6D7880, self, {a1}); }
inline s32 function_6D7D20(Word self) { return callVia<s32>(k3_006D7D20, game::exe::fn::other::fn_6D7D20, self); }
inline s32 function_6D7DA0(Word self) { return callVia<s32>(k3_006D7DA0, game::exe::fn::other::fn_6D7DA0, self); }
inline s32 function_6D8700() { return callVia<s32>(k3_006D8700, game::exe::fn::other::fn_6D8700, 0); }
inline s32 function_6D94B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006D94B0, game::exe::fn::mission::fn_6D94B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6D9520(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006D9520, game::exe::fn::shared::fn_6D9520, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6DB970(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_006DB970, game::exe::fn::other::fn_6DB970, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_19>* function_6DBD40(Word self, Word a1) { return callVia<Ref<Object_19>*>(k3_006DBD40, game::exe::fn::other::fn_6DBD40, self, {a1}); }
inline s32 function_6DC760(Word self, Word a1) { return callVia<s32>(k3_006DC760, game::exe::fn::other::fn_6DC760, self, {a1}); }
inline Object_11* function_6DCF50(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_11*>(k3_006DCF50, game::exe::fn::other::fn_6DCF50, self, {a1, a2, a3, a4}); }
inline Object_9* function_6DD590(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_006DD590, game::exe::fn::mission::fn_6DD590, self, {a1, a2}); }
inline Object_16* function_6DDB40(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_16*>(k3_006DDB40, game::exe::fn::other::fn_6DDB40, self, {a1, a2, a3, a4}); }
inline Object_10* function_6DDD00(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_006DDD00, game::exe::fn::mission::fn_6DDD00, self, {a1, a2, a3, a4}); }
inline Object_14* function_6DE000(Word self, Word a1) { return callVia<Object_14*>(k3_006DE000, game::exe::fn::mission::fn_6DE000, self, {a1}); }
}
}
