#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_message_landfort_create_create_entity {
#pragma pack(push, 1)
struct SessionMessage;
struct Object_2;
struct UnitInstance;

struct SessionMessage {
    u8 unknown_0[0x1C];
    u16 direction;
    u16 field_1E;
    u8 unknown_20[0xA0];
    s32 field_C0;
};
static_assert(sizeof(SessionMessage) == 0xC4);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
#pragma pack(pop)
}
