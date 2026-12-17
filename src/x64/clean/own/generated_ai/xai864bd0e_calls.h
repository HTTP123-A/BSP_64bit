// xai864bd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai864bd0e_types.h"

namespace game::xai864bd0e {
inline Ref<Object_14>& g_E19988 = global<Ref<Object_14>>(game::exe::var::skills::depthCharge);
inline Ref<Object_13>& g_E1998C = global<Ref<Object_13>>(game::exe::var::skills::torpedo);
inline Ref<Object_10>& g_E19998 = global<Ref<Object_10>>(game::exe::var::skills::bullet);
inline Ref<Object_12>& g_E1999C = global<Ref<Object_12>>(game::exe::var::data::data_E1999C);
inline Ref<Object_11>& g_E199A0 = global<Ref<Object_11>>(game::exe::var::skills::spot);
namespace exe {
inline Object_5* GlobalConfig_GetSingleton(Word self) { return callVia<Object_5*>(k3_00432650, game::exe::fn::score::settings, self); }
inline s32 GunneryTargetRecord_RegisterGun(Word self, Word a1) { return callVia<s32>(k3_00862660, game::exe::fn::weapons::BSP_GunneryTargetRecord_RegisterGun, self, {a1}); }
inline s32 UnitGunneryAi_InstallPolicies(Word self, Word a1) { return callVia<s32>(k3_008636A0, game::exe::fn::weapons::BSP_UnitGunneryAi_InstallPolicies, self, {a1}); }
inline s32 UnitGunneryAi_CreateDirectorBridge(Word self) { return callVia<s32>(k3_00863A80, game::exe::fn::weapons::BSP_UnitGunneryAi_CreateDirectorBridge, self); }
inline s32 STL_Tree_Find(Word self, Word a1, Word a2) { return callVia<s32>(k3_00863B10, game::exe::fn::other::STL_Tree_Find_00863B10, self, {a1, a2}); }
inline s32 function_864160(Word self, Word a1, Word a2) { return callVia<s32>(k3_00864160, game::exe::fn::other::fn_864160, self, {a1, a2}); }
inline GunneryTargetRecord* GunneryTargetRecord_Construct(Word self, Word a1, Word a2) { return callVia<GunneryTargetRecord*>(k3_00864880, game::exe::fn::weapons::BSP_GunneryTargetRecord_Construct, self, {a1, a2}); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return callVia<s32>(k3_00876020, game::exe::fn::step::move, self, {a1}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, game::exe::fn::weapons::BSP_GunBot_Attach, self, {a1}); }
}
}
