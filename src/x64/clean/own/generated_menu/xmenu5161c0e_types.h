// xmenu5161c0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu5161c0e {
#pragma pack(push, 1)
struct GuiScroller;
struct Object_3;
struct TacticalLibraryScreen;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_13;
struct Object_15;
struct Object_16;
struct Object_17;
struct FrontEndFrame;
struct GuiManager;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct GuiWidget;
struct GuiText;
struct Object_30;
struct HudPilotScreen;
struct FrontEndManager;
struct UnitInstance;
struct BriefingScreen;
struct Object_35;
struct GuiListbox;
struct InGameHudRoot;
struct HudMarkersScreen;
struct HudWeaponGroupScreen;

struct GuiScroller {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiScroller) == 0x4);
struct Object_3 {
    Ref<Object_13> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct TacticalLibraryScreen {
    u8 unknown_0[0x2C];
    s32 field_2C;
    u8 unknown_30[0x20];
    Ref<GuiListbox> guiListbox_50;
    s32 field_54;
    u8 unknown_58[0x4];
    Ref<GuiListbox> guiListbox_5C;
    u8 unknown_60[0x4];
    GuiScroller field_64;
    u8 unknown_68[0x108];
    Ref<Object_13> items_170[40];
    Object_3 field_210;
    u8 unknown_218[0x1B8];
    s32 field_3D0;
    float field_3D4;
    u8 unknown_3D8[0x5C];
    s32 field_434;
    u8 unknown_438[0x10];
    Ref<Object_5> field_448;
    u8 unknown_44C[0xC0];
    Ref<Object_13> field_50C;
    Ref<Object_13> field_510;
    u8 unknown_514[0x38];
    float field_54C;
    Ref<Object_13> field_550;
    Ref<Object_13> field_554;
    Ref<Object_13> field_558;
};
static_assert(sizeof(TacticalLibraryScreen) == 0x55C);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x70];
    Ref<Object_9> field_70;
};
static_assert(sizeof(Object_8) == 0x74);
struct Object_9 {
    u8 unknown_0[0xB8];
    s32 field_B8;
};
static_assert(sizeof(Object_9) == 0xBC);
struct Object_10 {
    u8 unknown_0[0x61F];
    u8 field_61F;
    u8 field_620;
    u8 unknown_621[0x13];
    u8 field_634;
    u8 unknown_635[0xFB];
    s32 field_730;
    s32 field_734;
};
static_assert(sizeof(Object_10) == 0x738);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_13 {
    u8 unknown_0[0xF0];
    Ref<u8> field_F0;
};
static_assert(sizeof(Object_13) == 0xF4);
struct Object_15 {
    Ref<Object_19> field_0;
    u32 field_4;
    u8 unknown_8[0x2C];
    u32 field_34;
};
static_assert(sizeof(Object_15) == 0x38);
struct Object_16 {
    Ref<Object_19> field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_16) == 0xC);
struct Object_17 {
    Ref<Object_19> field_0;
    u32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct FrontEndFrame {
    u32 backdrops[3];
    Object_15 set;
    u8 unknown_44[0xCC];
    Object_16 field_110;
    u8 unknown_11C[0x1C];
    Object_17 field_138;
    u8 unknown_144[0x1C];
    s32 field_160;
};
static_assert(sizeof(FrontEndFrame) == 0x164);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    Ref<GuiManager> guiManager_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_19> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Object_21 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct Object_22 {
    Ref<Object_19> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    Ref<Object_19> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    Ref<GuiWidget> guiWidget_0[1];
    u8 unknown_4[0x15C];
    s32 field_160;
};
static_assert(sizeof(Object_27) == 0x164);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiText {
    u8 unknown_0[0x114];
    float width;
};
static_assert(sizeof(GuiText) == 0x118);
struct Object_30 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct HudPilotScreen {
    u8 unknown_0[0x1C];
    Ref<UnitInstance> unitInstance_1C;
    u8 unknown_20[0xC];
    Ref<GuiWidget> guiWidget_2C;
};
static_assert(sizeof(HudPilotScreen) == 0x30);
struct FrontEndManager {
    u8 unknown_0[0x40];
    Ref<InGameHudRoot> screens;
    u8 unknown_44[0x4];
    Ref<HudMarkersScreen> hudMarkersScreen_48;
    u8 unknown_4C[0x4];
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(FrontEndManager) == 0x54);
struct UnitInstance {
    u8 unknown_0[0x9D4];
    s32 field_9D4;
};
static_assert(sizeof(UnitInstance) == 0x9D8);
struct BriefingScreen {
    u8 unknown_0[0x114];
    Ref<Ref<Object_35>> historyPage;
    s32 field_118;
    u8 unknown_11C[0x4];
    u32 currentPage;
};
static_assert(sizeof(BriefingScreen) == 0x124);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
struct HudMarkersScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudMarkersScreen) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
#pragma pack(pop)
}
