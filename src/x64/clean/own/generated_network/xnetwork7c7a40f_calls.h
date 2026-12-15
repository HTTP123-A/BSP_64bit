// xnetwork7c7a40f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetwork7c7a40f_types.h"

namespace game::xnetwork7c7a40f {

namespace exe {
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegisters(0x415620, self, edx_, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return call<s32>(0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x4295C0, self, {a1, a2, a3, a4, a5}); }
inline Object_7* GameTuning_GetSingleton(Word self) { return call<Object_7*>(0x42E740, self); }
inline IndexBlock* SessionMessage_WriteExtendedHeader(Word self, Word a1) { return call<IndexBlock*>(0x75B480, self, {a1}); }
inline s32 IndexBlock_DecrementAll(Word self) { return call<s32>(0x7B8550, self); }
}
}
