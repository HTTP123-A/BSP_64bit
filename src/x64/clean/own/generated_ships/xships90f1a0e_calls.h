// xships90f1a0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xships90f1a0e_types.h"

namespace game::xships90f1a0e {
constexpr u32 kText_GA_PL = 0xD1887C;   // "GA_PL"
inline Ref<Object_3>& g_E198C4 = global<Ref<Object_3>>(0xE198C4);
inline s32& g_E19900 = global<s32>(0xE19900);
inline float& g_F876A4 = global<float>(0xF876A4);
namespace exe {
inline s32 NativeString_Assign(Word self, Word a1) { return callVia<s32>(k3_0041E870, 0x41E870, self, {a1}); }
inline s32* STL_CaseInsensitiveStringIntMap_Index(Word self, Word a1) { return call<s32*>(0x5070C0, self, {a1}); }
inline Object_7* AwardTable_FindRecord(Word self, Word a1) { return callVia<Object_7*>(k3_0050FC30, 0x50FC30, self, {a1}); }
inline s32 function_90E7C0(Word self, Word a1) { return call<s32>(0x90E7C0, self, {a1}); }
inline float UnitInstance_GetHealth(Word self) { return callFloat(0x923BE0, self); }
}
}
