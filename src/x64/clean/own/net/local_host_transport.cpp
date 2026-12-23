// local_host_transport.cpp - the host side of a game alone (N1 step 5d, LOCAL_SESSION.md): a skirmish is hosted by the game itself
// (role 1) and its only peer is the local player, whom the host puts into its peer list itself (MNetworkServerXLive_StartHosting
// A41D80 -> MNetwork_QueueIncomingPeer). Nothing ever travels over the network (skirmish trace 22.12: SessionTransport_SendLocked
// 783DC0 0 calls), so the host side opens no socket, registers no network key, answers no LAN probe and pumps no receive.
// The peer list, its rows and the session's messages (own queue, local_session.cpp) are as before. Check: tools/checks/host_no_sockets.py.
#include "local_host_transport_calls.h"
#include "own/shared/k3_direct.h"   // K3: direct C++ -> C++ calls (k3/k3gen.py)

namespace game::net_local_host_transport {
namespace {
// A3D480: open the host side for its peers. The exe tested the ethernet link, made the stream and the LAN probe sockets, registered a
// network key (Live) and the stream socket with the sender thread; none of that exists for the local player.
bool cNetworkServer_Open(HostSide* self, u32, u32) {
    self->liveSession = callVirtual<bool>(g_F8A2FC.get(), 103) && g_E188A8->field_218C != 0;
    g_F8A2FC->field_75 = 0;
    self->running = 1;
    self->open = 1;
    return true;
}

// A3D6F0: a step of the host side. The exe answered LAN probes and pumped the sockets' packets (slot 5, A391A0); there are none.
void cNetworkServer_Update(HostSide*, u32) {}

const x32::Fn kOpenRow = GAME_MEMBER(cNetworkServer_Open), kUpdateRow = GAME_MEMBER(cNetworkServer_Update);
x32::Rep rows[] = {
    {EXE_ROW(fn::network::BSP_cNetworkServer_Open), "net_local_host_transport", "cNetworkServer_Open", kOpenRow},
    {EXE_ROW(fn::network::BSP_cNetworkServer_Update), "net_local_host_transport", "cNetworkServer_Update", kUpdateRow},
};
extern "C" const x32::Fn k3a_00A3D480 = kOpenRow; extern "C" void k3_00A3D480(x32::Cpu& c) { k3a_00A3D480(c); }   // K3 direct target
extern "C" const x32::Fn k3a_00A3D6F0 = kUpdateRow; extern "C" void k3_00A3D6F0(x32::Cpu& c) { k3a_00A3D6F0(c); }   // K3 direct target
const bool installed = install(rows);
}  // namespace
}  // namespace game::net_local_host_transport
