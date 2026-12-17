// xnetwork749780e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork749780e_types.h"

namespace game::xnetwork749780e {
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CFF8D4;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_CFF8E8;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_CFF908;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_CFFD18;   // table of functions
namespace exe {
inline s32 BitCursor_WriteSignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429090, game::exe::fn::other::BSP_BitCursor_WriteSignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 NetEntityCreateMessage_Write(Word self, Word a1) { return callVia<s32>(k3_00765000, game::exe::fn::other::BSP_NetEntityCreateMessage_Write, self, {a1}); }
inline s32 NetEntityCreateMessage_Destruct(Word self) { return callVia<s32>(k3_007668E0, game::exe::fn::other::BSP_NetEntityCreateMessage_Destruct, self); }
inline s32 SessionMessage_SHIP_CREATE_Destruct(Word self) { return callVia<s32>(k3_0080E380, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Destruct, self); }
inline s32 SessionMessage_SHIP_CREATE_Construct(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00813A20, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Construct, self, {a1, a2, a3}); }
inline s32 SessionMessage_SHIP_CREATE_Write(Word self, Word a1) { return callVia<s32>(k3_00813B10, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Write, self, {a1}); }
}
}
