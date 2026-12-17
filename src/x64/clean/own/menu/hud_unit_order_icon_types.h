#pragma once
#include "../auto/auto_support.h"

namespace game::menu_hud_unit_order_icon {
#pragma pack(push, 1)
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Unit {
    u8 unknown_0[0x54];
    u32 leader;
    u8 unknown_58[0x314];
    float maxHealth;
    u8 unknown_370[0x1C8];
    u32 payload;
    u8 unknown_53C[0x4E4];
    u32 damage;
};
static_assert(sizeof(Unit) == 0xA24);
struct BarFill {                                                          // from, to; 1 = the whole width
    float health;
    float full;
};
static_assert(sizeof(BarFill) == 0x8);
struct HudUnitPanel {
    u8 unknown_0[0xAC];
    Ref<GuiWidget> list;
    u8 unknown_B0[0x8];
    Ref<GuiWidget> nameText;
    Ref<GuiWidget> guiWidget_BC;
    Ref<GuiWidget> guiWidget_C0;
    Ref<GuiWidget> payloadIcon;
    Ref<GuiWidget> healthBar;
    Ref<GuiWidget> damageBar;
    Ref<GuiWidget> orderIcon;
    u8 unknown_D4[0x64];
    u32 group;
};
static_assert(sizeof(HudUnitPanel) == 0x13C);
#pragma pack(pop)
}
