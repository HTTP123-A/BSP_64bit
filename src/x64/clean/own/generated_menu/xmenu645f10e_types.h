// xmenu645f10e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu645f10e {
#pragma pack(push, 1)
struct CallbackOwner;
struct Object_4;
struct TargetObserver;
struct InGameHudRootScreen;
struct Observer;
struct GuiWidget;
struct GuiManager;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct InGameHudRoot;
struct Unit;
struct FrontEndManager;
struct CharacterString;
struct Logic_error_std;

struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct Object_4 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct TargetObserver {
    u8 unknown_0[0x14];
    Ref<Observer> target;
};
static_assert(sizeof(TargetObserver) == 0x18);
struct InGameHudRootScreen {
    u32 table;
    u8 unknown_4[0x4];
    CallbackOwner listener;
    u8 unknown_C[0x10];
    s32 field_1C;
    u8 forceSelection;
    u8 unknown_21[0x7];
    Ref<GuiWidget> guiWidget_28;
    Ref<GuiWidget> guiWidget_2C;
    Ref<GuiWidget> guiWidget_30;
    Ref<GuiWidget> nameText;
    u8 unknown_38[0x4];
    Ref<GuiWidget> weaponText;
    Ref<GuiWidget> guiWidget_40;
    u8 unknown_44[0xC];
    Ref<GuiWidget> payloadIcon;
    u8 unknown_54[0x8];
    Ref<GuiWidget> guiWidget_5C;
    Ref<GuiWidget> guiWidget_60;
    Ref<GuiWidget> widgetSide1;
    Ref<GuiWidget> widgetSide0;
    s32 shownUnit;
    String shownWeapon;
    s32 wantedUnit;
    Ref<GuiWidget> healthBar;
    Ref<GuiWidget> secondBar;
    Ref<GuiWidget> orderIcon;
    float shownReserve;
    u8 unknown_8C[0x4];
    s32 field_90;
    s32 field_94;
    s32 field_98;
    u8 unknown_9C[0x4];
    s32 field_A0;
    s32 field_A4;
    s32 field_A8;
    Object_4 field_AC;
    float awardTime;
    u8 selectionChanged;
    u8 unknown_C1[0xB];
    s32 field_CC;
    TargetObserver observer;
    u8 unknown_E8[0x10];
    Ref<GuiWidget> guiWidget_F8;
    Ref<GuiWidget> powerUpTemplate;
    Ref<GuiWidget> clockTemplate;
    u8 unknown_104[0x4];
    Ref<Object_9> field_108;
    Ref<Object_9> field_10C;
    s32 field_110;
    u8 unknown_114[0x4];
    s32 field_118;
    s32 field_11C;
    s32 field_120;
    u8 unknown_124[0x4];
    s32 field_128;
    s32 field_12C;
    s32 field_130;
    u8 unknown_134[0x4];
    s32 field_138;
    s32 field_13C;
    s32 field_140;
    u8 unknown_144[0x4];
    s32 field_148;
    s32 field_14C;
    s32 field_150;
    u8 unknown_154[0x4];
    s32 field_158;
    s32 field_15C;
    s32 field_160;
    u8 unknown_164[0x4];
    s32 field_168;
    s32 field_16C;
    s32 field_170;
};
static_assert(sizeof(InGameHudRootScreen) == 0x174);
struct Observer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Observer) == 0x4);
struct GuiWidget {
    u8 unknown_0[0xFC];
    u8 field_FC;
    u8 unknown_FD[0x3];
};
static_assert(sizeof(GuiWidget) == 0x100);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_9 {
    s32 items_0[1];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x1A8];
    s32 field_1A8;
    u8 unknown_1AC[0x1CD];
    u8 field_379;
    u8 unknown_37A[0x56];
    Ref<Observer> observer_3D0;
};
static_assert(sizeof(Object_11) == 0x3D4);
struct Object_12 {
    u8 unknown_0[0x18EC];
    s32 field_18EC;
};
static_assert(sizeof(Object_12) == 0x18F0);
struct InGameHudRoot {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InGameHudRoot) == 0x4);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct FrontEndManager {
    u8 unknown_0[0x4];
    s32 currentInterface;
    u8 unknown_8[0x14];
    s32 currentArgument;
    s32 requestedInterface;
    u8 unknown_24[0x14];
    s32 requestedArgument;
};
static_assert(sizeof(FrontEndManager) == 0x3C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
#pragma pack(pop)
}
