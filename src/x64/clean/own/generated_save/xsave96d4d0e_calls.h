// xsave96d4d0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsave96d4d0e_types.h"

namespace game::xsave96d4d0e {
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_areaexclusion = game::exe::var::text::areaexclusion;   // "areaexclusion"
constexpr u32 kText_entity = game::exe::var::text::entity;   // "entity"
constexpr u32 kText_map_set_T_too_long = game::exe::var::text::map_set_T_too_long;   // "map/set<T> too long"
constexpr u32 kText_newLevel = game::exe::var::text::newLevel;   // "newLevel"
constexpr u32 kText_oldLevel = game::exe::var::text::oldLevel;   // "oldLevel"
constexpr u32 kText_player = game::exe::var::text::player;   // "player"
constexpr u32 kText_position = game::exe::var::text::position;   // "position"
namespace exe {
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline s32 Observer_RegisterPair(Word self, Word edx_) { return callRegistersVia<s32>(k3_00694A60, game::exe::fn::entity::watch, self, edx_); }
inline s32 function_9699A0(Word self, Word a1) { return callVia<s32>(k3_009699A0, game::exe::fn::other::fn_9699A0, self, {a1}); }
inline s32 function_9699F0(Word self, Word a1) { return callVia<s32>(k3_009699F0, game::exe::fn::other::fn_9699F0, self, {a1}); }
inline s32 function_969B50(Word self) { return callVia<s32>(k3_00969B50, game::exe::fn::other::fn_969B50, self); }
inline s32 function_969FE0(Word self) { return callVia<s32>(k3_00969FE0, game::exe::fn::other::fn_969FE0, self); }
inline s32 function_96A070(Word self) { return callVia<s32>(k3_0096A070, game::exe::fn::other::fn_96A070, self); }
inline s32 function_96A170(Word self) { return callVia<s32>(k3_0096A170, game::exe::fn::other::fn_96A170, self); }
inline s32 function_96A200(Word self) { return callVia<s32>(k3_0096A200, game::exe::fn::other::fn_96A200, self); }
inline Object_18* function_96B640(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_18*>(k3_0096B640, game::exe::fn::save::fn_96B640, 0, {a1, a2, a3, a4, a5}); }
inline s32 Warning_SaveArchive(Word self, Word a1) { return callVia<s32>(k3_0096CF10, game::exe::fn::files::BSP_Warning_SaveArchive, self, {a1}); }
inline s32 function_96F0E0(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_0096F0E0, game::exe::fn::shared::fn_96F0E0, self, {a1, a2, a3, a4, a5}); }
inline Object_23* function_96F2C0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_23*>(k3_0096F2C0, game::exe::fn::other::fn_96F2C0, self, {a1, a2, a3, a4}); }
inline Object_17* function_96F6A0(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_17*>(k3_0096F6A0, game::exe::fn::save::fn_96F6A0, self, {a1, a2, a3, a4}); }
inline s32 function_971250(Word self, Word a1, Word a2) { return callVia<s32>(k3_00971250, game::exe::fn::other::fn_971250, self, {a1, a2}); }
inline Object_24* function_971310(Word self, Word a1, Word a2) { return callVia<Object_24*>(k3_00971310, game::exe::fn::save::fn_971310, self, {a1, a2}); }
inline s32 Warning_LoadArchive(Word self, Word a1) { return callVia<s32>(k3_009768F0, game::exe::fn::files::BSP_Warning_LoadArchive, self, {a1}); }
inline s32 EntityWarning_LoadArchive(Word self, Word a1) { return callVia<s32>(k3_00976C60, game::exe::fn::files::BSP_EntityWarning_LoadArchive, self, {a1}); }
}
}
