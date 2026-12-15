// xnetwork993b20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xnetwork993b20e {
#pragma pack(push, 1)
struct Object_1;
struct OnlinePlayerInfo;
struct Object_4;
struct XLiveStatsBlock;
struct XLiveStatRecord;
struct Bad_alloc_std;
struct Object_8;
struct Object_9;
struct SessionRecord;
struct XLiveStatsField;
struct Object_12;
struct Object_13;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<XLiveStatsBlock> xLiveStatsBlock_4;
    Ref<XLiveStatsBlock> xLiveStatsBlock_8;
    Ref<XLiveStatsBlock> xLiveStatsBlock_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct OnlinePlayerInfo {
    u8 unknown_0[0x4];
};
static_assert(sizeof(OnlinePlayerInfo) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<SessionRecord> sessionRecord_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct XLiveStatsBlock {
    Ref<Object_1> vtable00;
    Ref<XLiveStatsBlock> xLiveStatsBlock_4;
    OnlinePlayerInfo field_8;
    u8 field_C;
    u8 unknown_D[0xF];
    s32 field_1C;
    u32 field_20;
    u8 unknown_24[0x10];
    s32 field_34;
    u8 field_38;
    u8 unknown_39[0x7];
    u8 field_40;
    u8 field_41;
    u8 field_42;
    u8 field_43;
    u8 unknown_44[0x8];
    u8 field_4C;
    u8 field_4D;
    u8 unknown_4E[0x2];
    Object_4 field_50;
    s32 field_60;
    Object_1 field_64;
    u8 field_74;
    u8 unknown_75[0x3];
};
static_assert(sizeof(XLiveStatsBlock) == 0x78);
struct XLiveStatRecord {
    u8 unknown_0[0x8];
    String field_8;
    u8 unknown_10[0x40];
    u8 field_50;
    u8 unknown_51[0x3];
    Ref<Object_1> field_54;
};
static_assert(sizeof(XLiveStatRecord) == 0x58);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_8 {
    Ref<Object_1> field_0;
    Ref<XLiveStatsBlock> xLiveStatsBlock_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    u32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
};
static_assert(sizeof(Object_9) == 0x40);
struct SessionRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SessionRecord) == 0x4);
struct XLiveStatsField {
    u8 unknown_0[0x8];
    String field_8;
};
static_assert(sizeof(XLiveStatsField) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x1E];
    s32 field_28;
    u8 unknown_2C[0x2C];
    u32 field_58;
    u8 unknown_5C[0x24];
    s32 field_80;
    s32 field_84;
};
static_assert(sizeof(Object_13) == 0x88);
#pragma pack(pop)
}
