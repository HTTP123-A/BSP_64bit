// xaia05870e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia05870e {
#pragma pack(push, 1)
struct Length_error_std;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Bad_alloc_std;
struct Object_11;
struct Object_12;
struct AiCommand;
struct AiGroup;
struct Object_15;
struct Object_16;
struct Object_17;
struct EntityPose;
struct Unit;
struct Object_20;

struct Length_error_std {
    u8 unknown_0[0x4];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Length_error_std) == 0x8);
struct Object_2 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_5> field_4;
    u8 field_8;
    u8 unknown_9[0x3];
};
static_assert(sizeof(Object_2) == 0xC);
struct Object_3 {
    u32 field_0;
    s32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Object_4 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    Ref<Object_5> field_0;
    Ref<Object_5> field_4;
    Ref<Object_5> field_8;
    u32 field_C;
    s32 field_10;
    u32 field_14;
    s32 field_18;
    u8 unknown_1C[0x5];
    u8 field_21;
    u8 unknown_22[0x2];
};
static_assert(sizeof(Object_5) == 0x24);
struct Object_6 {
    Ref<Length_error_std> length_error_std_0;
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    u32 field_4;
    u32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_9 {
    s32 field_0;
    u32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_12) == 0x20);
struct AiCommand {
    u8 unknown_0[0x4];
    Ref<AiGroup> ownerGroup;
    u8 unknown_8[0x10];
    u8 routeFlag24;
    u8 unknown_19[0x3];
    Ref<AiGroup> routeCounter28;
    u8 unknown_20[0x4];
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(AiCommand) == 0x28);
struct AiGroup {
    Ref<Object_15> vtable;
    u8 unknown_4[0x563C];
    Ref<AiGroup> aiGroup_5640;
    s32 field_5644;
};
static_assert(sizeof(AiGroup) == 0x5648);
struct Object_15 {
    u8 unknown_0[0x8];
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(EntityPose) == 0xCC);
struct Unit {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(Unit) == 0xCC);
struct Object_20 {
    u8 unknown_0[0x1C];
    u32 field_1C;
};
static_assert(sizeof(Object_20) == 0x20);
#pragma pack(pop)
}
