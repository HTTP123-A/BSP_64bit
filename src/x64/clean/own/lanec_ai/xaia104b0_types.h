// xaia104b0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xaia104b0 {
#pragma pack(push, 1)
struct AiCommand;
struct Object_2;
struct Object_3;
struct Object_4;
struct EntityPose;
struct SizedStoragePool;
struct Object_8;
struct Bad_alloc_std;
struct Exception_std;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct AiGroup;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;

struct AiCommand {
    u32 table;
    Ref<Object_3> ownerGroup;
    float field_8;
    float targetPosition;
    float field_10;
    u8 unknown_14[0x8];
    Ref<Object_3> routeCounter28;
};
static_assert(sizeof(AiCommand) == 0x20);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x5640];
    Ref<Ref<Object_4>> field_5640;
    s32 field_5644;
};
static_assert(sizeof(Object_3) == 0x5648);
struct Object_4 {
    u8 unknown_0[0x8];
    Ref<EntityPose> entityPose_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
};
static_assert(sizeof(EntityPose) == 0xCC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_8) == 0xC);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_13 {
    u8 field_0;
};
static_assert(sizeof(Object_13) == 0x1);
struct Object_14 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct AiGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiGroup) == 0x4);
struct Object_17 {
    s32 field_0;
    Ref<AiGroup> aiGroup_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_19) == 0x20);
struct Object_20 {
    s32 field_0;
    float field_4;
    float field_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_20) == 0x24);
struct Object_21 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
#pragma pack(pop)
}
