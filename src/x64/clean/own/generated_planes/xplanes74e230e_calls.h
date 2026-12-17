// xplanes74e230e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes74e230e_types.h"

namespace game::xplanes74e230e {
constexpr u32 kTable_LargeReconPlaneUnitInstance = game::exe::var::rdata::rdata_D00308;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance_ = game::exe::var::rdata::rdata_D002F0;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance__ = game::exe::var::rdata::rdata_D002E8;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance___ = game::exe::var::rdata::rdata_D002E4;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance____ = game::exe::var::rdata::rdata_D002DC;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance_____ = game::exe::var::rdata::rdata_D002C4;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance______ = game::exe::var::rdata::rdata_D002C0;   // table of functions
constexpr u32 kTable_LargeReconPlaneUnitInstance_______ = game::exe::var::rdata::rdata_D00280;   // table of functions
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 ReconPlaneUnitInstance_Construct(Word self, Word a1) { return callVia<s32>(k3_0074E0F0, game::exe::fn::planes::BSP_ReconPlaneUnitInstance_Construct, self, {a1}); }
inline float Unit_GetCachedSpeed(Word self) { return callFloatVia(k3_007B8E60, game::exe::fn::other::BSP_Unit_GetCachedSpeed, self); }
inline s32 Unit_CopyVectorAC8(Word self, Word a1) { return callVia<s32>(k3_007BBB70, game::exe::fn::other::BSP_Unit_CopyVectorAC8, self, {a1}); }
inline s32 PlaneUnitInstance_Destruct(Word self) { return callVia<s32>(k3_007D03A0, game::exe::fn::planes::BSP_PlaneUnitInstance_Destruct, self); }
}
}
