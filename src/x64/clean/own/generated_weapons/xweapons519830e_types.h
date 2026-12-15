// xweapons519830e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons519830e {
#pragma pack(push, 1)
struct HudBomberScreen;
struct GuiManager;
struct HudBomberView;
struct UnitInstance;
struct Object_6;
struct HudWeaponGroupEntryB;
struct HudWeaponGroupScreen;

struct HudBomberScreen {
    u8 unknown_0[0x1C];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x4];
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(HudBomberScreen) == 0x30);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct HudBomberView {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x10];
    Ref<UnitInstance> unitInstance_1C;
    u8 unknown_20[0x4];
    float field_24;
    s32 field_28;
};
static_assert(sizeof(HudBomberView) == 0x2C);
struct UnitInstance {
    u8 unknown_0[0x9D4];
    Ref<UnitInstance> unitInstance_9D4;
    u8 unknown_9D8[0x18];
    float field_9F0;
};
static_assert(sizeof(UnitInstance) == 0x9F4);
struct Object_6 {
    u8 unknown_0[0x50];
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(Object_6) == 0x54);
struct HudWeaponGroupEntryB {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupEntryB) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
#pragma pack(pop)
}
