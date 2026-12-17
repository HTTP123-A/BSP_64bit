#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_unit_pick_screen_issue_command_at_cursor {
#pragma pack(push, 1)
struct HudUnitPickScreen;
struct Object_2;
struct Object_3;
struct Object_4;
struct Entity;
struct SoundManager;

struct HudUnitPickScreen {
    u8 unknown_0[0xC0];
    u32 field_C0;
    u8 unknown_C4[0x18];
    s32 field_DC;
    u8 unknown_E0[0x4];
    s32 field_E4;
    s32 field_E8;
};
static_assert(sizeof(HudUnitPickScreen) == 0xEC);
struct Object_2 {
    u16 field_0;
    u16 field_2;
    Ref<Object_4> field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    u8 unknown_0[0x174];
    u16 field_174;
    u8 unknown_176[0x2];
};
static_assert(sizeof(Object_4) == 0x178);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct SoundManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundManager) == 0x4);
#pragma pack(pop)
}
