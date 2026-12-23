// local_session.cpp - the local session, N1 step 5b (MOD/agents/sub/step2b/N1_network_retire/LOCAL_SESSION.md): what the game sends
// goes to its own queue as a copy it owns. Alone (campaign, role 0) that is all; a skirmish alone is a host without peers (role 1): the
// host also hands host messages to the sender's observers. There is no client (role 2) any more: its branches are gone.
// The drains of the same queue are in session_pump_receive_queue.cpp; the list itself in session_queue.h.
#include "local_session_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)
#include "session_queue.h"

namespace game::net_local_session {
namespace {
using List = net::session_queue::GuestList<Session, SessionMessage>;

// 76E520: a copy of the message goes into the queue. The copy is made by the message's own codec (written to a bit stream, read back by
// 768530), so the queue never holds what the sender owns; it gets the sender's session id and the current step.
void Session_EnqueueIncomingMessage(Session* self, SessionMessage* message, Session* sender) {
    BitWriter writer{};
    writer.data = writer.cursor = addressOf(writer.bytes);
    writer.room = kStreamBytes;
    callVirtual(message, 1 /* Write */, {addressOf(&writer)});
    BitReader reader{game::exe::var::rdata::rdata_D0385C, writer.data, kStreamBytes, writer.data, 0, 0, {}};
    SessionMessage* const copy = exe::SessionMessage_CreateFromBitStream(&reader);
    copy->source = sender->id;
    copy->tick = g_stepNumber;
    copy->field_14 = message->field_14;
    List list{self};
    net::local_queue::insert(list, copy);
    if (reader.ownsData) exe::freeBlock(reader.data);
}

// 77C2A0: a send. Receivers (mask, 0 = the default): 1 the game itself, 2 the host, 4 the others. Alone everything is for the game
// itself; to the others only = nobody. The host is the game itself too, and it also hands a message for the others to the observers of
// the sender (one each, stamped with the sender's id).
void Session_RouteMessage(Session* self, SessionMessage* message, u32 mask, s32* to) {
    Game* const game = g_E188A8.get();
    if (!game || game->state < 10) return;
    if (callVirtual<bool>(self, 23, {5}) && self->field_528 >= 0 && callVirtual<bool>(self, 23, {28})) callVirtual(message, 3, {211});
    u32 value = mask != 0u ? mask : g_E0AF1C;
    const s32 role = game->session.role;
    if (value == 4u && role != 1) return;
    if (role == 0) value = 1u;
    else if (value & 2 && !(value & 1)) value = u8(value | 1);
    if (g_E18DB7 != 0 && callVirtual<bool>(message, 3, {73})) message->field_1C = 1;
    if (role == 1 && value & 4) {
        ObserverNode* const head = self->observers.get();
        for (ObserverNode* node = head->next.get(); node != head; node = node->next.get()) {
            message->source = self->id;
            exe::Session_SendMessageToNonlocalPeer(&game->session, node->peer->id, message);
        }
    }
    if (value & 1) {
        Session_EnqueueIncomingMessage(&game->session, message, self);
        if (to) *to = 0;
    }
}

const x32::Fn kEnqueueRow = GAME_MEMBER(Session_EnqueueIncomingMessage), kRouteRow = GAME_MEMBER(Session_RouteMessage);
x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_Session_EnqueueIncomingMessage), "net_local_session", "Session_EnqueueIncomingMessage", kEnqueueRow},
    {EXE_ROW(fn::message::sendToHost), "net_local_session", "Session_RouteMessage", kRouteRow},
};
extern "C" const x32::Fn k3a_0076E520 = kEnqueueRow; extern "C" void k3_0076E520(x32::Cpu& c) { k3a_0076E520(c); }   // K3 direct target
extern "C" const x32::Fn k3a_0077C2A0 = kRouteRow; extern "C" void k3_0077C2A0(x32::Cpu& c) { k3a_0077C2A0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::net_local_session
