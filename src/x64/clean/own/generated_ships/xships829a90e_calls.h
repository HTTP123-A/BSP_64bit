// xships829a90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships829a90e_types.h"

namespace game::xships829a90e {

namespace exe {
inline s32 STL_Copy40(Word a1, Word a2, Word a3) { return call<s32>(0x828C30, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward24(Word a1, Word a2, Word a3) { return call<s32>(0x828D60, 0, {a1, a2, a3}); }
inline s32 STL_CopyBackward40(Word a1, Word a2, Word a3) { return call<s32>(0x828DD0, 0, {a1, a2, a3}); }
inline s32 STL_UninitializedFillN24(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x82A280, self, edx_, {a1, a2, a3, a4}); }
}
}
