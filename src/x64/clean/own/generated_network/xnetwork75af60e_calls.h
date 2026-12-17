// xnetwork75af60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork75af60e_types.h"

namespace game::xnetwork75af60e {
constexpr u32 kTable_LuaBinding = game::exe::vtable::MsgMoveOnPath;   // table of functions
constexpr u32 kTable_SessionMessage65 = game::exe::var::rdata::rdata_D02EAC;   // table of functions
constexpr u32 kTable_SessionMessage95 = game::exe::var::rdata::rdata_CFDA14;   // table of functions
constexpr u32 kTable_SessionMessage96 = game::exe::var::rdata::rdata_CFDA00;   // table of functions
constexpr u32 kTable_WeaponDirector = game::exe::vtable::DirectorSettingMessage;   // table of functions
constexpr u32 kTable_WeaponDirector_ = game::exe::vtable::ClearOrdersMessage;   // table of functions
constexpr u32 kTable_WeaponDirector__ = game::exe::vtable::FireTargetMessage;   // table of functions
namespace exe {
inline s32 BitCursor_ReadUnsignedByte(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428C70, game::exe::fn::other::BSP_BitCursor_ReadUnsignedByte, self, {a1, a2}); }
inline s32 BitCursor_ReadUnsignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D10, game::exe::fn::other::BSP_BitCursor_ReadUnsignedDword, self, {a1, a2}); }
inline s32 BitCursor_ReadBoolean(Word self, Word a1) { return callVia<s32>(k3_00428D70, game::exe::fn::other::BSP_BitCursor_ReadBoolean, self, {a1}); }
inline s32 BitCursor_WriteByteBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428FF0, game::exe::fn::other::BSP_BitCursor_WriteByteBits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteBoolean(Word self, Word a1) { return callVia<s32>(k3_004290B0, game::exe::fn::other::BSP_BitCursor_WriteBoolean, self, {a1}); }
}
}
