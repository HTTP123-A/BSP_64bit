// xnetworka3baa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3baa0e_types.h"

namespace game::xnetworka3baa0e {
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
inline Ref<Object_15>& g_1090AB0 = global<Ref<Object_15>>(0x1090AB0);
namespace exe {
inline s32 NetworkConsoleChannel_RequestDisconnect(Word self, Word a1) { return call<s32>(0xA3ADF0, self, {a1}); }
inline float NetworkConsoleChannel_EstimateLatency(Word self, Word a1) { return callFloat(0xA3AEF0, self, {a1}); }
inline float NetworkConsoleChannel_GetAverageLatency(Word self, Word a1) { return callFloatVia(k3_00A3B0F0, 0xA3B0F0, self, {a1}); }
inline s32 NetworkConsoleChannel_ReturnQueuesAndReset(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3B150, 0xA3B150, self, {a1, a2}); }
inline bool NetworkConsoleChannel_QueuePacket(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00A3B210, 0xA3B210, self, {a1, a2, a3}); }
inline s32 NetworkConsoleSend_FindChannelByIpv4(Word self, Word a1) { return callVia<s32>(k3_00A3BB30, 0xA3BB30, self, {a1}); }
inline s32 function_A4D494(Word a1) { return call<s32>(0xA4D494, 0, {a1}); }
inline s32 XSocketWSAGetLastError() { return call<s32>(0xA4D4E8, 0); }
inline s32 XSocketHTONS(Word a1) { return call<s32>(0xA4D542, 0, {a1}); }
inline s32 XSocketRecvFrom(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xA4D54E, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 XSocketSendTo(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xA4D55A, 0, {a1, a2, a3, a4, a5, a6}); }
}
}
