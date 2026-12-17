#pragma once
#include "../auto/auto_support.h"

namespace game::menu_settings_restore_selected_user_controls {
#pragma pack(push, 1)
struct Settings;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct XenonSystemManager;

struct Settings {
    u8 unknown_0[0x40];
    u8 hasNoRumble;
    u8 swapsSticks;
    u8 invertsCamera;
    u8 invertsPlane;
};
static_assert(sizeof(Settings) == 0x44);
struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_2) == 0x14);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x24];
    s32 field_48;
    u8 unknown_4C[0x24];
    s32 field_70;
    u8 unknown_74[0x24];
    s32 field_98;
};
static_assert(sizeof(Object_4) == 0x9C);
struct Object_5 {
    u8 unknown_0[0x6AC];
    s32 field_6AC;
};
static_assert(sizeof(Object_5) == 0x6B0);
struct XenonSystemManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(XenonSystemManager) == 0x4);
#pragma pack(pop)
}
