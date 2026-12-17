// xscript7504c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscript7504c0e_types.h"

namespace game::xscript7504c0e {
constexpr u32 kTable_SquadOrdnanceTrigger = game::exe::var::rdata::rdata_D005C0;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 LuaTrigger_Destruct(Word self) { return callVia<s32>(k3_0074FC40, game::exe::fn::script::BSP_LuaTrigger_Destruct, self); }
inline s32 TickSubnode_Reparent(Word self, Word a1) { return callVia<s32>(k3_00876020, game::exe::fn::step::move, self, {a1}); }
}
}
