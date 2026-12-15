#pragma once
#include "../auto/auto_support.h"

namespace game::h789560 {
#pragma pack(push, 1)
struct Object_2;
struct NetworkPacketStatistics;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;

struct Object_2 {
    s32 field_0;
    u16 field_4;
    u16 field_6;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u16 field_14;
    u16 field_16;
    u8 unknown_18[0x38];
    u32 field_50;
};
static_assert(sizeof(Object_2) == 0x54);
struct NetworkPacketStatistics {
    u8 unknown_0[0x74F034];
    Object_2 field_74F034;
    u8 unknown_74F088[0x13878];
    u8 field_762900;
    u8 unknown_762901[0x57];
    s32 field_762958;
    s32 field_76295C;
    s32 field_762960;
    u8 unknown_762964[0x4];
    s32 field_762968;
    u8 unknown_76296C[0x1FC0];
    float field_76492C;
    float field_764930;
    u8 unknown_764934[0x58];
    float field_76498C;
    u8 unknown_764990[0x4];
    s32 field_764994;
    s32 field_764998;
    s32 field_76499C;
    Ref<Object_8> field_7649A0;
    Ref<Object_9> field_7649A4;
    u8 unknown_7649A8[0x4];
    String field_7649AC;
};
static_assert(sizeof(NetworkPacketStatistics) == 0x7649B4);
struct Object_4 {
    u8 unknown_0[0x2];
    u16 field_2;
    u8 unknown_4[0x2];
    u16 field_6;
    u16 field_8;
    u16 field_A;
    u16 field_C;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_6) == 0x1FE8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
#pragma pack(pop)
}
