// xmission97e2f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission97e2f0e_types.h"

namespace game::xmission97e2f0e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 function_492A00(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00492A00, game::exe::fn::other::fn_492A00, self, {a1, a2, a3, a4, a5}); }
inline s32 function_979F90(Word self) { return callVia<s32>(k3_00979F90, game::exe::fn::mission::fn_979F90, self); }
inline s32 function_97E2F0(Word self, Word a1) { return callVia<s32>(k3_0097E2F0, game::exe::fn::mission::fn_97E2F0, self, {a1}); }
inline s32 function_97EE80(Word self, Word a1) { return callVia<s32>(k3_0097EE80, game::exe::fn::mission::fn_97EE80, self, {a1}); }
}
}
