// xscript84eb60e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript84eb60e_types.h"

namespace game::xscript84eb60e {
constexpr u32 kText_StationaryClass_nil = game::exe::var::rdata::rdata_D0BE20;   // "StationaryClass=nil\n"
inline Ref<Object_1>& g_E188A8 = global<Ref<Object_1>>(game::exe::var::theGame);
namespace exe {
inline s32 LuaMachine_RunString(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_006B8AD0, game::exe::fn::script::BSP_LuaMachine_RunString, self, {a1, a2, a3, a4}); }
}
}
