// xmission6d6170e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission6d6170e_types.h"

namespace game::xmission6d6170e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline bool Observer_IsPairRegistered(Word self, Word edx_) { return callRegisters<bool>(0x694AF0, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
inline bool Vec3_LexicographicLess(Word a1, Word a2) { return callVia<bool>(k3_006D6170, 0x6D6170, 0, {a1, a2}); }
inline bool function_6D6650(Word self, Word a1) { return call<bool>(0x6D6650, self, {a1}); }
inline s32 function_6D7020(Word self) { return call<s32>(0x6D7020, self); }
inline Object_3* function_6D7880(Word self, Word a1) { return callVia<Object_3*>(k3_006D7880, 0x6D7880, self, {a1}); }
inline s32 function_6D7D20(Word self) { return call<s32>(0x6D7D20, self); }
inline s32 function_6D7DA0(Word self) { return call<s32>(0x6D7DA0, self); }
inline s32 function_6D8700() { return call<s32>(0x6D8700, 0); }
inline s32 function_6D94B0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6D94B0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6D9520(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6D9520, self, {a1, a2, a3, a4, a5}); }
inline s32 function_6DB970(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x6DB970, self, {a1, a2, a3, a4, a5}); }
inline Ref<Object_19>* function_6DBD40(Word self, Word a1) { return call<Ref<Object_19>*>(0x6DBD40, self, {a1}); }
inline s32 function_6DC760(Word self, Word a1) { return call<s32>(0x6DC760, self, {a1}); }
inline Object_11* function_6DCF50(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_11*>(0x6DCF50, self, {a1, a2, a3, a4}); }
inline Object_9* function_6DD590(Word self, Word a1, Word a2) { return callVia<Object_9*>(k3_006DD590, 0x6DD590, self, {a1, a2}); }
inline Object_16* function_6DDB40(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_16*>(0x6DDB40, self, {a1, a2, a3, a4}); }
inline Object_10* function_6DDD00(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_10*>(k3_006DDD00, 0x6DDD00, self, {a1, a2, a3, a4}); }
inline Object_14* function_6DE000(Word self, Word a1) { return call<Object_14*>(0x6DE000, self, {a1}); }
}
}
