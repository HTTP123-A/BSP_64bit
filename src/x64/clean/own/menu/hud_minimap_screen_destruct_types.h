#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_minimap_screen_destruct {
#pragma pack(push, 1)
struct CallbackOwner;
struct Object_3;
struct HudMinimapScreen;
struct GuiManager;

struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct HudMinimapScreen {
    s32 widget1c;
    u8 unknown_4[0x4];
    CallbackOwner observer;
    u8 unknown_C[0x10];
    s32 field_1C;
    u8 unknown_20[0xD8];
    Object_3 markers;
    u8 unknown_104[0x4];
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    u8 unknown_114[0x4];
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    u8 unknown_124[0x4];
    s32 field_128;
    s32 field_12C;
    s32 field_130;
    u8 unknown_134[0x4];
    s32 field_138;
    s32 field_13C;
    s32 field_140;
    u8 unknown_144[0x4];
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    u8 unknown_154[0x2C];
    String field_180;
};
static_assert(sizeof(HudMinimapScreen) == 0x188);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
#pragma pack(pop)
}
