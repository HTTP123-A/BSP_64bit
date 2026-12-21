// xmenu5fb080f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5fb080f {
#pragma pack(push, 1)
struct Math;
struct HudOrderScreen;
struct Unit;
struct Object_4;
struct InGameInterface;
struct HudShipScreen45;
struct Object_8;
struct Game;
struct HudSupportManagerScreen;
struct Object_11;
struct HudHintsScreen;
struct Object_13;
struct AwardTracker;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct MapPing;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct Object_31;
struct GuiText;
struct HudWeaponGroupScreen;

struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct HudOrderScreen {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x7];
    Ref<Object_15> field_C;
    Ref<Object_15> field_10;
    Ref<Object_27> field_14;
    Ref<Object_28> field_18;
    Ref<Object_18> field_1C;
    Ref<Object_18> field_20;
    Ref<Object_29> field_24;
    Ref<Object_30> field_28;
    Ref<Object_31> field_2C;
    Ref<Object_17> field_30;
    Ref<Object_17> field_34;
    u8 unknown_38[0xC];
    Ref<Object_21> pages;
    Ref<Object_22> field_48;
    Ref<Object_23> field_4C;
    Ref<Object_24> field_50;
    Ref<Object_25> field_54;
    Ref<GuiText> guiText_58;
    u8 field_5C;
    u8 field_5D;
    u8 field_5E;
    u8 unknown_5F[0x1];
    float field_60;
    float field_64;
    Math field_68;
    Math field_6C;
    float field_70;
    u8 unknown_74[0xD];
    u8 field_81;
    u8 field_82;
    u8 permanent;
    s32 state;
    Ref<MapPing> mapPing_88;
    u8 field_8C;
    u8 unknown_8D[0x3];
};
static_assert(sizeof(HudOrderScreen) == 0x90);
struct Unit {
    u8 unknown_0[0x284];
    u8 unknown_284[0x4];                     // the unit group: units::RoleState::group (own/ships/role_state.h)
    u8 unknown_288[0x128];
    u8 field_3B0;
    u8 unknown_3B1[0x3];
};
static_assert(sizeof(Unit) == 0x3B4);
struct Object_4 {
    float field_0;
};
static_assert(sizeof(Object_4) == 0x4);
struct InGameInterface {
    u8 unknown_0[0x20];
    s32 field_20;
    u8 unknown_24[0x1C];
    Ref<HudShipScreen45> screenConstructed;
    u8 unknown_44[0xC];
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
    Ref<Object_26> field_54;
    u8 unknown_58[0x4];
    Ref<Object_13> field_5C;
    Ref<Object_8> field_60;
    u8 unknown_64[0x4];
    Ref<Object_19> field_68;
    u8 unknown_6C[0xC];
    Ref<HudOrderScreen> hudOrderScreen_78;
    u8 unknown_7C[0x2C];
    Ref<HudHintsScreen> hudHintsScreen_A8;
    u8 unknown_AC[0x10];
    Ref<HudSupportManagerScreen> hudSupportManagerScreen_BC;
};
static_assert(sizeof(InGameInterface) == 0xC0);
struct HudShipScreen45 {
    u8 unknown_0[0x1C];
    s32 field_1C;
};
static_assert(sizeof(HudShipScreen45) == 0x20);
struct Object_8 {
    u8 unknown_0[0x5];
    u8 field_5;
    u8 unknown_6[0x6A];
    u8 field_70;
    u8 unknown_71[0x3];
};
static_assert(sizeof(Object_8) == 0x74);
struct Game {
    u8 unknown_0[0x18EC];
    s32 localPlayer;
    u8 unknown_18F0[0xD4];
    u8 field_19C4;
    u8 unknown_19C5[0x61F];
    s32 sessionMode;
    u8 unknown_1FE8[0x204];
    float frameTime;
};
static_assert(sizeof(Game) == 0x21F0);
struct HudSupportManagerScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudSupportManagerScreen) == 0x4);
struct Object_11 {
    u8 unknown_0[0x25C];
    u8 field_25C;
    u8 unknown_25D[0x3];
};
static_assert(sizeof(Object_11) == 0x260);
struct HudHintsScreen {
    u8 unknown_0[0x5];
    u8 shown;
    u8 unknown_6[0x2];
    u8 pausing;
    u8 unknown_9[0x3];
};
static_assert(sizeof(HudHintsScreen) == 0xC);
struct Object_13 {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 field_5;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_13) == 0x8);
struct AwardTracker {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTracker) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x3CC];
    s32 field_3CC;
};
static_assert(sizeof(Object_16) == 0x3D0);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_19 {
    u8 unknown_0[0x190];
    u8 field_190;
    u8 unknown_191[0x3];
};
static_assert(sizeof(Object_19) == 0x194);
struct MapPing {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MapPing) == 0x4);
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
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x554];
    s32 field_554;
    s32 field_558;
};
static_assert(sizeof(Object_26) == 0x55C);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct Object_31 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_31) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
#pragma pack(pop)
}
