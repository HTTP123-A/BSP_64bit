// xnetworka3c3c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3c3c0e_types.h"

namespace game::xnetworka3c3c0e {
constexpr u32 kFunction_NetworkConsoleChannel_DestroySlots = game::exe::fn::network::BSP_NetworkConsoleChannel_DestroySlots;
constexpr u32 kFunction_NetworkConsoleQueue820_Destroy = game::exe::fn::network::BSP_NetworkConsoleQueue820_Destroy;
constexpr u32 kFunction_NetworkConsoleQueue82c_Destroy = game::exe::fn::network::BSP_NetworkConsoleQueue82c_Destroy;
constexpr u32 kFunction_NetworkConsoleSlot_Construct = game::exe::fn::network::BSP_NetworkConsoleSlot_Construct;
constexpr u32 kFunction_NetworkConsoleSlot_Destroy = game::exe::fn::network::BSP_NetworkConsoleSlot_Destroy;
constexpr u32 kImport_EnterCriticalSection = game::exe::var::imports::enterCriticalSection;   // import
constexpr u32 kImport_GetLastError = game::exe::var::import::kernel32_GetLastError;   // import
constexpr u32 kImport_LeaveCriticalSection = game::exe::var::imports::leaveCriticalSection;   // import
constexpr u32 kImport_Sleep = game::exe::var::import::kernel32_Sleep;   // import
constexpr u32 kImport_lstrcpynW = game::exe::var::import::kernel32_lstrcpynW;   // import
constexpr u32 kTable_NetworkConsoleSend = game::exe::var::rdata::rdata_D23F48;   // table of functions
constexpr u32 kTable_WarningManager = game::exe::var::rdata::rdata_CE37FC;   // table of functions
constexpr u32 kText_cNetworkConsoleSend_sRecvThread = game::exe::var::text::cNetworkConsoleSend_sRecvThread;   // "cNetworkConsoleSend::sRecvThread"
constexpr u32 kText_cNetworkConsoleSend_sSendThread = game::exe::var::text::cNetworkConsoleSend_sSendThread;   // "cNetworkConsoleSend::sSendThread"
inline Ref<Object_24>& g_E188A8 = global<Ref<Object_24>>(game::exe::var::theGame);
inline s32& g_F871B4 = global<s32>(game::exe::var::data::data_F871B4);
inline Ref<Object_23>& g_F8A2FC = global<Ref<Object_23>>(game::exe::var::networkSession);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(game::exe::var::data::data_F8ABDC);
inline u8& g_F8ABE0 = global<u8>(game::exe::var::data::data_F8ABE0);
inline u8& g_F8ABE1 = global<u8>(game::exe::var::data::data_F8ABE1);
inline u8& g_F8ABE2 = global<u8>(game::exe::var::data::data_F8ABE2);
inline Ref<Object_28>& g_1090AB0 = global<Ref<Object_28>>(game::exe::var::timer);
namespace exe {
inline s32 cNetworkConsole_OpenSockets(Word self) { return callVia<s32>(k3_00A39300, game::exe::fn::network::BSP_cNetworkConsole_OpenSockets, self); }
inline s32 cNetworkConsole_RegisterKey(Word self) { return callVia<s32>(k3_00A39480, game::exe::fn::network::BSP_cNetworkConsole_RegisterKey, self); }
inline s32 cNetworkConsole_UnregisterKey(Word self) { return callVia<s32>(k3_00A394C0, game::exe::fn::network::BSP_cNetworkConsole_UnregisterKey, self); }
inline s32 cNetworkConsole_CloseSockets(Word self) { return callVia<s32>(k3_00A39500, game::exe::fn::network::BSP_cNetworkConsole_CloseSockets, self); }
inline Object_15* NetworkConsoleChannel_SelectSendPacket(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<Object_15*>(k3_00A3A8F0, game::exe::fn::network::BSP_NetworkConsoleChannel_SelectSendPacket, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleChannel_WriteAckHeader(Word self, Word a1) { return callVia<s32>(k3_00A3AAB0, game::exe::fn::network::BSP_NetworkConsoleChannel_WriteAckHeader, self, {a1}); }
inline s32 NetworkConsoleChannel_AppendReceived(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3AB30, game::exe::fn::network::BSP_NetworkConsoleChannel_AppendReceived, self, {a1, a2}); }
inline Object_10* NetworkConsoleChannel_TakeQueuedPacket(Word self, Word a1) { return callVia<Object_10*>(k3_00A3ABA0, game::exe::fn::network::BSP_NetworkConsoleChannel_TakeQueuedPacket, self, {a1}); }
inline s32 NetworkConsoleSend_SetOption150(Word self, Word a1) { return callVia<s32>(k3_00A3AC80, game::exe::fn::network::BSP_NetworkConsoleSend_SetOption150, self, {a1}); }
inline s32 NetworkConsoleChannel_Reset(Word self) { return callVia<s32>(k3_00A3AD10, game::exe::fn::network::BSP_NetworkConsoleChannel_Reset, self); }
inline s32 NetworkConsoleChannel_RequestDisconnect(Word self, Word a1) { return callVia<s32>(k3_00A3ADF0, game::exe::fn::network::BSP_NetworkConsoleChannel_RequestDisconnect, self, {a1}); }
inline Object_15* NetworkConsoleChannel_ClassifyReceived(Word self, Word a1, Word a2, Word a3) { return callVia<Object_15*>(k3_00A3B5F0, game::exe::fn::network::BSP_NetworkConsoleChannel_ClassifyReceived, self, {a1, a2, a3}); }
inline s32 NetworkConsoleSend_RegisterSocket(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3B7F0, game::exe::fn::network::BSP_NetworkConsoleSend_RegisterSocket, self, {a1, a2}); }
inline s32 NetworkConsoleSend_ActivateFirstFreeChannel(Word self, Word a1) { return callVia<s32>(k3_00A3BAA0, game::exe::fn::network::BSP_NetworkConsoleSend_ActivateFirstFreeChannel, self, {a1}); }
inline s32 NetworkConsoleSend_FindChannelByIpv4(Word self, Word a1) { return callVia<s32>(k3_00A3BB30, game::exe::fn::network::BSP_NetworkConsoleSend_FindChannelByIpv4, self, {a1}); }
inline s32 NetworkConsoleSend_RemoveChannelByIpv4(Word self, Word a1) { return callVia<s32>(k3_00A3BC60, game::exe::fn::network::BSP_NetworkConsoleSend_RemoveChannelByIpv4, self, {a1}); }
inline s32 NetworkConsoleSend_RecvFromLocked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3C080, game::exe::fn::network::BSP_NetworkConsoleSend_RecvFromLocked, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleSend_SendToLocked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3C140, game::exe::fn::network::BSP_NetworkConsoleSend_SendToLocked, self, {a1, a2, a3, a4}); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<bool>(k3_00A3C1A0, game::exe::fn::network::BSP_NetworkConsoleSend_EnqueuePacket, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 NetworkConsoleSend_SendWorker(Word self) { return callVia<s32>(k3_00A3C5E0, game::exe::fn::network::BSP_NetworkConsoleSend_SendWorker, self); }
inline s32 NetworkConsoleSend_ReceiveWorker(Word self) { return callVia<s32>(k3_00A3CAF0, game::exe::fn::network::BSP_NetworkConsoleSend_ReceiveWorker, self); }
inline s32 NetworkConsoleSendBase_Destroy(Word self) { return callVia<s32>(k3_00A3CFA0, game::exe::fn::network::BSP_NetworkConsoleSendBase_Destroy, self); }
inline s32 cNetworkServer_AnswerLanProbes(Word self) { return callVia<s32>(k3_00A3D540, game::exe::fn::network::BSP_cNetworkServer_AnswerLanProbes, self); }
inline s32 function_A4D494(Word a1) { return callVia<s32>(k3_00A4D494, game::exe::fn::network::fn_A4D494, 0, {a1}); }
inline s32 XSocketWSAGetLastError() { return callVia<s32>(k3_00A4D4E8, game::exe::fn::other::XSocketWSAGetLastError, 0); }
inline s32 XSocketHTONS(Word a1) { return callVia<s32>(k3_00A4D542, game::exe::fn::other::XSocketHTONS, 0, {a1}); }
inline s32 XSocketRecvFrom(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00A4D54E, game::exe::fn::other::XSocketRecvFrom, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 XSocketSendTo(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return callVia<s32>(k3_00A4D55A, game::exe::fn::other::XSocketSendTo, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 free(Word a1) { return call<s32>(game::exe::fn::crt::free, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(game::exe::fn::other::fn_BF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(game::exe::fn::other::fn_BF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, game::exe::fn::effects::endLock, self); }
inline s32 NetworkPacketStatistics_RecordReceived(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00787AA0, game::exe::fn::network::BSP_NetworkPacketStatistics_RecordReceived, self, {a1, a2, a3}); }
inline s32 NetworkPacketStatistics_RecordSent(Word self, Word a1, Word a2, Word a3) { return callVia<s32>(k3_00787B00, game::exe::fn::network::BSP_NetworkPacketStatistics_RecordSent, self, {a1, a2, a3}); }
inline s32 Thread_SetDebugName(Word self, Word edx_) { return callRegistersVia<s32>(k3_008E24F0, game::exe::fn::other::BSP_Thread_SetDebugName, self, edx_); }
}
}
