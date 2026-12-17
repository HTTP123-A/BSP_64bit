#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "ha3e000_types.h"

namespace game::ha3e000 {
constexpr u32 kTable_Session = game::exe::var::rdata::rdata_D03860;   // table of functions
inline Ref<Object_6>& g_F8A2FC = global<Ref<Object_6>>(game::exe::var::networkSession);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
namespace exe {
inline s32 NetworkConsoleBase_HandlePacket(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39060, game::exe::fn::network::BSP_NetworkConsoleBase_HandlePacket, self, {a1, a2, a3, a4}); }
inline s32 SessionTransport_EnqueueNormal(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A39160, game::exe::fn::network::BSP_SessionTransport_EnqueueNormal, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3BBB0, game::exe::fn::network::BSP_NetworkConsoleSend_RequestDisconnectByIpv4, self, {a1, a2}); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_00A3C1A0, game::exe::fn::network::BSP_NetworkConsoleSend_EnqueuePacket, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_A3DFC0(Word self, Word a1) { return callVia<s32>(k3_00A3DFC0, game::exe::fn::network::fn_A3DFC0, self, {a1}); }
inline s32 function_A4D49A(Word a1, Word a2, Word a3) { return callVia<s32>(k3_00A4D49A, game::exe::fn::network::fn_A4D49A, 0, {a1, a2, a3}); }
inline s32 XSocketHTONS(Word a1) { return callVia<s32>(k3_00A4D542, game::exe::fn::other::XSocketHTONS, 0, {a1}); }
inline s32 WideString_Destruct(Word self) { return callVia<s32>(k3_00436430, game::exe::fn::other::BSP_WideString_Destruct, self); }
inline s32 SessionTarget_Construct(Word self, Word a1, Word a2) { return callVia<s32>(k3_007839D0, game::exe::fn::ai::BSP_SessionTarget_Construct, self, {a1, a2}); }
}
}
