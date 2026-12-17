// xnetwork7c7a40f_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7c7a40f_types.h"

namespace game::xnetwork7c7a40f {

namespace exe {
inline float Math_ClampFloatByRef(Word self, Word edx_, Word a1) { return callFloatRegistersVia(k3_00415620, game::exe::fn::other::BSP_Math_ClampFloatByRef, self, edx_, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline Object_7* GameTuning_GetSingleton(Word self) { return callVia<Object_7*>(k3_0042E740, game::exe::fn::settings::tuning, self); }
inline IndexBlock* SessionMessage_WriteExtendedHeader(Word self, Word a1) { return callVia<IndexBlock*>(k3_0075B480, game::exe::fn::network::BSP_SessionMessage_WriteExtendedHeader, self, {a1}); }
inline s32 IndexBlock_DecrementAll(Word self) { return callVia<s32>(k3_007B8550, game::exe::fn::other::BSP_IndexBlock_DecrementAll_007b8550, self); }
}
}
