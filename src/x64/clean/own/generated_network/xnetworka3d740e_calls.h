// xnetworka3d740e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3d740e_types.h"

namespace game::xnetworka3d740e {
constexpr u32 kTable_BSP = game::exe::var::rdata::rdata_D23F60;   // table of functions
inline Ref<Object_10>& g_F8A2FC = global<Ref<Object_10>>(game::exe::var::networkSession);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
namespace exe {
inline s32 cNetworkConsole_Construct(Word self) { return callVia<s32>(k3_00A390E0, game::exe::fn::network::BSP_cNetworkConsole_Construct, self); }
inline s32 cNetworkConsole_UnregisterKey(Word self) { return callVia<s32>(k3_00A394C0, game::exe::fn::network::BSP_cNetworkConsole_UnregisterKey, self); }
inline s32 cNetworkConsole_CloseSockets(Word self) { return callVia<s32>(k3_00A39500, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets, self); }
inline s32 function_A39550(Word self) { return callVia<s32>(k3_00A39550, game::exe::fn::network::fn_A39550, self); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3BBB0, game::exe::fn::network::BSP_NetworkConsoleSend_RequestDisconnectByIpv4, self, {a1, a2}); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_00A3C1A0, game::exe::fn::network::BSP_NetworkConsoleSend_EnqueuePacket, self, {a1, a2, a3, a4, a5, a6}); }
inline Object_7* function_A3D980() { return callVia<Object_7*>(k3_00A3D980, game::exe::fn::other::fn_A3D980, 0); }
inline Object_13* function_A3DA20(Word a1, Word a2, Word a3) { return callVia<Object_13*>(k3_00A3DA20, game::exe::fn::network::fn_A3DA20, 0, {a1, a2, a3}); }
inline s32 function_A3DEE0(Word self, Word a1) { return callVia<s32>(k3_00A3DEE0, game::exe::fn::other::fn_A3DEE0, self, {a1}); }
inline s32 cNetworkServer_HandlePacket(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3E000, game::exe::fn::network::BSP_cNetworkServer_HandlePacket, self, {a1, a2, a3, a4}); }
inline s32 function_A4D488(Word a1) { return callVia<s32>(k3_00A4D488, game::exe::fn::network::fn_A4D488, 0, {a1}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::ship::deleteSlot, 0, {a1}); }
}
}
