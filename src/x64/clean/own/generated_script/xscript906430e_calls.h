// xscript906430e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript906430e_types.h"

namespace game::xscript906430e {
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D03D94;   // table of functions
constexpr u32 kText_count = game::exe::var::text::count;   // "count"
constexpr u32 kText_sum = game::exe::var::text::sum;   // "sum"
inline Ref<Object_2>& g_E188A8 = global<Ref<Object_2>>(game::exe::var::theGame);
namespace exe {
inline s32 function_5FE8B0(Word self, Word a1) { return callVia<s32>(k3_005FE8B0, game::exe::fn::menu::fn_5FE8B0, self, {a1}); }
inline s32 MissionLuaHost_CallNamedThreadSafe(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00887E50, game::exe::fn::menu::callLua, self, {a1, a2, a3, a4, a5}); }
inline ScenePropertyBag* ScenePropertyBag_Clone(Word self) { return callVia<ScenePropertyBag*>(k3_008F41F0, game::exe::fn::scenePropertyBag::clone, self); }
inline s32 MissionScoreRecord_WriteArchive(Word self, Word a1) { return callVia<s32>(k3_00908A30, game::exe::fn::script::BSP_MissionScoreRecord_WriteArchive, self, {a1}); }
inline s32 MissionScoreRecord_ReadArchive(Word self, Word a1) { return callVia<s32>(k3_00916A00, game::exe::fn::script::BSP_MissionScoreRecord_ReadArchive, self, {a1}); }
}
}
