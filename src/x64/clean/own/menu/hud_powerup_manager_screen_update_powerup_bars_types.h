#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_powerup_manager_screen_update_powerup_bars {
#pragma pack(push, 1)
struct HudPowerupManagerScreen;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct PowerupSlotRecord;
struct Object_8;
struct GuiWidget;

struct HudPowerupManagerScreen {
    s32 place;
    u32 field_4;
    u8 unknown_8[0x34];
    u8 field_3C;
    u8 unknown_3D[0x2];
    u8 field_3F;
    float field_40;
};
static_assert(sizeof(HudPowerupManagerScreen) == 0x44);
struct Object_3 {
    u8 unknown_0[0xBC];
    Ref<Object_8> field_BC;
    Ref<Object_4> field_C0;
};
static_assert(sizeof(Object_3) == 0xC4);
struct Object_4 {
    u8 unknown_0[0x38];
    Ref<GuiWidget> bars[4];
    u8 unknown_48[0x100];
    Ref<Ref<Object_5>> field_148;
    s32 field_14C;
    u8 unknown_150[0xBC];
    u8 field_20C;
    u8 unknown_20D[0x3];
};
static_assert(sizeof(Object_4) == 0x210);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
};
static_assert(sizeof(Object_6) == 0x18F0);
struct PowerupSlotRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PowerupSlotRecord) == 0x4);
struct Object_8 {
    u8 unknown_0[0x2A4];
    float field_2A4;
    float field_2A8;
};
static_assert(sizeof(Object_8) == 0x2AC);
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
