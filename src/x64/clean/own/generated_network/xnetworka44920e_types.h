// xnetworka44920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetworka44920e {
#pragma pack(push, 1)
struct XLiveStatRecord;
struct LegacySboString;
struct Object_3;
struct Object_6;
struct Object_5;
struct OnlinePlayerInfo;
struct XLiveSystem;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct XenonSystemManager;

struct XLiveStatRecord {
    s32 key00;
    s32 field_4;
    String field_8;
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
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
};
static_assert(sizeof(XLiveStatRecord) == 0x54);
struct LegacySboString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(LegacySboString) == 0x1C);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    LegacySboString field_8;
};
static_assert(sizeof(Object_3) == 0x24);
struct Object_6 {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    Object_6 field_8;
};
static_assert(sizeof(Object_5) == 0x20);
struct OnlinePlayerInfo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OnlinePlayerInfo) == 0x4);
struct XLiveSystem {
    u8 unknown_0[0x8];
    OnlinePlayerInfo field_8;
    u8 unknown_C[0xD0];
    u32 field_DC;
    Ref<Object_19> field_E0;
    u8 unknown_E4[0x4];
    float field_E8;
    u8 unknown_EC[0x80];
    Ref<Object_22> field_16C;
    u8 unknown_170[0x1BB8];
    s32 field_1D28;
    u8 unknown_1D2C[0x30];
    LegacySboString items_1D5C[1];
};
static_assert(sizeof(XLiveSystem) == 0x1D78);
struct Object_9 {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0xD2472C];
    s32 field_D24734;
};
static_assert(sizeof(Object_9) == 0xD24738);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    String field_8;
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
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_10) == 0x50);
struct Object_11 {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u8 unknown_18[0xC];
    s32 field_24;
    u32 field_28;
};
static_assert(sizeof(Object_12) == 0x2C);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_15> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    s32 field_0;
    Ref<Object_16> field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_16> field_0;
    Ref<Ref<Object_16>> field_4;
    u8 unknown_8[0xC];
    s32 field_14;
    u8 unknown_18[0xC];
    s32 field_24;
    u32 field_28;
};
static_assert(sizeof(Object_15) == 0x2C);
struct Object_16 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_16>> field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    Object_3 field_8;
};
static_assert(sizeof(Object_17) == 0x2C);
struct Object_18 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_20>> field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    Ref<XLiveSystem> xLiveSystem_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u8 unknown_18[0x4];
    Ref<Object_22> field_1C;
};
static_assert(sizeof(Object_21) == 0x20);
struct Object_22 {
    Ref<Object_22> field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_22) == 0x10);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
