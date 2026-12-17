// xscenebf2b90_lc2_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xscenebf2b90_lc2_types.h"

namespace game::xscenebf2b90_lc2 {
constexpr u32 kTable_ErrorReporter = game::exe::var::rdata::rdata_D68E60;   // table of functions
constexpr u32 kText_A = game::exe::vtable::NoTable;   // "@$A"
inline s32& g_109DBDC = global<s32>(game::exe::var::errorReporter::at);
namespace exe {
inline s32 ErrorContextMap_EraseRange(Word self, Word a1, Word a2, Word a3, Word a4, Word a5) { return callVia<s32>(k3_00BF2A00, game::exe::fn::errorContextMap::eraseRange, self, {a1, a2, a3, a4, a5}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
}
}
