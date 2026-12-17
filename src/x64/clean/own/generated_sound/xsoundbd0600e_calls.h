// xsoundbd0600e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xsoundbd0600e_types.h"

namespace game::xsoundbd0600e {

namespace exe {
inline s32 PointerVector_AllocateSlots(Word self) { return callVia<s32>(k3_00BCFEB0, game::exe::fn::other::BSP_PointerVector_AllocateSlots, self); }
inline s32 STL_xlen_throw() { return callVia<s32>(k3_00BD0590, game::exe::fn::other::STL_xlen_throw_00bd0590, 0); }
inline s32 PointerVector_Reserve(Word self, Word a1) { return callVia<s32>(k3_00BD0600, game::exe::fn::other::BSP_PointerVector_Reserve, self, {a1}); }
inline s32 PointerVector_InsertOneChecked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BD08D0, game::exe::fn::other::BSP_PointerVector_InsertOneChecked, self, {a1, a2, a3, a4}); }
inline s32 CriticalSection_Create() { return callVia<s32>(k3_00BD1860, game::exe::fn::effects::newLock, 0); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 memmove_s(Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00BF67A7, game::exe::fn::other::memmove_s, 0, {a1, a2, a3, a4}); }
}
}
