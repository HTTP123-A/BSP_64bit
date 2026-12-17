#pragma once
#include "../auto/auto_support.h"

namespace game::sound_warning_manager_play_collision_sound {
#pragma pack(push, 1)
struct WarningManager;
struct Object_2;
struct Object_3;
struct PointEffect;
struct Object_5;
struct Object_6;

struct WarningManager {
    u8 unknown_0[0x24];
    Ref<Object_5> field_24;
    u8 unknown_28[0x15C];
    u32 field_184;
    u8 unknown_188[0x8];
    s32 field_190;
};
static_assert(sizeof(WarningManager) == 0x194);
struct Object_2 {
    u32 table;
    Ref<Object_3> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x490];
    s32 field_4A4;
};
static_assert(sizeof(Object_2) == 0x4A8);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_3) == 0x40);
struct PointEffect {
    Ref<Object_2> field_0;
};
static_assert(sizeof(PointEffect) == 0x4);
struct Object_5 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_5) == 0x1C);
struct Object_6 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_6) == 0xC);
#pragma pack(pop)
}
