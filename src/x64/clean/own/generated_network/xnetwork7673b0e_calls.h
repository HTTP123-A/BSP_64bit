// xnetwork7673b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork7673b0e_types.h"

namespace game::xnetwork7673b0e {
constexpr u32 kTable_NetEntityCreateMessage = game::exe::var::rdata::rdata_D03720;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_SessionMessage69 = game::exe::var::rdata::rdata_D03768;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D03754;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_D0377C;   // table of functions
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 VoiceDataPayload_WriteBits(Word self, Word a1) { return callVia<s32>(k3_00429B00, game::exe::fn::weapons::BSP_VoiceDataPayload_WriteBits, self, {a1}); }
inline s32 VoiceDataPayload_ReadBits(Word self, Word a1) { return callVia<s32>(k3_0042A480, game::exe::fn::weapons::BSP_VoiceDataPayload_ReadBits, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00432050, game::exe::fn::other::STL_NativeStringRange_Destroy_00432050, self, edx_, {a1, a2}); }
inline s32 NetEntityCreateMessage_ConstructForRead(Word self) { return callVia<s32>(k3_00766F60, game::exe::fn::other::BSP_NetEntityCreateMessage_ConstructForRead, self); }
}
}
