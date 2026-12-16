// xweapons429b00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xweapons429b00e_types.h"

namespace game::xweapons429b00e {

namespace exe {
inline bool BitCursor_ReadBits(Word self, Word a1, Word a2) { return callVia<bool>(k3_00428BB0, 0x428BB0, self, {a1, a2}); }
inline s32 BitCursor_WriteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428F50, 0x428F50, self, {a1, a2}); }
inline s32 STL_Pod10Range_Copy(Word a1, Word a2, Word a3) { return call<s32>(0x4298F0, 0, {a1, a2, a3}); }
inline s32 STL_Pod10Range_UninitializedFillN(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegisters<s32>(0x429CD0, self, edx_, {a1, a2, a3, a4}); }
inline Object_5* function_429E50(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_5*>(k3_00429E50, 0x429E50, self, {a1, a2, a3, a4, a5}); }
inline Object_5* STL_Pod10Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_5*>(0x42A0E0, self, {a1, a2, a3, a4}); }
inline Object_5* function_42A380(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_5*>(k3_0042A380, 0x42A380, self, {a1, a2, a3, a4}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegisters<s32>(0x694A60, self, edx_); }
inline s32 Observer_UnregisterPair(Word self, Word edx_) { return callRegisters<s32>(0x6952A0, self, edx_); }
}
}
