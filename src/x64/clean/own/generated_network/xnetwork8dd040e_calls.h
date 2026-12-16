// xnetwork8dd040e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork8dd040e_types.h"

namespace game::xnetwork8dd040e {
constexpr u32 kTable_SessionMessage55Entry = game::exe::var::rdata::objectiveVtable;   // table of functions
constexpr u32 kTable_SessionMessage56 = game::exe::var::rdata::rdata_D16050;   // table of functions
constexpr u32 kTable_SessionMessage57 = game::exe::var::rdata::rdata_D16064;   // table of functions
constexpr u32 kTable_SessionMessage58 = game::exe::var::rdata::rdata_D16078;   // table of functions
constexpr u32 kTable_SessionMessage59 = game::exe::var::rdata::rdata_D1608C;   // table of functions
constexpr u32 kTable_SessionMessage60 = game::exe::var::rdata::rdata_D160A0;   // table of functions
constexpr u32 kTable_SessionMessage61 = game::exe::var::rdata::rdata_D160B4;   // table of functions
constexpr u32 kTable_SessionMessage62 = game::exe::var::rdata::rdata_D160C8;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_ID = game::exe::var::text::ID;   // "ID"
constexpr u32 kText_positions = game::exe::var::text::positions;   // "positions"
constexpr u32 kText_quiet = game::exe::var::text::quiet;   // "quiet"
constexpr u32 kText_state = game::exe::var::text::state;   // "state"
constexpr u32 kText_text = game::exe::var::text::text;   // "text"
constexpr u32 kText_type = game::exe::var::strings::type;   // "type"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline Object_20* STL_PointerList_AllocateSentinel() { return callVia<Object_20*>(k3_008DB4F0, game::exe::fn::other::STL_PointerList_AllocateSentinel_008db4f0, 0); }
inline ObjectiveEntry* STL_List_BuyNode4(Word a1, Word a2, Word a3) { return callVia<ObjectiveEntry*>(k3_008DB650, game::exe::fn::other::STL_List_BuyNode4_008DB650, 0, {a1, a2, a3}); }
inline ObjectiveEntry* ObjectiveEntry_SelectEntityOrPosKey_Provisional(Word self, Word a1) { return callVia<ObjectiveEntry*>(k3_008DB990, game::exe::fn::script::BSP_ObjectiveEntry_SelectEntityOrPosKey_Provisio, self, {a1}); }
inline s32 function_8DE200(Word self, Word a1) { return callVia<s32>(k3_008DE200, game::exe::fn::other::fn_8DE200, self, {a1}); }
}
}
