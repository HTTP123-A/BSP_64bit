// xships930520e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships930520e_types.h"

namespace game::xships930520e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline Bad_alloc_std* function_92C060(Word self) { return call<Bad_alloc_std*>(0x92C060, self); }
inline s32 function_92C810(Word self) { return call<s32>(0x92C810, self); }
inline s32 function_92CA60(Word a1, Word a2, Word a3) { return callVia<s32>(k3_0092CA60, 0x92CA60, 0, {a1, a2, a3}); }
inline s32 function_92E170(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x92E170, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_92E500(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x92E500, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_92F010(Word a1, Word a2, Word a3) { return call<s32>(0x92F010, 0, {a1, a2, a3}); }
inline s32 function_92F6E0(Word a1, Word a2, Word a3) { return call<s32>(0x92F6E0, 0, {a1, a2, a3}); }
inline s32 function_92F8D0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x92F8D0, self, {a1, a2, a3}); }
inline s32 function_92FBB0(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x92FBB0, self, {a1, a2, a3}); }
inline s32 function_92FE20(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x92FE20, self, {a1, a2, a3, a4, a5}); }
inline s32 function_92FF20(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x92FF20, self, {a1, a2, a3}); }
inline s32 function_92FF80(Word self) { return callVia<s32>(k3_0092FF80, 0x92FF80, self); }
inline s32 function_9302A0() { return callVia<s32>(k3_009302A0, 0x9302A0, 0); }
inline bool vector20_buy(Word self, Word a1) { return callVia<bool>(k3_00930520, 0x930520, self, {a1}); }
inline s32 function_930780(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00930780, 0x930780, self, {a1, a2, a3, a4}); }
inline UnitController* vector20_assign(Word self, Word a1) { return callVia<UnitController*>(k3_00930F20, 0x930F20, self, {a1}); }
}
}
