#pragma once
#include "../generated_shared_layouts/xlayout992f60e_calls.h"

namespace game::xlayout992f60e::exe {
inline s32 function_992C90(Word self) { return callVia<s32>(k3_00992C90, game::exe::fn::network::fn_992C90, self); }
inline u32 function_993540(Word a1, Word a2, Word a3) { return callVia<u32>(k3_00993540, game::exe::fn::network::fn_993540, 0, {a1, a2, a3}); }
inline s32 function_993850() { return callVia<s32>(k3_00993850, game::exe::fn::network::fn_993850, 0); }
inline s32 stricmp(Word a1, Word a2) { return callVia<s32>(k3_00BF7FBF, game::exe::fn::other::stricmp, 0, {a1, a2}); }
inline s32 Game_GetEffectiveGameMode(Word self) { return callVia<s32>(k3_004BCA50, game::exe::fn::session::gameMode, self); }
inline s32 STL_NativeStringIntTree_IncrementIterator(Word self) { return callVia<s32>(k3_004FBD20, game::exe::fn::other::STL_NativeStringIntTree_IncrementIterator, self); }
inline bool ScoreTable_IsBadgeEarned(Word a1, Word a2) { return callVia<bool>(k3_0090C000, game::exe::fn::other::BSP_ScoreTable_IsBadgeEarned, 0, {a1, a2}); }
}
