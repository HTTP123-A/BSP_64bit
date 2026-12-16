// xai864bd0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xai864bd0e_types.h"

namespace game::xai864bd0e {
inline Ref<Object_14>& g_E19988 = global<Ref<Object_14>>(0xE19988);
inline Ref<Object_13>& g_E1998C = global<Ref<Object_13>>(0xE1998C);
inline Ref<Object_10>& g_E19998 = global<Ref<Object_10>>(0xE19998);
inline Ref<Object_12>& g_E1999C = global<Ref<Object_12>>(0xE1999C);
inline Ref<Object_11>& g_E199A0 = global<Ref<Object_11>>(0xE199A0);
namespace exe {
inline Object_5* GlobalConfig_GetSingleton(Word self) { return call<Object_5*>(0x432650, self); }
inline s32 GunneryTargetRecord_RegisterGun(Word self, Word a1) { return callVia<s32>(k3_00862660, 0x862660, self, {a1}); }
inline s32 UnitGunneryAi_InstallPolicies(Word self, Word a1) { return callVia<s32>(k3_008636A0, 0x8636A0, self, {a1}); }
inline s32 UnitGunneryAi_CreateDirectorBridge(Word self) { return callVia<s32>(k3_00863A80, 0x863A80, self); }
inline s32 STL_Tree_Find(Word self, Word a1, Word a2) { return call<s32>(0x863B10, self, {a1, a2}); }
inline s32 function_864160(Word self, Word a1, Word a2) { return call<s32>(0x864160, self, {a1, a2}); }
inline GunneryTargetRecord* GunneryTargetRecord_Construct(Word self, Word a1, Word a2) { return call<GunneryTargetRecord*>(0x864880, self, {a1, a2}); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return call<s32>(0x876020, self, {a1}); }
inline s32 GunBot_Attach(Word self, Word a1) { return callVia<s32>(k3_008FBC80, 0x8FBC80, self, {a1}); }
}
}
