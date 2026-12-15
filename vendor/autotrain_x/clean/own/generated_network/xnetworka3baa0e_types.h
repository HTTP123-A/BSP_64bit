// xnetworka3baa0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka3baa0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct NetworkConsoleSend;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct NetworkConsoleChannel;
struct Object_12;
struct Object_14;
struct Object_13;
struct Object_15;

struct Object_2 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x49B];
    u32 field_49C;
};
static_assert(sizeof(Object_3) == 0x4A0);
struct NetworkConsoleSend {
    u8 unknown_0[0x148];
    Ref<Object_5> field_148;
    u8 unknown_14C[0x10];
    u32 field_15C;
    Object_2 field_160;
    u8 unknown_168[0x34];
    Object_3 field_19C;
    u8 unknown_63C[0x4520];
    u8 field_4B5C;
    u8 unknown_4B5D[0x3];
    s32 field_4B60;
    u8 unknown_4B64[0x4];
    u16 items_4B68[4096];
    u8 unknown_6B68[0x1FDB80];
    Ref<Object_13> field_2046E8;
    u8 unknown_2046EC[0x1FBD00];
    u32 field_4003EC;
};
static_assert(sizeof(NetworkConsoleSend) == 0x4003F0);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x19C];
    u8 field_19C;
    u8 unknown_19D[0x3];
    s32 field_1A0;
    s32 field_1A4;
    s32 field_1A8;
    s32 field_1AC;
};
static_assert(sizeof(Object_6) == 0x1B0);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    s32 field_0;
    u8 unknown_4[0x498];
    u32 field_49C;
};
static_assert(sizeof(Object_8) == 0x4A0);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct NetworkConsoleChannel {
    u8 unknown_0[0x60];
    s32 field_60;
    u8 unknown_64[0xC];
    s32 field_70;
};
static_assert(sizeof(NetworkConsoleChannel) == 0x74);
struct Object_12 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_14 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 unknown_3[0x5];
    u32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_13 {
    Ref<Object_13> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    s32 field_20;
    u8 unknown_24[0x4];
    Object_14 field_28;
};
static_assert(sizeof(Object_13) == 0x34);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
