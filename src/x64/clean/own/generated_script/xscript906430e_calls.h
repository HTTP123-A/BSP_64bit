// xscript906430e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript906430e_types.h"

namespace game::xscript906430e {
constexpr u32 kTable_BSP = 0xD03D94;   // table of functions
constexpr u32 kText_count = 0xCF86D8;   // "count"
constexpr u32 kText_sum = 0xD18730;   // "sum"
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(0xE188A8);
namespace exe {
inline s32 function_5FE8B0(Word self, Word a1) { return callVia<s32>(k3_005FE8B0, 0x5FE8B0, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0x887E50, self, {a1, a2, a3, a4, a5}); }
inline ScenePropertyBag* ScenePropertyBag_Clone(Word self) { return call<ScenePropertyBag*>(0x8F41F0, self); }
inline s32 MissionScoreRecord_WriteArchive(Word self, Word a1) { return call<s32>(0x908A30, self, {a1}); }
inline s32 MissionScoreRecord_ReadArchive(Word self, Word a1) { return call<s32>(0x916A00, self, {a1}); }
}
}
