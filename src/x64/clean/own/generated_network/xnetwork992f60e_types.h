// xnetwork992f60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork992f60e {
#pragma pack(push, 1)
struct XLiveStatRecord;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct XLiveStatsField;
struct SizedStoragePool;
struct XLiveStatsBlock;
struct Object_11;
struct Game;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct CharacterString;
struct Logic_error_std;
struct Object_22;
struct Bad_alloc_std;

struct XLiveStatRecord {
    s32 key00;
    s32 field_4;
    String field_8;
    s32 field_10;
    u8 unknown_14[0x4];
    u32 field_18;
};
static_assert(sizeof(XLiveStatRecord) == 0x1C);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    String field_8;
    s32 field_10;
    u8 unknown_14[0x4];
    u32 field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x48];
    u32 field_50;
};
static_assert(sizeof(Object_4) == 0x54);
struct Object_5 {
    u8 items_0[80];
    u32 field_50;
};
static_assert(sizeof(Object_5) == 0x54);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct XLiveStatsField {
    s32 field_0;
    s32 field_4;
    String field_8;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    u8 field_30;
    u8 unknown_31[0x3];
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
};
static_assert(sizeof(XLiveStatsField) == 0x4C);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct XLiveStatsBlock {
    u8 unknown_0[0x68];
    s32 field_68;
    s32 field_6C;
    u8 unknown_70[0x4];
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(XLiveStatsBlock) == 0x78);
struct Object_11 {
    Ref<Object_14> field_0;
    Ref<Object_13> field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Game {
    u8 unknown_0[0x21A0];
    s32 scoring;
};
static_assert(sizeof(Game) == 0x21A4);
struct Object_13 {
    Ref<Object_13> field_0;
    u8 unknown_4[0x8];
    String field_C;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    u8 unknown_8[0x110];
    s32 field_118;
    u8 unknown_11C[0x58];
    s32 field_174;
    u8 unknown_178[0x10C];
    u32 field_284;
};
static_assert(sizeof(Object_14) == 0x288);
struct Object_15 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x4E];
    u32 field_58;
    u8 unknown_5C[0x24];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_15) == 0x88);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x1C];
    s32 field_2C;
    u8 unknown_30[0x10];
    s32 field_40;
    s32 field_44;
    s32 field_48;
};
static_assert(sizeof(Object_16) == 0x4C);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    String field_8;
    s32 field_10;
    u8 unknown_14[0x4];
    u32 field_18;
};
static_assert(sizeof(Object_17) == 0x1C);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    u8 unknown_8[0x48];
    u32 field_50;
};
static_assert(sizeof(Object_18) == 0x54);
struct Object_19 {
    s32 field_0;
    s32 field_4;
    String field_8;
    s32 field_10;
    u8 unknown_14[0x4];
    u32 field_18;
};
static_assert(sizeof(Object_19) == 0x1C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
#pragma pack(pop)
}
