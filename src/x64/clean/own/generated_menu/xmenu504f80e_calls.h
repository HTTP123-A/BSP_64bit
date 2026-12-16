// xmenu504f80e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmenu504f80e_types.h"

namespace game::xmenu504f80e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_4F60E0(Word self, Word a1) { return callVia<s32>(k3_004F60E0, game::exe::fn::shared::fn_4F60E0, self, {a1}); }
inline s32 STL_CheckedDwordVector_CopyConstruct(Word self, Word a1) { return callVia<s32>(k3_004F6210, game::exe::fn::other::STL_CheckedDwordVector_CopyConstruct_004F6210, self, {a1}); }
inline s32 TacticalLibraryEntry_Destruct(Word self) { return callVia<s32>(k3_004FD1D0, game::exe::fn::other::BSP_TacticalLibraryEntry_Destruct, self); }
inline TacticalLibraryEntry* TMPL_Copy_N6C(Word a1, Word a2, Word a3) { return callVia<TacticalLibraryEntry*>(k3_00501E10, game::exe::fn::other::TMPL_Copy_N6C_00501e10, 0, {a1, a2, a3}); }
inline s32 AwardRecord_ConstructList(Word self) { return callVia<s32>(k3_00502110, game::exe::fn::other::BSP_AwardRecord_ConstructList, self); }
inline s32 function_505220(Word self, Word edx_, Word a1, Word a2, Word a3, Word a4) { return callRegistersVia<s32>(k3_00505220, game::exe::fn::other::fn_505220, self, edx_, {a1, a2, a3, a4}); }
}
}
