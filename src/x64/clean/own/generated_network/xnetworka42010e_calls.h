// xnetworka42010e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka42010e_types.h"

namespace game::xnetworka42010e {
constexpr u32 kTable_MNetworkClientXLive = game::exe::var::rdata::rdata_D24674;   // table of functions
constexpr u32 kTable_XLiveTaskStubPair = game::exe::var::rdata::rdata_D24764;   // table of functions
constexpr u32 kText_MNetworkClientXLive_ConnectToServerInner = game::exe::var::text::MNetworkClientXLive_ConnectToServerInner;   // "MNetworkClientXLive::ConnectToServerInner"
inline s32& g_E0E3F0 = global<s32>(game::exe::var::data::data_E0E3F0);
namespace exe {
inline s32 cNetworkClient_SendConnect(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A39870, game::exe::fn::network::BSP_cNetworkClient_SendConnect, self, {a1, a2}); }
inline s32 cNetworkClient_SetServerAddress(Word self, Word a1) { return callVia<s32>(k3_00A39D40, game::exe::fn::network::BSP_cNetworkClient_SetServerAddress, self, {a1}); }
inline s32 XLiveHostInfo_Assign(Word self, Word a1) { return callVia<s32>(k3_00A41880, game::exe::fn::network::BSP_XLiveHostInfo_Assign, self, {a1}); }
inline Object_9* MNetworkServerXLive_Construct(Word self, Word a1) { return callVia<Object_9*>(k3_00A41CE0, game::exe::fn::network::BSP_MNetworkServerXLive_Construct, self, {a1}); }
inline s32 STL_ListInt_RemoveValue(Word self, Word a1) { return callVia<s32>(k3_00A421E0, game::exe::fn::other::STL_ListInt_RemoveValue, self, {a1}); }
inline s32 XLiveSession_StartQosListen(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A49C10, game::exe::fn::network::BSP_XLiveSession_StartQosListen, self, {a1, a2, a3}); }
inline s32 XLiveSession_StopQosListen(Word self) { return callVia<s32>(k3_00A49C80, game::exe::fn::network::BSP_XLiveSession_StopQosListen, self); }
inline s32 XLiveSession_Delete(Word self) { return callVia<s32>(k3_00A4ADC0, game::exe::fn::network::BSP_XLiveSession_Delete, self); }
inline s32 function_A4D48E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D48E, game::exe::fn::network::fn_A4D48E, 0, {a1, a2, a3}); }
inline s32 function_A4D494(Word a1) { return callVia<s32>(k3_00A4D494, game::exe::fn::network::fn_A4D494, 0, {a1}); }
inline s32 function_A4D4CA() { return callVia<s32>(k3_00A4D4CA, game::exe::fn::network::fn_A4D4CA, 0); }
inline s32 free_BF65AC(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 function_4254B0(Word eax_, Word a1) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1}); }
inline s32 LanHostRecord_SetBlob88(Word self, Word a1, Word a2) { return callVia<s32>(k3_00783540, game::exe::fn::other::BSP_LanHostRecord_SetBlob88, self, {a1, a2}); }
inline s32 MNetwork_QueuePeerRemoval(Word self, Word a1) { return callVia<s32>(k3_007857F0, game::exe::fn::network::BSP_MNetwork_QueuePeerRemoval, self, {a1}); }
inline s32 MNetworkClient_PushPendingHost(Word self, Word a1) { return callVia<s32>(k3_00785EE0, game::exe::fn::network::BSP_MNetworkClient_PushPendingHost, self, {a1}); }
}
}
