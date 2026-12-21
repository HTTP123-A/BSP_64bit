// xlayout5294f0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xlayout5294f0e_types.h"

namespace game::xlayout5294f0e {
constexpr u32 kTable_HudCounters = game::exe::var::rdata::hudCountersSendDisplayUnitHPVtable;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CED548;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
constexpr u32 kTable_bad_alloc_std = game::exe::var::rdata::rdata_D6923C;   // table of functions
inline Ref<Game>& g_E188A8 = global<Ref<Game>>(game::exe::var::theGame);
namespace exe {
inline s32 WordArray_Reserve(Word self, Word a1) { return callVia<s32>(k3_005296A0, game::exe::fn::other::BSP_WordArray_Reserve, self, {a1}); }
}
}
