// xships90f1a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships90f1a0e_types.h"

namespace game::xships90f1a0e {
constexpr u32 kText_GA_PL = game::exe::var::text::GA_PL;   // "GA_PL"
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(game::exe::var::view);
inline s32& g_E19900 = global<s32>(game::exe::var::mission::awards);
inline float& g_F876A4 = global<float>(game::exe::var::gameTime);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, game::exe::fn::other::BSP_NativeString_Assign, self, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return callVia<s32*>(k3_005070C0, game::exe::fn::other::STL_CaseInsensitiveStringIntMap_Index, self, {a1}); }
inline Object_7* AwardTable_FindRecord(Word self, Word a1) { return callVia<Object_7*>(k3_0050FC30, game::exe::fn::mission::findAward, self, {a1}); }
inline s32 function_90E7C0(Word self, Word a1) { return callVia<s32>(k3_0090E7C0, game::exe::fn::other::fn_90E7C0, self, {a1}); }
inline float UnitInstance_GetHealth(Word self) { return callFloatVia(k3_00923BE0, game::exe::fn::entity::health, self); }
}
}
