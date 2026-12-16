// xnetworka3c3c0e_calls.h - the functions, texts and globals of the game - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "xnetworka3c3c0e_types.h"

namespace game::xnetworka3c3c0e {
constexpr u32 kFunction_NetworkConsoleChannel_DestroySlots = 0xA3A770;
constexpr u32 kFunction_NetworkConsoleQueue820_Destroy = 0xA3A520;
constexpr u32 kFunction_NetworkConsoleQueue82c_Destroy = 0xA3A3E0;
constexpr u32 kFunction_NetworkConsoleSlot_Construct = 0xA3A330;
constexpr u32 kFunction_NetworkConsoleSlot_Destroy = 0xA3A340;
constexpr u32 kImport_EnterCriticalSection = 0xCE2218;   // import
constexpr u32 kImport_GetLastError = 0xCE2258;   // import
constexpr u32 kImport_LeaveCriticalSection = 0xCE2210;   // import
constexpr u32 kImport_Sleep = 0xCE2230;   // import
constexpr u32 kImport_lstrcpynW = 0xCE22A4;   // import
constexpr u32 kTable_NetworkConsoleSend = 0xD23F48;   // table of functions
constexpr u32 kTable_WarningManager = 0xCE37FC;   // table of functions
constexpr u32 kText_cNetworkConsoleSend_sRecvThread = 0xD23F20;   // "cNetworkConsoleSend::sRecvThread"
constexpr u32 kText_cNetworkConsoleSend_sSendThread = 0xD23EFC;   // "cNetworkConsoleSend::sSendThread"
inline Ref<Object_24>& g_E188A8 = global<Ref<Object_24>>(0xE188A8);
inline s32& g_F871B4 = global<s32>(0xF871B4);
inline Ref<Object_23>& g_F8A2FC = global<Ref<Object_23>>(0xF8A2FC);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
inline u8& g_F8ABE0 = global<u8>(0xF8ABE0);
inline u8& g_F8ABE1 = global<u8>(0xF8ABE1);
inline u8& g_F8ABE2 = global<u8>(0xF8ABE2);
inline Ref<Object_28>& g_1090AB0 = global<Ref<Object_28>>(0x1090AB0);
namespace exe {
inline s32 cNetworkConsole_OpenSockets(Word self) { return callVia<s32>(k3_00A39300, 0xA39300, self); }
inline s32 cNetworkConsole_RegisterKey(Word self) { return callVia<s32>(k3_00A39480, 0xA39480, self); }
inline s32 cNetworkConsole_UnregisterKey(Word self) { return callVia<s32>(k3_00A394C0, 0xA394C0, self); }
inline s32 cNetworkConsole_CloseSockets(Word self) { return call<s32>(0xA39500, self); }
inline Object_15* NetworkConsoleChannel_SelectSendPacket(Word self, Word a1, Word a2, Word a3, Word a4) { return call<Object_15*>(0xA3A8F0, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleChannel_WriteAckHeader(Word self, Word a1) { return call<s32>(0xA3AAB0, self, {a1}); }
inline s32 NetworkConsoleChannel_AppendReceived(Word self, Word a1, Word a2) { return callVia<s32>(k3_00A3AB30, 0xA3AB30, self, {a1, a2}); }
inline Object_10* NetworkConsoleChannel_TakeQueuedPacket(Word self, Word a1) { return callVia<Object_10*>(k3_00A3ABA0, 0xA3ABA0, self, {a1}); }
inline s32 NetworkConsoleSend_SetOption150(Word self, Word a1) { return callVia<s32>(k3_00A3AC80, 0xA3AC80, self, {a1}); }
inline s32 NetworkConsoleChannel_Reset(Word self) { return callVia<s32>(k3_00A3AD10, 0xA3AD10, self); }
inline s32 NetworkConsoleChannel_RequestDisconnect(Word self, Word a1) { return call<s32>(0xA3ADF0, self, {a1}); }
inline Object_15* NetworkConsoleChannel_ClassifyReceived(Word self, Word a1, Word a2, Word a3) { return callVia<Object_15*>(k3_00A3B5F0, 0xA3B5F0, self, {a1, a2, a3}); }
inline s32 NetworkConsoleSend_RegisterSocket(Word self, Word a1, Word a2) { return call<s32>(0xA3B7F0, self, {a1, a2}); }
inline s32 NetworkConsoleSend_ActivateFirstFreeChannel(Word self, Word a1) { return call<s32>(0xA3BAA0, self, {a1}); }
inline s32 NetworkConsoleSend_FindChannelByIpv4(Word self, Word a1) { return callVia<s32>(k3_00A3BB30, 0xA3BB30, self, {a1}); }
inline s32 NetworkConsoleSend_RemoveChannelByIpv4(Word self, Word a1) { return callVia<s32>(k3_00A3BC60, 0xA3BC60, self, {a1}); }
inline s32 NetworkConsoleSend_RecvFromLocked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3C080, 0xA3C080, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleSend_SendToLocked(Word self, Word a1, Word a2, Word a3, Word a4) { return callVia<s32>(k3_00A3C140, 0xA3C140, self, {a1, a2, a3, a4}); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<bool>(0xA3C1A0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 NetworkConsoleSend_SendWorker(Word self) { return callVia<s32>(k3_00A3C5E0, 0xA3C5E0, self); }
inline s32 NetworkConsoleSend_ReceiveWorker(Word self) { return callVia<s32>(k3_00A3CAF0, 0xA3CAF0, self); }
inline s32 NetworkConsoleSendBase_Destroy(Word self) { return call<s32>(0xA3CFA0, self); }
inline s32 cNetworkServer_AnswerLanProbes(Word self) { return callVia<s32>(k3_00A3D540, 0xA3D540, self); }
inline s32 function_A4D494(Word a1) { return call<s32>(0xA4D494, 0, {a1}); }
inline s32 XSocketWSAGetLastError() { return call<s32>(0xA4D4E8, 0); }
inline s32 XSocketHTONS(Word a1) { return call<s32>(0xA4D542, 0, {a1}); }
inline s32 XSocketRecvFrom(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xA4D54E, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 XSocketSendTo(Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<s32>(0xA4D55A, 0, {a1, a2, a3, a4, a5, a6}); }
inline s32 free(Word a1) { return call<s32>(0xBF6989, 0, {a1}); }
inline s32 destroyArray(Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xBF7C6E, 0, {a1, a2, a3, a4}); }
inline s32 function_BF7CD1(Word a1, Word a2, Word a3, Word a4, Word a5) { return call<s32>(0xBF7CD1, 0, {a1, a2, a3, a4, a5}); }
inline s32 CriticalSection_DestroyOwned(Word self) { return callVia<s32>(k3_0041CC80, 0x41CC80, self); }
inline s32 NetworkPacketStatistics_RecordReceived(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x787AA0, self, {a1, a2, a3}); }
inline s32 NetworkPacketStatistics_RecordSent(Word self, Word a1, Word a2, Word a3) { return call<s32>(0x787B00, self, {a1, a2, a3}); }
inline s32 Thread_SetDebugName(Word self, Word edx_) { return callRegisters<s32>(0x8E24F0, self, edx_); }
}
}
