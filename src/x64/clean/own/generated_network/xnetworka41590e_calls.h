// xnetworka41590e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka41590e_types.h"

namespace game::xnetworka41590e {
constexpr u32 kTable_CG = game::exe::var::rdata::rdata_CEED00;   // table of functions
constexpr u32 kTable_MNetworkClientXLive = game::exe::var::rdata::rdata_D24448;   // table of functions
constexpr u32 kTable_MNetworkClientXLive_ = game::exe::var::rdata::rdata_D2441C;   // table of functions
constexpr u32 kTable_MNetworkServerXLive = game::exe::var::rdata::rdata_D24390;   // table of functions
constexpr u32 kTable_MNetworkServerXLive_ = game::exe::var::rdata::rdata_D243C0;   // table of functions
constexpr u32 kTable_MNetworkServerXLive__ = game::exe::var::rdata::rdata_D243EC;   // table of functions
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03860;   // table of functions
constexpr u32 kText_x_x_x_x_x_x_x_x_Unregister_Key_by_MNetwo = game::exe::var::text::x_x_x_x_x_x_x_x_Unregister_Key_by_MNetwo;   // "%x%x%x%x%x%x%x%x Unregister Key by MNetworkClientXLive::DisconnectFromServerInner()"
inline Ref<Object_5>& g_E188A8 = global<Ref<Object_5>>(game::exe::var::theGame);
inline u32& g_F88A34 = global<u32>(game::exe::var::data::data_F88A34);
inline s32& g_F88A38 = global<s32>(game::exe::var::data::data_F88A38);
inline Ref<Object_4>& g_F8A2FC = global<Ref<Object_4>>(game::exe::var::networkSession);
inline Ref<Object_21>& g_F8ABE8 = global<Ref<Object_21>>(game::exe::var::users);
namespace exe {
inline s32 function_4254B0_9(Word eax_, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6, Word a7, Word a8, Word a9) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {a1, a2, a3, a4, a5, a6, a7, a8, a9}); }
inline s32 SessionTransport_EnqueueDirect(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39120, game::exe::fn::network::BSP_SessionTransport_EnqueueDirect, self, {a1, a2, a3, a4}); }
inline s32 SessionTransport_EnqueueNormal(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39160, game::exe::fn::network::BSP_SessionTransport_EnqueueNormal, self, {a1, a2, a3, a4}); }
inline s32 cNetworkClient_DisconnectFromServer(Word self) { return callVia<s32>(k3_00A39DC0, game::exe::fn::network::BSP_cNetworkClient_DisconnectFromServer, self); }
inline s32 cNetworkClient_Destruct(Word self) { return callVia<s32>(k3_00A39E30, game::exe::fn::network::BSP_cNetworkClient_Destruct, self); }
inline bool cNetworkClient_Open(Word self, Word a1) { return callVia<bool>(k3_00A39F70, game::exe::fn::network::BSP_cNetworkClient_Open, self, {a1}); }
inline bool cNetworkServer_Open(Word self, Word a1, Word a2) { return callVia<bool>(k3_00A3D480, game::exe::fn::network::BSP_cNetworkServer_Open, self, {a1, a2}); }
inline s32 cNetworkServer_Construct(Word self) { return callVia<s32>(k3_00A3DC80, game::exe::fn::network::BSP_cNetworkServer_Construct, self); }
inline Object_17* MNetworkClientXLive_Construct(Word self, Word a1) { return callVia<Object_17*>(k3_00A414D0, game::exe::fn::network::BSP_MNetworkClientXLive_Construct, self, {a1}); }
inline s32 function_A4D488(Word a1) { return callVia<s32>(k3_00A4D488, game::exe::fn::network::fn_A4D488, 0, {a1}); }
inline s32 function_A4D48E(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D48E, game::exe::fn::network::fn_A4D48E, 0, {a1, a2, a3}); }
inline s32 function_A4D494(Word a1) { return callVia<s32>(k3_00A4D494, game::exe::fn::network::fn_A4D494, 0, {a1}); }
inline s32 strncpy(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00BF9280, game::exe::fn::other::strncpy, 0, {a1, a2, a3}); }
inline s32 function_4254B0(Word eax_) { return callWith<s32>(game::exe::fn::planes::complain, {{&Cpu::eax, eax_}}, {}); }
inline s32 SessionTarget_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007839D0, game::exe::fn::ai::BSP_SessionTarget_Construct, self, {a1, a2}); }
inline s32 MNetworkClient_Destruct(Word self) { return callVia<s32>(k3_00784D60, game::exe::fn::network::BSP_MNetworkClient_Destruct, self); }
inline s32 MNetwork_Construct(Word self, Word a1) { return callVia<s32>(k3_00784F90, game::exe::fn::network::BSP_MNetwork_Construct, self, {a1}); }
inline s32 MNetworkClient_ClearHostLists(Word self) { return callVia<s32>(k3_00785170, game::exe::fn::network::BSP_MNetworkClient_ClearHostLists, self); }
inline s32 MNetwork_QueueIncomingPeer(Word self, Word a1) { return callVia<s32>(k3_00785790, game::exe::fn::network::BSP_MNetwork_QueueIncomingPeer, self, {a1}); }
inline s32 GameSettings_GetLanguageName(Word self) { return callVia<s32>(k3_008D4870, game::exe::fn::other::BSP_GameSettings_GetLanguageName, self); }
}
}
