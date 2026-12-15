// xphysicsc55a60_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xphysicsc55a60_lc2_types.h"

namespace game::xphysicsc55a60_lc2 {

namespace exe {
inline s32* operator_new(Word a1) { return call<s32*>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline Object_2* malloc(Word a1) { return call<Object_2*>(0xBF9F1A, 0, {a1}); }
inline s32 DynSap_InitializeEndpoint(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0xC4CE60, self, edx_, {a1, a2}); }
}
}
