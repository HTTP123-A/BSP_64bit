#pragma once
#include "../auto/auto_support.h"

namespace game::ai_planner_defend_debug_draw_stripped {
#pragma pack(push, 1)
struct Object_2;
struct AiPlanner;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Matrix;
struct Object_8;
struct EntityPose;
struct AiGroup;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct AiPlanner {
    u8 unknown_0[0x1C];
    Ref<Object_5> field_1C;
    Object_2 field_20;
    u8 unknown_28[0x8];
    Ref<AiPlanner> aiPlanner_30;
};
static_assert(sizeof(AiPlanner) == 0x34);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_6> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x24];
    s32 field_24;
};
static_assert(sizeof(Object_5) == 0x28);
struct Object_6 {
    Ref<Object_6> field_0;
    Ref<Object_6> field_4;
    Ref<Object_8> field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x4];
    Ref<AiGroup> aiGroup_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Object_8 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Matrix world;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_8) == 0x110);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct AiGroup {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AiGroup) == 0x4);
#pragma pack(pop)
}
