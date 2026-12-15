#pragma once
#include "ha3e000_types.h"

namespace game::ha3e000 {
constexpr u32 kTable_Session = 0xD03860;   // table of functions
inline Ref<Object_6>& g_F8A2FC = global<Ref<Object_6>>(0xF8A2FC);
inline Ref<NetworkConsoleSend>& g_F8ABDC = global<Ref<NetworkConsoleSend>>(0xF8ABDC);
namespace exe {
inline s32 NetworkConsoleBase_HandlePacket(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA39060, self, {a1, a2, a3, a4}); }
inline s32 SessionTransport_EnqueueNormal(Word self, Word a1, Word a2, Word a3, Word a4) { return call<s32>(0xA39160, self, {a1, a2, a3, a4}); }
inline s32 NetworkConsoleSend_RequestDisconnectByIpv4(Word self, Word a1, Word a2) { return call<s32>(0xA3BBB0, self, {a1, a2}); }
inline bool NetworkConsoleSend_EnqueuePacket(Word self, Word a1, Word a2, Word a3, Word a4, Word a5, Word a6) { return call<bool>(0xA3C1A0, self, {a1, a2, a3, a4, a5, a6}); }
inline s32 function_A3DFC0(Word self, Word a1) { return call<s32>(0xA3DFC0, self, {a1}); }
inline s32 function_A4D49A(Word a1, Word a2, Word a3) { return call<s32>(0xA4D49A, 0, {a1, a2, a3}); }
inline s32 XSocketHTONS(Word a1) { return call<s32>(0xA4D542, 0, {a1}); }
inline s32 WideString_Destruct(Word self) { return call<s32>(0x436430, self); }
inline s32 SessionTarget_Construct(Word self, Word a1, Word a2) { return call<s32>(0x7839D0, self, {a1, a2}); }
}
}
