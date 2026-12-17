// xnetwork75b220e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork75b220e_types.h"

namespace game::xnetwork75b220e {
constexpr u32 kTable_LuaBinding = game::exe::vtable::LuaBinding;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D02ED4;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_D02EE8;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_D02EFC;   // table of functions
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline SessionMessage* SessionMessage_ConstructBase(Word self, Word a1) { return callVia<SessionMessage*>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 MovieKeyframe_WriteBits(Word self, Word a1) { return callVia<s32>(k3_00791360, game::exe::fn::app::BSP_MovieKeyframe_WriteBits, self, {a1}); }
inline MovieKeyframe* MovieCameraKeyframe_Construct(Word self) { return callVia<MovieKeyframe*>(k3_00799B00, game::exe::fn::camera::MovieCameraKeyframe_Construct, self); }
inline s32 MovieKeyframe_ReadBits(Word self, Word a1) { return callVia<s32>(k3_007A2370, game::exe::fn::app::BSP_MovieKeyframe_ReadBits, self, {a1}); }
}
}
