#pragma once
#include "../auto/auto_support.h"

namespace game::h7884d0 {
#pragma pack(push, 1)
struct Object_3;
struct Object_4;
struct Object_2;
struct NetworkPacketStatistics;
struct Object_6;
struct Object_7;
struct SizedStoragePool;
struct Object_9;
struct Object_10;

struct Object_3 {
    s32 field_0;
    u16 field_4;
    u16 field_6;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_4 {
    s32 field_0;
    u16 field_4;
    u16 field_6;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_4) == 0x14);
struct Object_2 {
    u8 unknown_0[0x10];
    Object_3 field_10;
    u8 unknown_24[0xE74];
    u32 field_E98;
    u32 field_E9C;
    u8 unknown_EA0[0x48];
    u16 field_EE8;
    u16 field_EEA;
    s32 field_EEC;
    s32 field_EF0;
    s32 field_EF4;
    u16 field_EF8;
    u16 field_EFA;
    u8 unknown_EFC[0x8];
    Object_4 field_F04;
    u8 unknown_F18[0xE74];
    u32 field_1D8C;
    u32 field_1D90;
    u8 unknown_1D94[0x48];
    u16 field_1DDC;
    u16 field_1DDE;
    u8 unknown_1DE0[0x8];
    u32 field_1DE8;
};
static_assert(sizeof(Object_2) == 0x1DEC);
struct NetworkPacketStatistics {
    u8 unknown_0[0x1];
    u32 field_1;
    u8 unknown_5[0x7];
    u8 items_C[7656];
    u8 unknown_1DF4[0x762B38];
    s32 field_76492C;
    float field_764930;
    u8 unknown_764934[0x60];
    u32 field_764994;
    u32 field_764998;
    s32 field_76499C;
    Ref<Object_9> field_7649A0;
    Ref<Object_9> field_7649A4;
    u8 field_7649A8;
    u8 unknown_7649A9[0x3];
};
static_assert(sizeof(NetworkPacketStatistics) == 0x7649AC);
struct Object_6 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    u16 field_C;
    u16 field_E;
    u32 field_10;
    u8 unknown_14[0xEE0];
    s32 field_EF4;
    s32 field_EF8;
};
static_assert(sizeof(Object_7) == 0xEFC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
#pragma pack(pop)
}
