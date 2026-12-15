// xmenu51f830e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu51f830e {
#pragma pack(push, 1)
struct CheatMenuScreen;
struct Object_3;
struct GuiManager;
struct ObserverHandle;
struct HudCommandBuildingView;
struct Object_7;
struct Object_8;
struct Observer;
struct Direction;
struct UnitInstance;
struct Object_12;
struct BSP;
struct Game;
struct Object_15;
struct Object_16;
struct Object_18;
struct Object_17;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct HudBinoculars;
struct HudWeaponGroupScreen;
struct SzurkeNyil;

struct CheatMenuScreen {
    s32 field_0;
    u8 field_4;
    u8 unknown_5[0x7];
    s32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
};
static_assert(sizeof(CheatMenuScreen) == 0x20);
struct Object_3 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
};
static_assert(sizeof(Object_3) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct ObserverHandle {
    s32 vtable;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 active;
    u8 unknown_11[0x3];
    Ref<Observer> observed;
};
static_assert(sizeof(ObserverHandle) == 0x18);
struct HudCommandBuildingView {
    u8 unknown_0[0x8];
    ObserverHandle field_8;
    Ref<BSP> bsp_20;
};
static_assert(sizeof(HudCommandBuildingView) == 0x24);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_7) == 0x40);
struct Object_8 {
    u8 unknown_0[0x4C];
    Ref<HudBinoculars> hudBinoculars_4C;
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(Object_8) == 0x54);
struct Observer {
    u8 unknown_0[0x538];
    Ref<Object_12> field_538;
};
static_assert(sizeof(Observer) == 0x53C);
struct Direction {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Direction) == 0x4);
struct UnitInstance {
    u8 unknown_0[0xC8];
    u8 poseIsFresh;
    u8 unknown_C9[0x23];
    Direction field_EC;
};
static_assert(sizeof(UnitInstance) == 0xF0);
struct Object_12 {
    u8 unknown_0[0x198];
    float field_198;
    float field_19C;
    float field_1A0;
};
static_assert(sizeof(Object_12) == 0x1A4);
struct BSP {
    u8 unknown_0[0x384];
    float field_384;
    float field_388;
    float field_38C;
    float field_390;
    float field_394;
    float field_398;
    float field_39C;
    u8 unknown_3A0[0xC];
    Ref<UnitInstance> unitInstance_3AC;
    u8 unknown_3B0[0x38];
    s32 field_3E8;
    float field_3EC;
    float field_3F0;
};
static_assert(sizeof(BSP) == 0x3F4);
struct Game {
    u8 unknown_0[0x18EC];
    s32 localPlayer;
    u8 unknown_18F0[0xDC];
    s32 world;
    u8 unknown_19D0[0x7D4];
    Ref<SzurkeNyil> sightings[1];
};
static_assert(sizeof(Game) == 0x21A8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x5C];
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    u8 field_60;
    u8 unknown_61[0x3];
};
static_assert(sizeof(Object_16) == 0x64);
struct Object_18 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    float field_C;
    s32 field_10;
    float field_14;
    s32 field_18;
    float field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_18) == 0x24);
struct Object_17 {
    s32 field_0;
    s32 field_4;
    Object_18 field_8;
};
static_assert(sizeof(Object_17) == 0x2C);
struct Object_19 {
    u8 unknown_0[0x14];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    s32 field_0;
    float field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_21) == 0x10);
struct Object_22 {
    Ref<Object_17> field_0;
    Ref<Object_18> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct HudBinoculars {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudBinoculars) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
struct SzurkeNyil {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SzurkeNyil) == 0x4);
#pragma pack(pop)
}
