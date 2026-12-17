// xships9322f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships9322f0e_types.h"

namespace game::xships9322f0e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_92C750(Word self) { return callVia<s32>(k3_0092C750, game::exe::fn::ships::fn_92C750, self); }
inline s32 function_9301C0() { return callVia<s32>(k3_009301C0, game::exe::fn::ships::fn_9301C0, 0); }
inline s32 function_930CE0(Word self, Word a1) { return callVia<s32>(k3_00930CE0, game::exe::fn::ships::fn_930CE0, self, {a1}); }
inline s32 function_9316F0(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009316F0, game::exe::fn::ships::fn_9316F0, self, edx_, {a1, a2}); }
inline s32 function_931AF0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00931AF0, game::exe::fn::ships::fn_931AF0, 0, {a1, a2, a3}); }
inline s32 uninit_swap_move_vectors(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00931CB0, game::exe::fn::app::uninit_swap_move_vectors_00931cb0, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_9320D0(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_009320D0, game::exe::fn::ships::fn_9320D0, self, {a1, a2, a3}); }
inline s32 function_932190(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00932190, game::exe::fn::other::fn_932190, self, {a1, a2, a3}); }
inline s32 function_9321C0(Word a1, Word a2, Word a3) { return callVia<s32>(k3_009321C0, game::exe::fn::ships::fn_9321C0, 0, {a1, a2, a3}); }
}
}
