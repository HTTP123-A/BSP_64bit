#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_dispatch_entity_message_to_member {
#pragma pack(push, 1)
struct Session;
struct Object_2;

struct Session {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Session) == 0x4);
struct Object_2 {
    u8 unknown_0[0x20];
    u8 field_20;
    u8 unknown_21[0x3];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
};
static_assert(sizeof(Object_2) == 0x34);
#pragma pack(pop)
}
