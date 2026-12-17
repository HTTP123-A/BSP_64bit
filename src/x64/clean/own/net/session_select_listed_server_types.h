#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_select_listed_server {
#pragma pack(push, 1)
struct Session;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct Session {
    u8 unknown_0[0x100];
    u32 field_100;
    u8 unknown_104[0x21];
    u8 field_125;
    u8 unknown_126[0x1];
    u8 field_127;
    u8 unknown_128[0x1];
    u8 field_129;
    u8 unknown_12A[0x3F];
    u8 field_169;
    u8 unknown_16A[0x6];
    s32 field_170;
    s32 field_174;
    u8 unknown_178[0x14];
    s32 fallbackTransport;
};
static_assert(sizeof(Session) == 0x190);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_3>> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x20];
    Ref<Object_4> field_20;
};
static_assert(sizeof(Object_3) == 0x24);
struct Object_4 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x20];
    u8 field_25;
    u8 unknown_26[0x1];
    u8 field_27;
    u8 unknown_28[0x1];
    u8 field_29;
    u8 unknown_2A[0x3F];
    u8 field_69;
    u8 unknown_6A[0x6];
    s32 field_70;
    s32 field_74;
};
static_assert(sizeof(Object_4) == 0x78);
struct Object_5 {
    u8 unknown_0[0x5FC];
    s32 field_5FC;
    String field_600;
};
static_assert(sizeof(Object_5) == 0x608);
#pragma pack(pop)
}
