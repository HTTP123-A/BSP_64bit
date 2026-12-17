#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_free_camera_screen_bind_settings {
#pragma pack(push, 1)
struct HudFreeCameraScreen;
struct FreeCameraEffectRecord;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;

struct HudFreeCameraScreen {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(HudFreeCameraScreen) == 0x8);
struct FreeCameraEffectRecord {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    u8 field_18;
    u8 unknown_19[0x3];
    String name;
    Ref<Object_5> first;
    Ref<Object_6> second;
    Ref<Object_7> third;
};
static_assert(sizeof(FreeCameraEffectRecord) == 0x30);
struct Object_4 {
    u8 unknown_0[0x740];
    s32 field_740;
    s32 field_744;
};
static_assert(sizeof(Object_4) == 0x748);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
#pragma pack(pop)
}
