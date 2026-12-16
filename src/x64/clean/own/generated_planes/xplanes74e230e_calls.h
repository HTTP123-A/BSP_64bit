// xplanes74e230e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes74e230e_types.h"

namespace game::xplanes74e230e {
constexpr u32 kTable_LargeReconPlaneUnitInstance = 0xD00308;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance_ = 0xD002F0;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance__ = 0xD002E8;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance___ = 0xD002E4;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance____ = 0xD002DC;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance_____ = 0xD002C4;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance______ = 0xD002C0;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance_______ = 0xD00280;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 ReconPlaneUnitInstance_Construct(Word self, Word a1) { return callVia<s32>(k3_0074E0F0, 0x74E0F0, self, {a1}); }
inline float Unit_GetCachedSpeed(Word self) { return callFloatVia(k3_007B8E60, 0x7B8E60, self); }
inline s32 Unit_CopyVectorAC8(Word self, Word a1) { return call<s32>(0x7BBB70, self, {a1}); }
inline s32 PlaneUnitInstance_Destruct(Word self) { return callVia<s32>(k3_007D03A0, 0x7D03A0, self); }
}
}
