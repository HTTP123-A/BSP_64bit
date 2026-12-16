// xscenebf2c40_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebf2c40_lc2_types.h"

namespace game::xscenebf2c40_lc2 {
constexpr u32 kTable_ErrorReporter = game::exe::var::rdata::rdata_D68E60;   // table of functions
namespace exe {
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline Object_3* ErrorContextMap_AllocateHeadNode() { return callVia<Object_3*>(k3_00BF18E0, game::exe::fn::hud::BSP_ErrorContextMap_AllocateHeadNode, 0); }
}
}
