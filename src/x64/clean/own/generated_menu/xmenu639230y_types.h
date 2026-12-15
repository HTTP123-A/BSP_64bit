// xmenu639230y_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu639230y {
#pragma pack(push, 1)
struct HudColourIconSet;
struct Object_2;
struct Object_3;
struct Object_4;
struct HudMarker;
struct Object_6;
struct GuiWidget;
struct Object_8;
struct InGameHudRootScreen;
struct Unit;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct InGameHudTicker;
struct SizedStoragePool;
struct WeaponDirector;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct GuiText;
struct GuiTimedEntry;
struct Object_28;
struct Object_29;
struct GameplayModifiers;

struct HudColourIconSet {
    u8 unknown_0[0x4];
    Ref<GuiWidget> yellow;
    Ref<GuiWidget> white;
    Ref<GuiWidget> coffee;
    Ref<GuiWidget> blue;
    Ref<GuiWidget> red;
};
static_assert(sizeof(HudColourIconSet) == 0x18);
struct Object_2 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_2) == 0x1C);
struct Object_3 {
    u8 unknown_0[0x54];
    s32 field_54;
};
static_assert(sizeof(Object_3) == 0x58);
struct Object_4 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct HudMarker {
    s32 table;
};
static_assert(sizeof(HudMarker) == 0x4);
struct Object_6 {
    s32 field_0;
    float field_4;
    Ref<Object_2> field_8;
    Ref<Ref<Object_3>> field_C;
    float field_10;
    Ref<Object_3> field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_8 {
    u8 unknown_0[0x18CC];
    Ref<Object_25> items_18CC[1];
    u8 unknown_18D0[0x1C];
    s32 field_18EC;
};
static_assert(sizeof(Object_8) == 0x18F0);
struct InGameHudRootScreen {
    u8 unknown_0[0x34];
    Ref<GuiText> nameText;
    u8 unknown_38[0x4];
    Ref<GuiTimedEntry> weaponText;
    u8 unknown_40[0x10];
    Ref<Object_28> payloadIcon;
    u8 unknown_54[0x10];
    Ref<Object_21> widgetSide1;
    Ref<Object_21> widgetSide0;
    Ref<Unit> shownUnit;
    String shownWeapon;
    u8 unknown_78[0x4];
    Ref<Object_22> healthBar;
    Ref<Object_23> secondBar;
    Ref<Object_29> orderIcon;
    float shownReserve;
};
static_assert(sizeof(InGameHudRootScreen) == 0x8C);
struct Unit {
    u8 unknown_0[0x54];
    s32 side;
    u8 unknown_58[0x314];
    float fullHealth;
    u8 unknown_370[0x60];
    Ref<Unit> planes;
    u8 unknown_3D4[0x164];
    s32 unitClass;
    u8 unknown_53C[0x4E4];
    String damageControl;
    u8 unknown_A28[0x1C];
    s32 damageControlOrder;
    u8 unknown_A48[0x1DC];
    u8 hasMachineGun;
    u8 unknown_C25[0x3];
};
static_assert(sizeof(Unit) == 0xC28);
struct Object_12 {
    u8 unknown_0[0x50];
    Ref<Object_16> field_50;
    Ref<Object_15> field_54;
    u8 unknown_58[0x14];
    Ref<Object_17> field_6C;
    u8 unknown_70[0x4];
    Ref<Object_13> field_74;
};
static_assert(sizeof(Object_12) == 0x78);
struct Object_13 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x1A];
    Ref<Object_14> field_20;
};
static_assert(sizeof(Object_13) == 0x24);
struct Object_14 {
    u8 unknown_0[0x9D4];
    Ref<Unit> unit_9D4;
};
static_assert(sizeof(Object_14) == 0x9D8);
struct Object_15 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_15) == 0x8);
struct Object_16 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x3E];
    s32 field_44;
};
static_assert(sizeof(Object_16) == 0x48);
struct Object_17 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0xB7];
    u8 field_BD;
    u8 unknown_BE[0x2];
};
static_assert(sizeof(Object_17) == 0xC0);
struct InGameHudTicker {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(InGameHudTicker) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct Object_23 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_23) == 0x4);
struct Object_24 {
    u8 unknown_0[0x3C8];
    float field_3C8;
    float field_3CC;
};
static_assert(sizeof(Object_24) == 0x3D0);
struct Object_25 {
    u8 unknown_0[0x28];
    s32 field_28;
};
static_assert(sizeof(Object_25) == 0x2C);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct GuiTimedEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiTimedEntry) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct GameplayModifiers {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplayModifiers) == 0x4);
#pragma pack(pop)
}
