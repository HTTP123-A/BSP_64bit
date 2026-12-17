// xplanes6d4370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6d4370e_types.h"

namespace game::xplanes6d4370e {
constexpr u32 kTable_ReconPlaneUnitInstance = game::exe::var::rdata::rdata_D00058;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance_ = game::exe::var::rdata::rdata_D00050;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance__ = game::exe::var::rdata::rdata_D0004C;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance___ = game::exe::var::rdata::rdata_D00044;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance____ = game::exe::var::rdata::rdata_D0002C;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance_____ = game::exe::var::rdata::rdata_D00028;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance______ = game::exe::var::rdata::rdata_CFFFE8;   // table of functions
constexpr u32 kTable_SessionMessage = game::exe::var::rdata::rdata_CF8EB8;   // table of functions
inline s32& g_CE2220 = global<s32>(game::exe::var::imports::interlockedDecrement);
namespace exe {
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428D30, game::exe::fn::reader::word, self, {a1, a2}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00428E30, game::exe::fn::reader::bits, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429070, game::exe::fn::other::BSP_BitCursor_WriteUnsignedDwordBits, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return callVia<s32>(k3_00429120, game::exe::fn::other::BSP_BitCursor_WriteWordBits, self, {a1, a2}); }
inline s32 PlaneUnitInstance_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007CFD20, game::exe::fn::plane::construct, self, {a1, a2}); }
inline s32 PlaneFlightController_SetForwardSpeed(Word self, Word a1) { return callVia<s32>(k3_007D9E80, game::exe::fn::render::BSP_PlaneFlightController_SetForwardSpeed, self, {a1}); }
inline s32 PlaneFlightController_SetWorldVelocity(Word self, Word a1) { return callVia<s32>(k3_007D9EE0, game::exe::fn::render::BSP_PlaneFlightController_SetWorldVelocity, self, {a1}); }
inline s32 SessionMessage_SHIP_CREATE_Read(Word self, Word a1) { return callVia<s32>(k3_00813BD0, game::exe::fn::ships::BSP_SessionMessage_SHIP_CREATE_Read, self, {a1}); }
}
}
