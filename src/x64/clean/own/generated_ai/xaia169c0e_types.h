// xaia169c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia169c0e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct CharacterString;
struct Logic_error_std;
struct Bad_alloc_std;
struct Object_6;
struct AiPlanner;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct Object_13;
struct Object_14;
struct EntityPose;
struct Object_16;
struct Object_17;
struct Object_18;
struct AiGroup;

struct Object_1 {
    u8 items_0[28];
};
static_assert(sizeof(Object_1) == 0x1C);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_1> field_4;
    Ref<Object_1> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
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
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_6 {
    Ref<Object_2> field_0;
    Ref<void> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct AiPlanner {
    u8 unknown_0[0x1C];
    Ref<Object_16> field_1C;
    u8 unknown_20[0x4];
    Ref<Ref<Object_8>> field_24;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(AiPlanner) == 0x30);
struct Object_8 {
    u8 unknown_0[0x8];
    Ref<AiGroup> aiGroup_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_10) == 0xC);
struct Object_12 {
    u8 unknown_0[0x19CC];
    Ref<Object_13> field_19CC;
};
static_assert(sizeof(Object_12) == 0x19D0);
struct Object_13 {
    u8 unknown_0[0x16C];
    Ref<Object_14> field_16C;
};
static_assert(sizeof(Object_13) == 0x170);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<Object_14> field_4;
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct EntityPose {
    u8 unknown_0[0x54];
    Ref<AiPlanner> aiPlanner_54;
    u8 unknown_58[0x70];
    u8 worldValid;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(EntityPose) == 0xCC);
struct Object_16 {
    u8 unknown_0[0x24];
    Ref<AiPlanner> aiPlanner_24;
};
static_assert(sizeof(Object_16) == 0x28);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_18) == 0xC);
struct AiGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiGroup) == 0x4);
#pragma pack(pop)
}
