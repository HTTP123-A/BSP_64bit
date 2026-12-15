// xai902920y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai902920y {
#pragma pack(push, 1)
struct CommandTarget;
struct Math;
struct GunBot;
struct Object_4;
struct Object_5;
struct Unit;
struct Object_7;
struct Object_8;
struct EntityPose;
struct Object_10;
struct Object_11;
struct Object_12;
struct Transform;
struct Object_15;
struct Object_14;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Party;

struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct Math {
    s32 field_0;
    float field_4;
};
static_assert(sizeof(Math) == 0x8);
struct GunBot {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 unknown_18[0x4];
    float field_1C;
    u8 unknown_20[0x4];
    u32 field_24;
    u8 unknown_28[0xC];
    s32 field_34;
    CommandTarget field_38;
    u8 unknown_3C[0x14];
    Ref<Object_7> field_50;
    u8 unknown_54[0x4];
    float field_58;
    s32 field_5C;
    float field_60;
    Math field_64;
    u8 unknown_6C[0x4];
    float field_70;
};
static_assert(sizeof(GunBot) == 0x74);
struct Object_4 {
    float field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    float field_0;
};
static_assert(sizeof(Object_5) == 0x4);
struct Unit {
    u8 unknown_0[0x54];
    s32 side;
    u8 unknown_58[0x5];
    u8 gone;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Unit) == 0x60);
struct Object_7 {
    u8 unknown_0[0x3C];
    Ref<Object_8> field_3C;
    u8 unknown_40[0x14];
    Ref<Party> party_54;
    u8 unknown_58[0x154];
    s32 field_1AC;
};
static_assert(sizeof(Object_7) == 0x1B0);
struct Object_8 {
    u8 unknown_0[0x5D];
    u8 field_5D;
    u8 unknown_5E[0x2];
};
static_assert(sizeof(Object_8) == 0x60);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    GunBot field_FC;
    u8 unknown_170[0x25C];
    Ref<Transform> transform_3CC;
    u8 unknown_3D0[0x20];
    Ref<EntityPose> entityPose_3F0;
    Ref<Object_12> field_3F4;
    Ref<Object_10> field_3F8;
    u8 unknown_3FC[0x78];
    float field_474;
    u8 unknown_478[0x8];
    s32 field_480;
    float field_484;
    u8 unknown_488[0x1AC];
    u8 field_634;
    u8 unknown_635[0x3];
};
static_assert(sizeof(EntityPose) == 0x638);
struct Object_10 {
    u8 unknown_0[0x34];
    Ref<Object_11> field_34;
};
static_assert(sizeof(Object_10) == 0x38);
struct Object_11 {
    u8 unknown_0[0x50];
    s32 field_50;
    u8 unknown_54[0x4];
    float field_58;
    u8 unknown_5C[0x4];
    float field_60;
};
static_assert(sizeof(Object_11) == 0x64);
struct Object_12 {
    u8 unknown_0[0x95];
    u8 field_95;
    u8 unknown_96[0x2];
};
static_assert(sizeof(Object_12) == 0x98);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_15 {
    u8 unknown_0[0xC];
    float field_C;
    u8 unknown_10[0x4];
    s32 field_14;
};
static_assert(sizeof(Object_15) == 0x18);
struct Object_14 {
    u8 items_0[16];
};
static_assert(sizeof(Object_14) == 0x10);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x750];
    float field_750;
    float field_754;
};
static_assert(sizeof(Object_17) == 0x758);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Party {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Party) == 0x4);
#pragma pack(pop)
}
