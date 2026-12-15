#pragma once
#include "../auto/auto_support.h"

namespace game::h7728b0 {
#pragma pack(push, 1)
struct PeerNode {
    Ref<PeerNode> next, before;
    s32 peer;
};
struct SessionTransport {
    u8 unknown_0[0xC];
    Ref<PeerNode> peers;                                                  // head of a ring
};
struct Session {
    u8 unknown_0[0x188];
    Ref<SessionTransport> transport;
    Ref<SessionTransport> fallbackTransport;
};
static_assert(sizeof(Session) == 0x190);
struct GameClosedMessage {
    s32 vtable;
    s32 field_4;
    u8 unknown_8[0x10];
    u8 reason;
    u8 unknown_19[0x3];
};
static_assert(sizeof(GameClosedMessage) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x1EE4];
    u8 field_1EE4;
    u8 unknown_1EE5[0x3];
};
#pragma pack(pop)
}
