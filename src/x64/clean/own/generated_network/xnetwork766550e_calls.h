// xnetwork766550e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork766550e_types.h"

namespace game::xnetwork766550e {
constexpr u32 kTable_NetEntityCreateMessage = game::exe::var::rdata::rdata_D03720;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_D0370C;   // table of functions
constexpr u32 kTable_SessionMessage66 = game::exe::var::rdata::rdata_D03740;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_SessionMessage_ = game::exe::var::rdata::rdata_D02C68;   // table of functions
constexpr u32 kTable_SessionMessage__ = game::exe::var::rdata::rdata_CFAE84;   // table of functions
constexpr u32 kTable_SessionMessage___ = game::exe::var::rdata::rdata_D0189C;   // table of functions
constexpr u32 kTable_SessionMessage____ = game::exe::var::rdata::rdata_CF8EB8;   // table of functions
constexpr u32 kText_bL = game::exe::var::text::bL;   // "`bL"
constexpr u32 kText_u = game::exe::var::rdata::rdata_D01324;   // "`,u"
inline Ref<Object_3>& g_E188A8 = global<Ref<Object_3>>(game::exe::var::theGame);
namespace exe {
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_4C1F50() { return callVia<s32>(k3_004C1F50, game::exe::fn::other::fn_4C1F50, 0); }
inline s32 function_766790(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00766790, game::exe::fn::network::fn_766790, self, {a1, a2, a3, a4, a5}); }
inline s32 STL_Vector_InsertN(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00766AA0, game::exe::fn::other::STL_Vector_InsertN_00766aa0, self, {a1, a2, a3, a4}); }
inline s32 SessionMessage_SHIP_CREATE_ConstructForRead(Word self) { return callVia<s32>(k3_0080E2C0, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_ConstructForRead, self); }
}
}
