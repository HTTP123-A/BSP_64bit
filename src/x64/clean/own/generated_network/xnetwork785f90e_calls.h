// xnetwork785f90e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetwork785f90e_types.h"

namespace game::xnetwork785f90e {
constexpr u32 kTable_SessionMessage15 = 0xD02FBC;   // table of functions
constexpr u32 kTable_SessionMessage16 = 0xD02FD0;   // table of functions
inline Ref<Object_10>& g_E188A8 = global<Ref<Object_10>>(0xE188A8);
namespace exe {
inline float Math_InterpolateClamped(Word a1, Word a2, Word a3, Word a4, Word a5) { return callFloat(0x419010, 0, {a1, a2, a3, a4, a5}); }
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, 0x75B430, self, {a1}); }
inline s32 function_76A9F0(Word self, Word a1, Word a2) { return callVia<s32>(k3_0076A9F0, 0x76A9F0, self, {a1, a2}); }
inline s32 SessionTransport_SendLocked(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783DC0, 0x783DC0, self, {a1, a2}); }
inline s32 GamePeerRow_SendConnTestProbes(Word self, Word a1) { return callVia<s32>(k3_00786150, 0x786150, self, {a1}); }
inline s32 SmoothedRemainderTriplet_Update(Word self, Word a1, Word a2) { return callVia<s32>(k3_007862C0, 0x7862C0, self, {a1, a2}); }
inline SessionMessage* SessionMessage_CONNSTATE_ConstructFromRows(Word self, Word a1) { return callVia<SessionMessage*>(k3_00786390, 0x786390, self, {a1}); }
inline s32 GamePeerRow_UpdateQuality(Word self) { return callVia<s32>(k3_007865D0, 0x7865D0, self); }
inline s32 GamePeerRows_Reset(Word self, Word a1) { return callVia<s32>(k3_007868C0, 0x7868C0, self, {a1}); }
}
}
