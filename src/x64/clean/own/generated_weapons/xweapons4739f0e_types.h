// xweapons4739f0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xweapons4739f0e {
#pragma pack(push, 1)
struct Object_2;
struct BulletVisualClassRegistry;
struct Object_3;
struct BulletVisualClass;
struct Object_5;
struct LuaObject;
struct Object_7;
struct Object_9;
struct TacticalLibraryScreen;
struct GuiListbox;
struct GuiWidget;
struct GuiText;
struct HudBomberScreen;
struct Object_15;
struct Observer;
struct UnitInstance;
struct HudBinoculars;
struct HudWeaponGroupScreen;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct BulletVisualClassRegistry {
    s32 field_0;
    Object_2 field_4;
};
static_assert(sizeof(BulletVisualClassRegistry) == 0x10);
struct Object_3 {
    Ref<Object_3> field_0;
    Ref<Object_3> field_4;
    Ref<Object_3> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_3) == 0x18);
struct BulletVisualClass {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(BulletVisualClass) == 0x10);
struct Object_5 {
    Ref<BulletVisualClass> bulletVisualClass_0;
    Ref<BulletVisualClass> bulletVisualClass_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_9 {
    s32 field_0;
};
static_assert(sizeof(Object_9) == 0x4);
struct TacticalLibraryScreen {
    u8 unknown_0[0xAC];
    Ref<GuiWidget> rowTemplate;
    u8 unknown_B0[0x8];
    Ref<GuiListbox> listbox;
    u8 unknown_BC[0x260];
    Object_9 field_31C;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x320);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x77];
    u8 field_77;
};
static_assert(sizeof(GuiWidget) == 0x78);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct HudBomberScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x10];
    Ref<Observer> observer_1C;
    u8 unknown_20[0x8];
    s32 field_28;
};
static_assert(sizeof(HudBomberScreen) == 0x2C);
struct Object_15 {
    u8 unknown_0[0x4C];
    Ref<HudBinoculars> hudBinoculars_4C;
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(Object_15) == 0x54);
struct Observer {
    u8 unknown_0[0x9D4];
    Ref<UnitInstance> unitInstance_9D4;
};
static_assert(sizeof(Observer) == 0x9D8);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct HudBinoculars {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudBinoculars) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
#pragma pack(pop)
}
