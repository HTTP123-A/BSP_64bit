// xnetworka3baa0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3baa0e_types.h"

namespace game::xnetworka3baa0e {
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
inline Ref<Object_15>& g_1090AB0 = global<Ref<Object_15>>(game::exe::var::timer);
namespace exe {
inline s32 NetworkConsoleChannel_RequestDisconnect(Word self, Word a1) { return callVia<s32>(k3_00A3ADF0, game::exe::fn::network::BSP_NetworkConsoleChannel_RequestDisconnect, self, {a1}); }
inline float NetworkConsoleChannel_EstimateLatency(Word self, Word a1) { return callFloatVia(k3_00A3AEF0, game::exe::fn::network::BSP_NetworkConsoleChannel_EstimateLatency, self, {a1}); }
inline float NetworkConsoleChannel_GetAverageLatency(Word self, Word a1) { return callFloatVia(k3_00A3B0F0, game::exe::fn::network::BSP_NetworkConsoleChannel_GetAverageLatency, self, {a1}); }
inline s32 NetworkConsoleChannel_ReturnQueuesAndReset(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3B150, game::exe::fn::network::BSP_NetworkConsoleChannel_ReturnQueuesAndReset, self, {a1, a2}); }
inline bool NetworkConsoleChannel_QueuePacket(Word self, Word a1, Word a2, Word a3) { return callVia<bool>(k3_00A3B210, game::exe::fn::network::BSP_NetworkConsoleChannel_QueuePacket, self, {a1, a2, a3}); }
inline s32 NetworkConsoleSend_FindChannelByIpv4(Word self, Word a1) { return callVia<s32>(k3_00A3BB30, game::exe::fn::network::BSP_NetworkConsoleSend_FindChannelByIpv4, self, {a1}); }
inline s32 function_A4D494(Word a1) { return callVia<s32>(k3_00A4D494, game::exe::fn::network::fn_A4D494, 0, {a1}); }
inline s32 XSocketWSAGetLastError() { return callVia<s32>(k3_00A4D4E8, game::exe::fn::other::XSocketWSAGetLastError, 0); }
inline s32 XSocketHTONS(Word a1) { return callVia<s32>(k3_00A4D542, game::exe::fn::other::XSocketHTONS, 0, {a1}); }
inline s32 XSocketRecvFrom(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00A4D54E, game::exe::fn::other::XSocketRecvFrom, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 XSocketSendTo(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00A4D55A, game::exe::fn::other::XSocketSendTo, 0, {a1, a2, a3, a4, a5, a6}); }
}
}
