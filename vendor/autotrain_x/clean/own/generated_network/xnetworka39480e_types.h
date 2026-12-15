// xnetworka39480e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka39480e {
#pragma pack(push, 1)
struct BSP;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_10;
struct Object_9;
struct Object_8;
struct Object_7;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_17;
struct Object_16;
struct Object_15;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_23;
struct NetworkClient;
struct XenonSystemManager;
struct Object_25;
struct NetworkConsoleSend;
struct Object_27;

struct BSP {
    u32 table;
    u8 unknown_4[0x815];
    u8 field_819;
    u8 unknown_81A[0x26];
    u32 field_840;
    u8 unknown_844[0x4];
    u32 field_848;
    u8 unknown_84C[0x10];
    s32 field_85C;
    u8 field_860;
    u8 field_861;
    u8 unknown_862[0x12];
    Ref<Object_4> field_874;
    u8 field_878;
    u8 field_879;
    u8 unknown_87A[0x2];
    s32 field_87C;
    u8 field_880;
    u8 unknown_881[0x3];
    s32 field_884;
    u32 field_888;
    u8 unknown_88C[0xD];
    u8 field_899;
    u8 unknown_89A[0x2];
    s32 field_89C;
    s32 field_8A0;
    u8 unknown_8A4[0x44];
    s32 field_8E8;
    u8 unknown_8EC[0x18];
    s32 field_904;
    s32 field_908;
    u8 field_90C;
    u8 field_90D;
    u8 field_90E;
    u8 unknown_90F[0x1];
};
static_assert(sizeof(BSP) == 0x910);
struct Object_2 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    s32 field_0;
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0xD78];
    u8 field_D78;
    u8 unknown_D79[0x3];
};
static_assert(sizeof(Object_4) == 0xD7C);
struct Object_5 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u16 field_0;
    u16 field_2;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_10 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_10) == 0x2);
struct Object_9 {
    u8 field_0;
    Object_10 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_8 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_7 {
    u8 field_0;
    u8 unknown_1[0x41];
    Object_8 field_42;
    u8 unknown_4A[0x2];
};
static_assert(sizeof(Object_7) == 0x4C);
struct Object_11 {
    u8 unknown_0[0x2];
    u8 field_2;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x2];
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x2];
    u32 field_2;
    u8 field_6;
    u8 field_7;
    u8 field_8;
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x2];
    u32 field_2;
    u8 unknown_6[0xBE];
    s32 field_C4;
};
static_assert(sizeof(Object_14) == 0xC8);
struct Object_17 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_17) == 0x2);
struct Object_16 {
    u8 field_0;
    Object_17 field_1;
    u8 unknown_3[0x1];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_15 {
    u8 field_0;
    u8 items_1[3];
    u32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<Object_20> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x50];
    Ref<Object_21> field_50;
};
static_assert(sizeof(Object_20) == 0x54);
struct Object_21 {
    u8 unknown_0[0xD78];
    s32 field_D78;
};
static_assert(sizeof(Object_21) == 0xD7C);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct NetworkClient {
    u8 unknown_0[0x8A4];
    u32 field_8A4;
    u8 unknown_8A8[0x38];
    u32 field_8E0;
    u8 unknown_8E4[0x4];
    Object_23 field_8E8;
    u32 field_904;
    s32 field_908;
    u8 field_90C;
    u8 field_90D;
    u8 field_90E;
    u8 field_90F;
};
static_assert(sizeof(NetworkClient) == 0x910);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4D];
    u8 field_4D;
    u8 unknown_4E[0x2];
};
static_assert(sizeof(Object_25) == 0x50);
struct NetworkConsoleSend {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NetworkConsoleSend) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
#pragma pack(pop)
}
