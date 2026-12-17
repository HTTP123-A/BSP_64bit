#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_broadcast_start_gate_state {
#pragma pack(push, 1)
struct Session;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct Session {
    u8 unknown_0[0xF4];
    s32 role;
};
static_assert(sizeof(Session) == 0xF8);
struct Object_3 {
    u8 unknown_0[0x19CC];
    Ref<Object_4> field_19CC;
};
static_assert(sizeof(Object_3) == 0x19D0);
struct Object_4 {
    u8 unknown_0[0x34];
    Ref<Object_5> field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
    Ref<Object_6> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct Object_6 {
    u8 unknown_0[0x15C];
    s32 field_15C;
};
static_assert(sizeof(Object_6) == 0x160);
#pragma pack(pop)
}
