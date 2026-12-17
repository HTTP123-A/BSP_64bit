#pragma once
#include "../auto/auto_support.h"

namespace game::ai_bot_approach_strafe_construct {
#pragma pack(push, 1)
struct BotApproachTargetRef;
struct BotApproachStrafe;
struct Object_3;
struct Object_4;
struct Object_5;
struct Unit;

struct BotApproachTargetRef {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BotApproachTargetRef) == 0x4);
struct BotApproachStrafe {
    s32 field_0;
    Ref<Unit> unit_4;
    u8 unknown_8[0xC];
    Ref<Object_5> field_14;
    u8 unknown_18[0xC];
    float field_24;
    u8 unknown_28[0xC];
    float field_34;
    float field_38;
    float field_3C;
    u8 unknown_40[0x4];
    float field_44;
    u8 unknown_48[0x4];
    float field_4C;
    u8 field_50;
    u8 unknown_51[0x3];
    Ref<Object_3> field_54;
    BotApproachTargetRef field_58;
    u8 unknown_5C[0x70];
    float field_CC;
    float field_D0;
};
static_assert(sizeof(BotApproachStrafe) == 0xD4);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x658];
    float field_658;
    s32 field_65C;
};
static_assert(sizeof(Object_4) == 0x660);
struct Object_5 {
    u8 unknown_0[0xD8];
    float field_D8;
    float field_DC;
    u8 unknown_E0[0x150];
    float field_230;
};
static_assert(sizeof(Object_5) == 0x234);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
#pragma pack(pop)
}
