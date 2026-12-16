// xships931cb0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships931cb0e_types.h"

namespace game::xships931cb0e {

namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 function_930CE0(Word self, Word a1) { return callVia<s32>(k3_00930CE0, 0x930CE0, self, {a1}); }
inline s32 uninit_fill_n_vectors(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x931B70, self, edx_, {a1, a2, a3, a4}); }
inline s32 function_931D90(Word a1, Word a2, Word a3) { return call<s32>(0x931D90, 0, {a1, a2, a3}); }
}
}
