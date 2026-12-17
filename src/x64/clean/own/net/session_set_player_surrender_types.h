#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_set_player_surrender {
#pragma pack(push, 1)
struct Session;
struct Object_3;
struct SessionTransport;
struct WarningManager;

struct Session {
    u8 unknown_0[0xF4];
    s32 role;
    u8 unknown_F8[0x90];
    Ref<SessionTransport> transport;
};
static_assert(sizeof(Session) == 0x18C);
struct Object_3 {
    u8 unknown_0[0x1B];
    u8 field_1B;
    u8 unknown_1C[0x4];
    s32 field_20;
};
static_assert(sizeof(Object_3) == 0x24);
struct SessionTransport {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionTransport) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
