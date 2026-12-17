// xweapons429b00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons429b00e_types.h"

namespace game::xweapons429b00e {

namespace exe {
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, game::exe::fn::other::BSP_BitCursor_ReadBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, game::exe::fn::other::BSP_BitCursor_WriteBits, self, {a1, a2}); }
inline s32 STL_Pod10Range_Copy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_004298F0, game::exe::fn::other::STL_Pod10Range_Copy_004298F0, 0, {a1, a2, a3}); }
inline s32 STL_Pod10Range_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00429CD0, game::exe::fn::app::STL_Pod10Range_UninitializedFillN_00429CD0, self, edx_, {a1, a2, a3, a4}); }
inline Object_5* function_429E50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_5*>(k3_00429E50, game::exe::fn::weapons::fn_429E50, self, {a1, a2, a3, a4, a5}); }
inline Object_5* STL_Pod10Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_0042A0E0, game::exe::fn::other::STL_Pod10Vector_InsertN_0042A0E0, self, {a1, a2, a3, a4}); }
inline Object_5* function_42A380(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_0042A380, game::exe::fn::weapons::fn_42A380, self, {a1, a2, a3, a4}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_006952A0, game::exe::fn::entity::watchEnds, self, edx_); }
}
}
