// xnetwork7673b0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xnetwork7673b0e_types.h"

namespace game::xnetwork7673b0e {
constexpr u32 kTable_NetEntityCreateMessage = 0xD03720;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessage69 = 0xD03768;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD03754;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xD0377C;   // table of functions
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return call<s32>(0x428C70, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return call<s32>(0x428FF0, self, {a1, a2}); }
inline s32 VoiceDataPayload_WriteBits(Word self, Word a1) { return call<s32>(0x429B00, self, {a1}); }
inline s32 VoiceDataPayload_ReadBits(Word self, Word a1) { return call<s32>(0x42A480, self, {a1}); }
inline s32 STL_NativeStringRange_Destroy(Word self, Word edx_, Word a1, Word a2) { return callRegisters<s32>(0x432050, self, edx_, {a1, a2}); }
inline s32 NetEntityCreateMessage_ConstructForRead(Word self) { return call<s32>(0x766F60, self); }
}
}
