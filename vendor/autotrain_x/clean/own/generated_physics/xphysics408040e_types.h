// xphysics408040e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xphysics408040e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_4;
struct Object_5;
struct Object_3;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct DYN;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;

struct Object_1 {
    u8 unknown_0[0x214];
    u32 field_214;
};
static_assert(sizeof(Object_1) == 0x218);
struct Object_2 {
    u8 unknown_0[0x10C00];
    u16 items_10C00[1];
    u8 unknown_10C02[0xFE];
    u16 field_10D00;
    u8 unknown_10D02[0x2];
};
static_assert(sizeof(Object_2) == 0x10D04);
struct Object_4 {
    s32 field_0;
    u8 unknown_4[0x214];
    u32 field_218;
};
static_assert(sizeof(Object_4) == 0x21C);
struct Object_5 {
    u16 field_0;
    u32 field_2;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_3 {
    u8 unknown_0[0x214];
    Object_4 field_214;
    u8 unknown_430[0x107D0];
    u8 items_10C00[6];
    u8 unknown_10C06[0xFA];
    u16 field_10D00;
    u8 unknown_10D02[0x2];
};
static_assert(sizeof(Object_3) == 0x10D04);
struct Object_6 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_7> field_C;
    u32 field_10;
    u8 unknown_14[0x7C];
    s32 field_90;
    Ref<void> field_94;
    u32 field_98;
    u8 unknown_9C[0x7C];
    Ref<void> field_118;
    s32 field_11C;
    s32 field_120;
};
static_assert(sizeof(Object_6) == 0x124);
struct Object_7 {
    u8 unknown_0[0x2133C];
    s32 field_2133C;
};
static_assert(sizeof(Object_7) == 0x21340);
struct Object_8 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x80];
    u32 field_88;
};
static_assert(sizeof(Object_8) == 0x8C);
struct Object_9 {
    Ref<s32> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_11> field_C;
    u32 field_10;
    u8 unknown_14[0xBC];
    s32 field_D0;
    Ref<void> field_D4;
    u32 field_D8;
    u8 unknown_DC[0xBC];
    Ref<void> field_198;
    s32 field_19C;
    s32 field_1A0;
};
static_assert(sizeof(Object_10) == 0x1A4);
struct Object_11 {
    u8 unknown_0[0x30D3C];
    s32 field_30D3C;
};
static_assert(sizeof(Object_11) == 0x30D40);
struct Object_12 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0xC0];
    u32 field_C8;
};
static_assert(sizeof(Object_12) == 0xCC);
struct DYN {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_17> field_C;
    u32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    Ref<void> field_1C;
    u32 field_20;
    u8 unknown_24[0x4];
    Ref<void> field_28;
    s32 field_2C;
    s32 field_30;
};
static_assert(sizeof(DYN) == 0x34);
struct Object_14 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_15> field_C;
    u32 field_10;
    u8 unknown_14[0xD4];
    s32 field_E8;
    Ref<void> field_EC;
    u32 field_F0;
    u8 unknown_F4[0xD4];
    Ref<void> field_1C8;
    s32 field_1CC;
    s32 field_1D0;
};
static_assert(sizeof(Object_14) == 0x1D4);
struct Object_15 {
    u8 unknown_0[0x36AFC];
    s32 field_36AFC;
};
static_assert(sizeof(Object_15) == 0x36B00);
struct Object_16 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0xD8];
    u32 field_E0;
};
static_assert(sizeof(Object_16) == 0xE4);
struct Object_17 {
    u8 unknown_0[0x3E7C];
    s32 field_3E7C;
};
static_assert(sizeof(Object_17) == 0x3E80);
struct Object_18 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
};
static_assert(sizeof(Object_18) == 0x14);
struct Object_19 {
    Ref<s32> field_0;
    u32 field_4;
    u32 field_8;
    Ref<Object_20> field_C;
    u32 field_10;
    u8 unknown_14[0x44];
    s32 field_58;
    Ref<void> field_5C;
    u32 field_60;
    u8 unknown_64[0x44];
    Ref<void> field_A8;
    s32 field_AC;
    s32 field_B0;
};
static_assert(sizeof(Object_19) == 0xB4);
struct Object_20 {
    u8 unknown_0[0x1387C];
    s32 field_1387C;
};
static_assert(sizeof(Object_20) == 0x13880);
struct Object_21 {
    Ref<void> field_0;
    u32 field_4;
    u8 unknown_8[0x48];
    u32 field_50;
};
static_assert(sizeof(Object_21) == 0x54);
struct Object_22 {
    Ref<Object_23> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
#pragma pack(pop)
}
