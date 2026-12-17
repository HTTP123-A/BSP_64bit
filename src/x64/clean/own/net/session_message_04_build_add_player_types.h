#pragma once
#include "../auto/auto_support.h"

namespace game::net_session_message_04_build_add_player {
#pragma pack(push, 1)
struct SessionMessage04;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;

struct SessionMessage04 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x10];
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
    u32 field_28;
    u8 unknown_2C[0x1C];
    u32 field_48;
    u8 unknown_4C[0x4];
    s32 field_50;
    s32 field_54;
    u8 field_58;
    u8 unknown_59[0x3];
    s32 field_5C;
    u8 field_60;
    u8 field_61;
    u32 field_62;
    u8 unknown_66[0x20];
    s32 field_86;
    s32 field_8A;
    s32 field_8E;
    s32 field_92;
    s32 field_96;
    s32 field_9A;
    u8 field_9E;
    u8 unknown_9F[0x1];
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    u8 unknown_AC[0x4];
    s32 field_B0;
    s32 field_B4;
    s32 field_B8;
    s32 field_BC;
};
static_assert(sizeof(SessionMessage04) == 0xC0);
struct Object_2 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 items_0[1];
    u32 field_1;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    u8 field_3C;
    u8 unknown_3D[0x3];
    Ref<Object_4> field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(Object_5) == 0x54);
#pragma pack(pop)
}
