// xai9961d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai9961d0e {
#pragma pack(push, 1)
struct BotConditionTimed;
struct TargetObserver;
struct Vector3f;
struct BotCondition;
struct Matrix;
struct EntityPose;
struct Object_7;
struct Object_8;
struct Object_9;
struct Vector2f;
struct BotTargetCondition;
struct BotConditionTurnTo;
struct Object_13;

struct BotConditionTimed {
    u8 unknown_0[0x4];
    Ref<Object_9> field_4;
    float field_8;
};
static_assert(sizeof(BotConditionTimed) == 0xC);
struct TargetObserver {
    float vtable;
    s32 observerLinks;
    s32 field_8;
    s32 field_C;
    s32 active;
    Ref<EntityPose> target;
};
static_assert(sizeof(TargetObserver) == 0x18);
struct Vector3f {
    s32 field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct BotCondition {
    s32 field_0;
    TargetObserver field_4;
    Vector3f field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(BotCondition) == 0x2C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    u8 unknown_100[0x4];
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
};
static_assert(sizeof(EntityPose) == 0x114);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Vector2f {
    float field_0;
    float field_4;
};
static_assert(sizeof(Vector2f) == 0x8);
struct BotTargetCondition {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotTargetCondition) == 0x4);
struct BotConditionTurnTo {
    s32 field_0;
    u8 unknown_4[0x18];
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(BotConditionTurnTo) == 0x2C);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
