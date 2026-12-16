// xplanes6d4370e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xplanes6d4370e_types.h"

namespace game::xplanes6d4370e {
constexpr u32 kTable_ReconPlaneUnitInstance = 0xD00058;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance_ = 0xD00050;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance__ = 0xD0004C;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance___ = 0xD00044;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance____ = 0xD0002C;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance_____ = 0xD00028;   // table of functions
constexpr u32 kTable_ReconPlaneUnitInstance______ = 0xCFFFE8;   // table of functions
constexpr u32 kTable_SessionMessage = 0xCF8EB8;   // table of functions
inline s32& g_CE2220 = global<s32>(0xCE2220);
namespace exe {
inline s32 free(Word a1) { return call<s32>(0xBF65AC, 0, {a1}); }
inline s32 BitCursor_ReadSignedDword(Word self, Word a1, Word a2) { return call<s32>(0x428D30, self, {a1, a2}); }
inline s32 BitCursor_ReadWordBits(Word self, Word a1, Word a2) { return call<s32>(0x428E30, self, {a1, a2}); }
inline s32 BitCursor_WriteUnsignedDwordBits(Word self, Word a1, Word a2) { return call<s32>(0x429070, self, {a1, a2}); }
inline s32 BitCursor_WriteWordBits(Word self, Word a1, Word a2) { return call<s32>(0x429120, self, {a1, a2}); }
inline s32 PlaneUnitInstance_Construct(Word self, Word a1, Word a2) { return call<s32>(0x7CFD20, self, {a1, a2}); }
inline s32 PlaneFlightController_SetForwardSpeed(Word self, Word a1) { return callVia<s32>(k3_007D9E80, 0x7D9E80, self, {a1}); }
inline s32 PlaneFlightController_SetWorldVelocity(Word self, Word a1) { return callVia<s32>(k3_007D9EE0, 0x7D9EE0, self, {a1}); }
inline s32 SessionMessage_SHIP_CREATE_Read(Word self, Word a1) { return callVia<s32>(k3_00813BD0, 0x813BD0, self, {a1}); }
}
}
