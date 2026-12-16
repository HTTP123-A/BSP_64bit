// xnetwork75b220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork75b220e_types.h"

namespace game::xnetwork75b220e {
constexpr u32 kTable_LuaBinding = 0xD02EC0;   // table of functions
constexpr u32 kTable_SessionMessage = 0xD02ED4;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
constexpr u32 kTable_SessionMessage_ = 0xD02C68;   // table of functions
constexpr u32 kTable_SessionMessage__ = 0xD02EE8;   // table of functions
constexpr u32 kTable_SessionMessage___ = 0xD02EFC;   // table of functions
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, 0x428C70, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, 0x428D70, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, 0x428FF0, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return call<s32>(0x4290B0, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline SessionMessage* SessionMessage_ConstructBase(Word self, Word a1) { return callVia<SessionMessage*>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 MovieKeyframe_WriteBits(Word self, Word a1) { return callVia<s32>(k3_00791360, 0x791360, self, {a1}); }
inline MovieKeyframe* MovieCameraKeyframe_Construct(Word self) { return callVia<MovieKeyframe*>(k3_00799B00, 0x799B00, self); }
inline s32 MovieKeyframe_ReadBits(Word self, Word a1) { return call<s32>(0x7A2370, self, {a1}); }
}
}
