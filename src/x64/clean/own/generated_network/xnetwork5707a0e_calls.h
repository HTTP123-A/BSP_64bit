// xnetwork5707a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork5707a0e_types.h"

namespace game::xnetwork5707a0e {
constexpr u32 kTable_SessionSearchResult = game::exe::var::rdata::rdata_CEED04;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline bool SessionRecord_LessBySortKey(Word self, Word a1, Word a2) { return callVia<bool>(k3_0056A870, game::exe::fn::network::BSP_SessionRecord_LessBySortKey, self, {a1, a2}); }
inline s32 STL_WString_AssignSubstr(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_0056F160, game::exe::fn::other::STL_WString_AssignSubstr_0056f160, self, {a1, a2, a3}); }
inline s32 STL_WString_Clear(Word self) { return callVia<s32>(k3_0056F280, game::exe::fn::other::STL_WString_Clear_0056f280, self); }
inline s32 SessionRecord_Reset(Word self) { return callVia<s32>(k3_005707A0, game::exe::fn::network::BSP_SessionRecord_Reset, self); }
inline SessionRecord* SessionRecord_CopyConstruct(Word self, Word a1) { return callVia<SessionRecord*>(k3_00570A30, game::exe::fn::network::BSP_SessionRecord_CopyConstruct, self, {a1}); }
inline SessionRecord* SessionRecord_Assign(Word self, Word a1) { return callVia<SessionRecord*>(k3_00571A20, game::exe::fn::network::BSP_SessionRecord_Assign, self, {a1}); }
}
}
