// xmission96cdc0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xmission96cdc0e_types.h"

namespace game::xmission96cdc0e {
constexpr u32 kTable_KillSubscription = game::exe::var::rdata::subscriptionVtable;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kTable_out_of_range_std = game::exe::var::rdata::logicErrorVtable;   // table of functions
constexpr u32 kText_callback = game::exe::var::text::callback;   // "callback"
constexpr u32 kText_command = game::exe::var::text::command;   // "command"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_invalid_map_set_T_iterator = game::exe::var::text::invalid_map_set_T_iterator;   // "invalid map/set<T> iterator"
constexpr u32 kText_status = game::exe::var::text::status;   // "status"
constexpr u32 kText_target = game::exe::var::text::target;   // "target"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline Object_5* NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<Object_5*>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 function_49A230(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0049A230, game::exe::fn::other::fn_49A230, self, {a1, a2, a3, a4, a5}); }
inline Object_5* function_966870(Word self) { return callVia<Object_5*>(k3_00966870, game::exe::fn::other::fn_966870, self); }
inline Object_5* function_966890(Word self) { return callVia<Object_5*>(k3_00966890, game::exe::fn::other::fn_966890, self); }
inline s32 function_9668C0(Word self, Word a1) { return callVia<s32>(k3_009668C0, game::exe::fn::other::fn_9668C0, self, {a1}); }
inline s32 function_9669E0(Word self) { return callVia<s32>(k3_009669E0, game::exe::fn::other::fn_9669E0, self); }
inline s32 function_969F60(Word self, Word a1) { return callVia<s32>(k3_00969F60, game::exe::fn::other::fn_969F60, self, {a1}); }
inline Object_17* function_96B510(Word a1, Word a2, Word a3) { return callVia<Object_17*>(k3_0096B510, game::exe::fn::mission::fn_96B510, 0, {a1, a2, a3}); }
inline s32 function_96BEB0(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0096BEB0, game::exe::fn::mission::TreeIterator_AddDistance, 0, {a1, a2, a3, a4, a5}); }
inline s32 function_96C630(Word self, Word a1, Word a2) { return callVia<s32>(k3_0096C630, game::exe::fn::mission::fn_96C630, self, {a1, a2}); }
inline s32 function_96F960(Word self, Word a1) { return callVia<s32>(k3_0096F960, game::exe::fn::other::fn_96F960, self, {a1}); }
inline s32 function_970EA0(Word self, Word a1) { return callVia<s32>(k3_00970EA0, game::exe::fn::mission::fn_970EA0, self, {a1}); }
inline s32 ArchiveReader_LoadStringSet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_00970FF0, game::exe::fn::files::BSP_ArchiveReader_LoadStringSet, self, edx_, {a1, a2}); }
inline s32 ArchiveReader_LoadEntitySet(Word self, Word edx_, Word a1, Word a2) { return callRegistersVia<s32>(k3_009721C0, game::exe::fn::saved::loadEntities, self, edx_, {a1, a2}); }
inline Object_21* function_973210(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_21*>(k3_00973210, game::exe::fn::other::fn_973210, self, {a1, a2, a3, a4}); }
inline s32 function_9735D0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_009735D0, game::exe::fn::other::fn_9735D0, self, {a1, a2, a3, a4, a5}); }
inline s32 function_973940(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00973940, game::exe::fn::other::fn_973940, self, {a1, a2, a3, a4, a5}); }
inline s32 function_978EF0(Word self, Word a1) { return callVia<s32>(k3_00978EF0, game::exe::fn::other::fn_978EF0, self, {a1}); }
}
}
