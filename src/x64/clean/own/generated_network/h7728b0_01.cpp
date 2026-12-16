// by hand: fix_network, 15.12.2026; the judge: weak
#include "h7728b0_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::h7728b0 {
namespace {
// 7728B0
void Session_BroadcastGameClosed(Session* self, u8 reason) {
    SessionTransport* const transport = self->transport.get();
    // the first peer is the host himself
    for (PeerNode* node = transport->peers->next->next.get(); node != transport->peers.get(); node = node->next.get()) {
        GameClosedMessage message{};
        exe::SessionMessage_ConstructBase(&message, 19);
        message.field_4 = 1;
        message.vtable = kTable_SessionMessage19;
        message.reason = reason;
        exe::Session_SendMessageToNonlocalPeer(self, node->peer, &message);
        message.vtable = kTable_SessionMessageRoot;
    }
    exe::SessionTransport_FlushPeerBuffers(self->transport ? self->transport : self->fallbackTransport);
    if (reason == 0) g_E188A8->field_1EE4 = 1;
}

x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_BroadcastGameClosed), "auto_network", "Session_BroadcastGameClosed", GAME_MEMBER(Session_BroadcastGameClosed)},
};
extern "C" const x32::Fn k3a_007728B0 = GAME_MEMBER(Session_BroadcastGameClosed); extern "C" void k3_007728B0(x32::Cpu& c) { k3a_007728B0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}
