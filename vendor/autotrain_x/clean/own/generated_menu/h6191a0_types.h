#pragma once
#include "../auto/auto_support.h"

namespace game::h6191a0 {
#pragma pack(push, 1)
struct GuiWidget {
    u32 table;
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Powerup {
    u8 unknown_0[0xD0];
    s32 iconWidth;
    u32 iconPicture;
};
static_assert(sizeof(Powerup) == 0xD8);
struct PowerupSlot {
    u8 unknown_0[0x4];
    u32 name;
};
static_assert(sizeof(PowerupSlot) == 0x8);
struct HudPowerupManagerScreen {
    u8 unknown_0[0x58];
    Ref<GuiWidget> slots[4];
    Ref<GuiWidget> icons[4];
    u8 unknown_78[0x10];
    Ref<GuiWidget> highlights[4];
    u8 unknown_98[0x8];
    Ref<GuiWidget> guiWidget_A0;
    Ref<GuiWidget> guiWidget_A4;
    u8 unknown_A8[0xE0];
    Ref<Ref<PowerupSlot>> powerups;
    u8 unknown_18C[0x40];
    u32 statesByName;
    u8 unknown_1D0[0x8];
    u32 powerupsByNumber;
    u8 unknown_1DC[0x4];
    u32 powerupCount;
    u8 unknown_1E4[0x10];
    s32 chosen;
    u8 turnsLeft;
    u8 turning;
    u8 unknown_1FA[0x2];
    float turnTime;
    u8 unknown_200[0x10];
    Ref<GuiWidget> leavingSlot;
    Ref<GuiWidget> leavingIcon;
    Ref<GuiWidget> leavingHighlight;
};
static_assert(sizeof(HudPowerupManagerScreen) == 0x21C);
struct HudLayout {
    u8 unknown_0[0x138];
    Ref<GuiWidget> slotTemplate;
    u8 unknown_13C[0x168];
    float slotAngle;
    float slotStep;
};
static_assert(sizeof(HudLayout) == 0x2AC);
struct InGameInterface {
    u8 unknown_0[0xBC];
    Ref<HudLayout> layout;
    Ref<HudPowerupManagerScreen> powerups;
};
static_assert(sizeof(InGameInterface) == 0xC4);
#pragma pack(pop)
}
