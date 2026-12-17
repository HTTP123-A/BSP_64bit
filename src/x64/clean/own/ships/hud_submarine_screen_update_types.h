#pragma once
#include "../auto/auto_support.h"

namespace game::ships_hud_submarine_screen_update {
#pragma pack(push, 1)
struct HudSubmarineScreen;
struct EntityPose;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;

struct HudSubmarineScreen {
    u8 unknown_0[0xC];
    Ref<Object_4> field_C;
    Ref<Object_5> field_10;
    Ref<Object_6> field_14;
    Ref<Object_3> field_18;
    u8 field_1C;
    u8 unknown_1D[0x3];
    float field_20;
};
static_assert(sizeof(HudSubmarineScreen) == 0x24);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x37];
    float field_100;
    u8 unknown_104[0x10FC];
    float depths[4];                                                      // one for each step of the depth lever
    u8 unknown_1210[0x58];
    s32 field_1268;
    u8 unknown_126C[0x10];
    float field_127C;
};
static_assert(sizeof(EntityPose) == 0x1280);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
#pragma pack(pop)
}
