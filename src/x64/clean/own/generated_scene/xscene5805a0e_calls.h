// xscene5805a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscene5805a0e_types.h"

namespace game::xscene5805a0e {
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
constexpr u32 kTable_length_error_std = game::exe::var::rdata::rdata_D69260;   // table of functions
constexpr u32 kText_map_set_T_too_long = game::exe::var::text::map_set_T_too_long;   // "map/set<T> too long"
constexpr u32 kText_vector_T_too_long = game::exe::var::text::vector_T_too_long;   // "vector<T> too long"
namespace exe {
inline s32 exception(Word self, Word a1) { return call<s32>(game::exe::fn::other::exception, self, {a1}); }
inline s32 throwException(Word a1, Word a2) { return call<s32>(game::exe::fn::other::fn_BF6885, 0, {a1, a2}); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 CharacterString_AssignCounted(Word self, Word a1, Word a2) { return callVia<s32>(k3_00408720, game::exe::fn::other::BSP_CharacterString_AssignCounted, self, {a1, a2}); }
inline s32 NativeLegacyLogicError_Construct(Word self, Word a1) { return callVia<s32>(k3_00411700, game::exe::fn::other::BSP_NativeLegacyLogicError_Construct, self, {a1}); }
inline bool NativeString_LessCaseInsensitive(Word a1, Word a2) { return callVia<bool>(k3_00443D00, game::exe::fn::other::BSP_NativeString_LessCaseInsensitive, 0, {a1, a2}); }
inline s32 STL_CheckedVector12_Erase(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_004C82B0, game::exe::fn::other::STL_CheckedVector12_Erase_004C82B0, self, {a1, a2, a3, a4, a5}); }
inline bool function_57D690(Word self, Word a1) { return callVia<bool>(k3_0057D690, game::exe::fn::other::fn_57D690, self, {a1}); }
inline s32 function_57DEC0(Word self, Word a1) { return callVia<s32>(k3_0057DEC0, game::exe::fn::other::fn_57DEC0, self, {a1}); }
inline s32 function_5804B0(Word self) { return callVia<s32>(k3_005804B0, game::exe::fn::scene::fn_5804B0, self); }
inline s32 function_581010(Word self, Word a1) { return callVia<s32>(k3_00581010, game::exe::fn::other::fn_581010, self, {a1}); }
inline s32 function_5811F0(Word self) { return callVia<s32>(k3_005811F0, game::exe::fn::scene::fn_5811F0, self); }
inline s32 function_581290(Word self) { return callVia<s32>(k3_00581290, game::exe::fn::shared::fn_581290, self); }
inline s32 function_589620() { return callVia<s32>(k3_00589620, game::exe::fn::scene::fn_589620, 0); }
inline Object_5* STL_Tree_Buynode_MissionScorePair(Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<Object_5*>(k3_005944A0, game::exe::fn::script::STL_Tree_Buynode_MissionScorePair_005944a0, 0, {a1, a2, a3, a4, a5}); }
inline Object_4* function_594540(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_4*>(k3_00594540, game::exe::fn::scene::fn_594540, self, {a1, a2, a3, a4}); }
inline Object_15* function_594740(Word self, Word a1, Word a2) { return callVia<Object_15*>(k3_00594740, game::exe::fn::scene::fn_594740, self, {a1, a2}); }
inline s32 MissionTreeScreen_FindMissionByName(Word self, Word a1, Word a2) { return callVia<s32>(k3_005C3470, game::exe::fn::missionTreeScreen::findMissionByName, self, {a1, a2}); }
}
}
