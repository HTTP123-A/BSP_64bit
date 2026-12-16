#pragma once
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "h7728b0_types.h"

namespace game::h7728b0 {
constexpr u32 kTable_SessionMessage19 = game::exe::var::rdata::rdata_CE74DC;   // table of functions
constexpr u32 kTable_SessionMessageRoot = game::exe::vtable::Message;   // table of functions
inline Ref<Object_6>& g_E188A8 = global<Ref<Object_6>>(game::exe::var::theGame);
namespace exe {
inline s32 SessionMessage_ConstructBase(Word self, Word a1) { return callVia<s32>(k3_0075B430, game::exe::fn::message::construct, self, {a1}); }
inline s32 Session_SendMessageToNonlocalPeer(Word self, Word a1, Word a2) { return callVia<s32>(k3_00770B50, game::exe::fn::mission::sendToPeer, self, {a1, a2}); }
inline s32 SessionTransport_FlushPeerBuffers(Word self) { return callVia<s32>(k3_007848F0, game::exe::fn::network::BSP_SessionTransport_FlushPeerBuffers, self); }
}
}
