// xnetworka41270e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka41270e_types.h"

namespace game::xnetworka41270e {
constexpr u32 kTable_MNetworkClientXLive = game::exe::var::rdata::rdata_D24448;   // table of functions
constexpr u32 kTable_MNetworkClientXLive_ = game::exe::var::rdata::rdata_D2441C;   // table of functions
constexpr u32 kTable_MNetworkServerXLive = game::exe::var::rdata::rdata_D24390;   // table of functions
constexpr u32 kTable_MNetworkServerXLive_ = game::exe::var::rdata::rdata_D243EC;   // table of functions
constexpr u32 kTable_MNetworkServerXLive__ = game::exe::var::rdata::rdata_D243C0;   // table of functions
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03860;   // table of functions
constexpr u32 kTable_SessionSearchResult = game::exe::var::rdata::rdata_CEED04;   // table of functions
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
namespace exe {
inline s32 cNetworkClient_Construct(Word self) { return callVia<s32>(k3_00A39570, game::exe::fn::network::BSP_cNetworkClient_Construct, self); }
inline s32 cNetworkClient_Update(Word self, Word a1) { return callVia<s32>(k3_00A39D10, game::exe::fn::network::BSP_cNetworkClient_Update, self, {a1}); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3BBB0, game::exe::fn::network::BSP_NetworkConsoleSend_RequestDisconnectByIpv4, self, {a1, a2}); }
inline float NetworkConsoleSend_EstimateLatencyByIpv4(Word self, Word a1, Word a2) { return callFloatVia(k3_00A3BDA0, game::exe::fn::network::BSP_NetworkConsoleSend_EstimateLatencyByIpv4, self, {a1, a2}); }
inline float NetworkConsoleSend_GetProfileValueByIpv4(Word self, Word a1) { return callFloatVia(k3_00A3BE60, game::exe::fn::network::BSP_NetworkConsoleSend_GetProfileValueByIpv4, self, {a1}); }
inline s32 NetworkConsoleSend_GetPendingCountByIpv4(Word self, Word a1) { return callVia<s32>(k3_00A3BEE0, game::exe::fn::network::BSP_NetworkConsoleSend_GetPendingCountByIpv4, self, {a1}); }
inline s32 cNetworkServer_Destruct(Word self) { return callVia<s32>(k3_00A3DCF0, game::exe::fn::network::BSP_cNetworkServer_Destruct, self); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
inline s32 SessionTarget_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007839D0, game::exe::fn::ai::BSP_SessionTarget_Construct, self, {a1, a2}); }
inline s32 MNetwork_Destruct(Word self) { return callVia<s32>(k3_007844E0, game::exe::fn::network::BSP_MNetwork_Destruct, self); }
inline s32 MNetworkClient_Construct(Word self, Word a1) { return callVia<s32>(k3_00785B80, game::exe::fn::network::BSP_MNetworkClient_Construct, self, {a1}); }
inline s32 MNetwork_AppendPeer(Word self, Word a1) { return callVia<s32>(k3_00785C10, game::exe::fn::network::BSP_MNetwork_AppendPeer, self, {a1}); }
}
}
