// xshared793560e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "xshared793560e_types.h"

namespace game::xshared793560e {
constexpr u32 kTable_KeyframeEvent = 0xD046AC;   // table of functions
constexpr u32 kTable_NetPath = 0xD054B4;   // table of functions
constexpr u32 kTable_NetPath_ = 0xD054AC;   // table of functions
constexpr u32 kTable_NetPath__ = 0xD054A8;   // table of functions
constexpr u32 kTable_NetPath___ = 0xD054A0;   // table of functions
constexpr u32 kTable_NetPath____ = 0xD0546C;   // table of functions
constexpr u32 kText_P4 = 0xD054D0;   // "P4{"
constexpr u32 kText_Paratrooper = 0xCFA6C4;   // "Paratrooper"
constexpr u32 kText_x = 0xD053D8;   // " "{"
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 free_BF6989(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 TargetObserver_Destruct(Word self) { return call<s32>(0x42BCA0, self); }
inline s32 UnitOwnerEntity_Destruct(Word self) { return call<s32>(0x77E380, self); }
inline s32 HudMovieCamera_Destruct(Word self) { return call<s32>(0x79A260, self); }
inline s32 Point3PtrArray_Destruct(Word self) { return call<s32>(0x7B1A80, self); }
}
}
