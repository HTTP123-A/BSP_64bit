#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_rocket_construct_base {
#pragma pack(push, 1)
struct BotApproachTargetRef;
struct BotApproachRocket;
struct Target;
struct Object_4;
struct Object_5;
struct Object_6;

struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachRocket {
    s32 field_0;
    u8 unknown_4[0x10];
    Ref<Object_6> field_14;
    u8 unknown_18[0xC];
    float field_24;
    u8 unknown_28[0xC];
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x4];
    float field_44;
    u8 unknown_48[0x4];
    u8 field_4C;
    u8 unknown_4D[0xB];
    BotApproachTargetRef field_58;
    u8 unknown_5C[0x70];
    float field_CC;
    float field_D0;
    s32 field_D4;
};
static_assert(sizeof(BotApproachRocket) == 0xD8);
struct Target {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Target) == 0x4);
struct Object_4 {
    float field_0;
    u8 unknown_4[0x4];
    Ref<BotApproachRocket> botApproachRocket_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x664];
    float field_664;
    s32 field_668;
};
static_assert(sizeof(Object_5) == 0x66C);
struct Object_6 {
    u8 unknown_0[0xF8];
    float field_F8;
    float field_FC;
    u8 unknown_100[0x14];
    float items_114[1];
};
static_assert(sizeof(Object_6) == 0x118);
#pragma pack(pop)
}
