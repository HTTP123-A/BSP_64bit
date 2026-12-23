#pragma once
#include "../auto/auto_support.h"

// the words the host's network side (cNetworkServer, MNetworkServerXLive+A4) and its owners read when a game alone hosts a skirmish
namespace game::net_local_host_transport {
#pragma pack(push, 1)
struct HostSide {                             // cNetworkServer
    u8 unknown_0[0x804];
    u8 open;                                  // +804: open for its peers
    u8 unknown_805[0x13];
    u8 running;                               // +818: the receive pump may run
    u8 unknown_819[0x3F];
    s32 streamSocket;                         // +858: -1, no socket is made any more
    s32 probeSocket;                          // +85C: -1, nobody on the LAN is answered
    u8 keyRegistered;                         // +860: 0, no network key
    u8 liveSession;                           // +861: the session is a Live one (else a system link one)
};
struct NetworkSystem {                        // the platform's network system (F8A2FC)
    u8 unknown_0[0x75];
    u8 field_75;
};
struct Game {
    u8 unknown_0[0x218C];
    u8 field_218C;                            // a ranked session was asked for
};
#pragma pack(pop)
}  // namespace game::net_local_host_transport
