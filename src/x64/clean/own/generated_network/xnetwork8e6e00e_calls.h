// xnetwork8e6e00e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8e6e00e_types.h"

namespace game::xnetwork8e6e00e {
constexpr u32 kText_Yv = game::exe::var::text::Yv;   // " Yv"
constexpr u32 kText__0Xv = game::exe::vtable::MessagePowerup;   // "0Xv"
namespace exe {
inline Vec3* function_C31F20(Word self, Word a1) { return callVia<Vec3*>(k3_00C31F20, game::exe::fn::ships::fn_C31F20, self, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadByteLengthString(Word self, Word a1) { return callVia<s32>(k3_00428DF0, game::exe::fn::other::BSP_BitCursor_ReadByteLengthString, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteByteLengthString(Word self, Word a1) { return callVia<s32>(k3_004290D0, game::exe::fn::other::BSP_BitCursor_WriteByteLengthString, self, {a1}); }
inline s32 BitCursor_ReadNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004293F0, game::exe::fn::reader::float32, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_WriteNumericFloat(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004295C0, game::exe::fn::other::BSP_BitCursor_WriteNumericFloat, self, {a1, a2, a3, a4, a5}); }
inline s32 BitCursor_ReadOwnedString(Word self, Word a1) { return callVia<s32>(k3_00429F20, game::exe::fn::other::BSP_BitCursor_ReadOwnedString, self, {a1}); }
inline s32 STL_CheckedNativeStringVector_Append(Word self, Word a1) { return callVia<s32>(k3_00450540, game::exe::fn::other::STL_CheckedNativeStringVector_Append_00450540, self, {a1}); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return callVia<s32>(k3_004FBD20, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, self); }
inline s32 STL_CheckedWordVector_InsertOne(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_007263B0, game::exe::fn::other::STL_CheckedWordVector_InsertOne, self, {a1, a2, a3, a4}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
}
}
