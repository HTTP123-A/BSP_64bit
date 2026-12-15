// xai536800m_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai536800m {
#pragma pack(push, 1)
struct Simple3dScene;
struct CallbackOwner;
struct Object_4;
struct Object_5;
struct HudFormationScreen;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct GuiManager;
struct Object_13;
struct Object_14;
struct Object_15;
struct HudWeaponGroupScreen;
struct CameraMover;
struct GuiListbox;
struct HudHintsScreen;
struct Observer;

struct Simple3dScene {
    s32 field_0;
};
static_assert(sizeof(Simple3dScene) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct HudFormationScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    Simple3dScene field_8;
    u8 unknown_C[0x58];
    CallbackOwner field_64;
    u8 unknown_68[0x10];
    s32 field_78;
    u8 unknown_7C[0x1C];
    s32 field_98;
    s32 field_9C;
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    Ref<GuiListbox> guiListbox_AC;
    u8 unknown_B0[0x60];
    Object_4 field_110;
    Object_4 field_11C;
    u8 unknown_128[0x4];
    Ref<Object_10> field_12C;
    Ref<Object_10> field_130;
    s32 field_134;
    u8 unknown_138[0x60];
    Ref<Object_15> field_198;
    s32 field_19C;
    Object_5 field_1A0;
};
static_assert(sizeof(HudFormationScreen) == 0x1AC);
struct Object_6 {
    Ref<Object_4> field_0;
    Ref<Object_8> field_4;
    u8 unknown_8[0x4];
    Ref<Object_8> field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct Object_7 {
    u8 unknown_0[0xA8];
    Ref<HudHintsScreen> hudHintsScreen_A8;
};
static_assert(sizeof(Object_7) == 0xAC);
struct Object_8 {
    Ref<Object_8> field_0;
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    u8 unknown_C[0x4];
    Ref<Object_9> field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_8) == 0x18);
struct Object_9 {
    u8 unknown_0[0x4];
    Ref<Observer> observer_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    s32 items_0[1];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_13 {
    Ref<Object_13> field_0;
    Ref<Object_13> field_4;
    Ref<Object_14> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    Ref<Object_15> field_0;
    Ref<Object_15> field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x20];
    Ref<CameraMover> entries;
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x24);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct HudHintsScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudHintsScreen) == 0x4);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
#pragma pack(pop)
}
