#pragma once
#include "h7728b0_types.h"

namespace game::h7728b0 {
constexpr u32 kTable_SessionMessage19 = 0xCE74DC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = 0xCE4974;   // table of functions
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(0xE188A8);
namespace exe {
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return call<s32>(0x75B430, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return call<s32>(0x770B50, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return call<s32>(0x7848F0, self); }
}
}
