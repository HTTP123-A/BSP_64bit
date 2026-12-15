// xships822460e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xships822460e_types.h"

namespace game::xships822460e {
constexpr u32 kImport_InterlockedDecrement = 0xCE2220;   // import
namespace exe {
inline s32 operator_new(Word a1) { return call<s32>(0xBF55BE, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 function_81DB50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x81DB50, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0x81E600, self, {a1, a2, a3, a4}); }
}
}
