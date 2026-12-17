#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_support_manager_screen_world_to_map {
#pragma pack(push, 1)
struct HudSupportManagerScreen;
struct Object_2;
struct Object_3;
struct Object_4;
struct Object_5;
struct GuiWidget;

struct HudSupportManagerScreen {
    u8 unknown_0[0x460];
    float field_460;
    u8 unknown_464[0x4];
    float field_468;
    float field_46C;
    u8 unknown_470[0x4];
    float field_474;
};
static_assert(sizeof(HudSupportManagerScreen) == 0x478);
struct Object_2 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0xBC];
    Ref<Object_5> field_BC;
};
static_assert(sizeof(Object_4) == 0xC0);
struct Object_5 {
    u8 unknown_0[0x1C0];
    Ref<GuiWidget> guiWidget_1C0;
};
static_assert(sizeof(Object_5) == 0x1C4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
#pragma pack(pop)
}
