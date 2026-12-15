// xai8fdac0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai8fdac0 {
#pragma pack(push, 1)
struct RobotConfig;
struct GunBot;
struct TickSubnodeOwner;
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
struct Object_15;
struct StringIntMap;
struct Object_17;
struct Object_18;
struct Object_19;

struct RobotConfig {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
};
static_assert(sizeof(RobotConfig) == 0xC);
struct GunBot {
    u8 unknown_0[0x50];
    Ref<Object_4> field_50;
    u8 unknown_54[0x4];
    u8 field_58;
    u8 field_59;
    u8 unknown_5A[0x2];
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    Ref<Object_4> field_68;
    s32 field_6C;
    u32 field_70;
    u8 unknown_74[0x10];
    s32 field_84;
    s32 field_88;
    s32 field_8C;
    s32 field_90;
};
static_assert(sizeof(GunBot) == 0x94);
struct TickSubnodeOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickSubnodeOwner) == 0x4);
struct Object_4 {
    u8 unknown_0[0x1AC];
    s32 field_1AC;
};
static_assert(sizeof(Object_4) == 0x1B0);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_11 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct StringIntMap {
    u8 unknown_0[0xC];
    Object_15 field_C;
};
static_assert(sizeof(StringIntMap) == 0x14);
struct Object_17 {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    Ref<Object_15> field_0;
    Ref<Object_19> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    u8 unknown_0[0xC];
    s32 field_C;
    s32 field_10;
    s32 field_14;
};
static_assert(sizeof(Object_19) == 0x18);
#pragma pack(pop)
}
