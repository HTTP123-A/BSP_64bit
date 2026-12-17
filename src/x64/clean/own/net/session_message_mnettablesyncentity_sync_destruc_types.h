#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_message_mnettablesyncentity_sync_destruc {
#pragma pack(push, 1)
struct Object_2;
struct SessionMessage;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct SessionMessage {
    s32 vtable;
    u8 unknown_4[0x18];
    Object_2 direction;
    String field_28;
};
static_assert(sizeof(SessionMessage) == 0x30);
#pragma pack(pop)
}
