// xships519340e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships519340e {
#pragma pack(push, 1)
struct ShipCamera;
struct HudShipCrosshairScreen;
struct GuiManager;
struct Hud;
struct HudShipScreen;
struct InGameInterface;
struct Object_8;
struct HudShipScreen45;
struct Object_10;
struct Object_11;
struct Unknown;
struct Object_13;
struct HudObserverSet;
struct Object_15;
struct HudWeaponGroupScreen;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct WarningManager;

struct ShipCamera {
    u8 unknown_0[0x3AC];
    s32 field_3AC;
};
static_assert(sizeof(ShipCamera) == 0x3B0);
struct HudShipCrosshairScreen {
    u8 unknown_0[0x1C];
    u8 field_1C;
    u8 unknown_1D[0x3B];
    s32 field_58;
    u8 unknown_5C[0x7A];
    u8 field_D6;
    u8 unknown_D7[0x5];
    s32 field_DC;
    u8 field_E0;
    u8 unknown_E1[0x1F];
    u8 field_100;
    u8 unknown_101[0x3];
    float field_104;
    u8 field_108;
    u8 field_109;
    u8 unknown_10A[0x2];
};
static_assert(sizeof(HudShipCrosshairScreen) == 0x10C);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Hud {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Hud) == 0x4);
struct HudShipScreen {
    u8 unknown_0[0x38];
    Ref<Object_15> field_38;
    u8 unknown_3C[0x110];
    s32 field_14C;
    u8 unknown_150[0x6];
    u8 field_156;
    u8 field_157;
};
static_assert(sizeof(HudShipScreen) == 0x158);
struct InGameInterface {
    u8 unknown_0[0x50];
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(InGameInterface) == 0x54);
struct Object_8 {
    u8 unknown_0[0xA20];
    s32 field_A20;
    u8 unknown_A24[0x20];
    s32 field_A44;
};
static_assert(sizeof(Object_8) == 0xA48);
struct HudShipScreen45 {
    u8 unknown_0[0x48];
    Ref<Object_11> field_48;
    u8 unknown_4C[0x138];
    Ref<Object_10> field_184;
};
static_assert(sizeof(HudShipScreen45) == 0x188);
struct Object_10 {
    u8 unknown_0[0x980];
    float field_980;
};
static_assert(sizeof(Object_10) == 0x984);
struct Object_11 {
    u8 unknown_0[0x48];
    float field_48;
};
static_assert(sizeof(Object_11) == 0x4C);
struct Unknown {
    u8 unknown_0[0x8];
    u8 field_8;
    u8 unknown_9[0x2F];
    Ref<Object_17> field_38;
    u8 unknown_3C[0x4];
    Ref<Object_13> field_40;
    u8 unknown_44[0x1C];
    s32 field_60;
    s32 field_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    s32 field_74;
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    u8 unknown_84[0xC];
    Ref<Object_18> field_90;
    Ref<Object_19> field_94;
    Ref<Object_20> field_98;
    Ref<Object_21> field_9C;
    Ref<Object_22> field_A0;
    u8 unknown_A4[0x20];
    Ref<Object_23> candidates;
    u8 unknown_C8[0xC];
    Ref<Object_24> candidateIndex;
    u8 unknown_D8[0x30];
    u8 field_108;
    u8 field_109;
    u8 field_10A;
    u8 unknown_10B[0x1];
    float field_10C;
    u8 unknown_110[0x8];
    u8 field_118;
    u8 unknown_119[0x3];
    float field_11C;
    u8 field_120;
    u8 unknown_121[0x3B];
    float field_15C;
    u8 unknown_160[0x28];
    u8 field_188;
    u8 unknown_189[0x3];
};
static_assert(sizeof(Unknown) == 0x18C);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct HudObserverSet {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudObserverSet) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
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
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct WarningManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WarningManager) == 0x4);
#pragma pack(pop)
}
