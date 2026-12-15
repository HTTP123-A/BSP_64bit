// xmenu61c7f0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu61c7f0 {
#pragma pack(push, 1)
struct Bad_alloc_std;
struct Exception_std;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_17;
struct RewardsScoreRow;
struct Object_18;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;

struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct Object_4 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    Ref<Object_7> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    Ref<Object_7> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    Ref<Object_12> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_12> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    u8 field_0;
    u8 unknown_1[0xF];
    u32 field_10;
};
static_assert(sizeof(Object_15) == 0x14);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct RewardsScoreRow {
    s32 id0;
    s32 id4;
    s32 name;
    s32 field_C;
    s32 clan;
    s32 field_14;
    s32 side;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 score;
    s32 field_54;
    s32 rank;
    s32 field_5C;
    s32 field_60;
};
static_assert(sizeof(RewardsScoreRow) == 0x64);
struct Object_18 {
    u8 items_0[96];
};
static_assert(sizeof(Object_18) == 0x60);
struct Object_20 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    u8 items_0[96];
};
static_assert(sizeof(Object_21) == 0x60);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_22) == 0xC);
struct Object_23 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    String field_8;
    u32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct Object_24 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    String field_8;
    u32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Object_25 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    String field_8;
    u32 field_10;
};
static_assert(sizeof(Object_25) == 0x14);
struct Object_26 {
    u8 field_0;
    u8 unknown_1[0x3];
    s32 field_4;
    String field_8;
};
static_assert(sizeof(Object_26) == 0x10);
#pragma pack(pop)
}
