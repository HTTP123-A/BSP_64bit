// xnetworka3ad10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka3ad10e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct NetworkConsoleChannel;
struct Object_4;
struct Object_5;
struct Object_6;
struct NetworkConsoleTimer;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_11;
struct Object_13;
struct Object_14;
struct Object_16;
struct Object_15;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct NetworkClient;
struct Object_24;
struct Object_26;
struct NetworkConsoleSend;
struct Object_27;
struct Object_28;

struct Object_2 {
    s32 field_0;
    u8 unknown_4[0xC];
    u32 field_10;
    u8 unknown_14[0x1E8];
    u8 field_1FC;
    u8 unknown_1FD[0x3];
    s32 field_200;
};
static_assert(sizeof(Object_2) == 0x204);
struct Object_3 {
    u8 field_0;
    u8 unknown_1[0x3];
    u32 field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct NetworkConsoleChannel {
    u8 field_0;
    u8 unknown_1[0x13];
    s32 field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
    float field_20;
    float field_24;
    u8 items_28[4];
    u32 items_2C[16];
    u32 items_6C[8];
    u8 items_8C[4];
    Object_2 field_90;
    u8 unknown_294[0x1F8];
    s32 field_48C;
    float field_490;
    s32 field_494;
    float field_498;
    u32 field_49C;
};
static_assert(sizeof(NetworkConsoleChannel) == 0x4A0);
struct Object_4 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_6) == 0x10);
struct NetworkConsoleTimer {
    u8 unknown_0[0x18];
    u8 field_18;
    u8 unknown_19[0x3];
    float field_1C;
};
static_assert(sizeof(NetworkConsoleTimer) == 0x20);
struct Object_8 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_8) == 0x10);
struct Object_9 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 field_0;
    u8 unknown_1[0x7];
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_12 {
    u8 unknown_0[0xC];
    float field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_11 {
    u8 items_0[4];
    u8 unknown_4[0x4];
    float items_8[1];
    u8 unknown_C[0x144];
    u8 field_150;
    u8 unknown_151[0x3];
};
static_assert(sizeof(Object_11) == 0x154);
struct Object_13 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0xE0E360];
    u8 field_E0E360;
    u8 unknown_E0E361[0x3];
};
static_assert(sizeof(Object_14) == 0xE0E364);
struct Object_16 {
    u8 unknown_0[0x3];
    s32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_15 {
    u8 unknown_0[0x1];
    u8 items_1[7];
    u8 unknown_8[0x18];
    u32 field_20;
    float field_24;
    u8 unknown_28[0x800];
    u32 field_828;
};
static_assert(sizeof(Object_15) == 0x82C);
struct Object_17 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 unknown_3[0x1];
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_19) == 0x10);
struct Object_20 {
    u64 field_0;
    u64 field_8;
};
static_assert(sizeof(Object_20) == 0x10);
struct Object_21 {
    u8 unknown_0[0xE0E360];
    u8 field_E0E360;
    u8 unknown_E0E361[0x3];
};
static_assert(sizeof(Object_21) == 0xE0E364);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x18];
    u32 field_1C;
};
static_assert(sizeof(Object_22) == 0x20);
struct NetworkClient {
    u8 unknown_0[0x14C];
    Ref<Object_24> field_14C;
    u8 unknown_150[0x4];
    s32 field_154;
    s32 field_158;
};
static_assert(sizeof(NetworkClient) == 0x15C);
struct Object_24 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_24) == 0x1C);
struct Object_26 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
    float field_4;
    u8 unknown_8[0x140];
    Ref<Object_27> field_148;
    u8 unknown_14C[0x10];
    u32 field_15C;
    Object_26 field_160;
    u8 unknown_168[0x28];
    u8 items_190[12];
    NetworkConsoleChannel field_19C;
};
static_assert(sizeof(NetworkConsoleSend) == 0x63C);
struct Object_27 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_27) == 0x1C);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
