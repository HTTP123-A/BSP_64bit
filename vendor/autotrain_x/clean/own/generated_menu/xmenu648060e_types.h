// xmenu648060e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu648060e {
#pragma pack(push, 1)
struct Object_2;
struct InGameHudRootScreen;
struct SizedStoragePool;
struct InGameHudTicker;
struct InGameHudRoot;
struct FrontEndManager;
struct Game;
struct HudWidgetQuadFade;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Unknown;
struct CallbackOwner;
struct HudPeriscopeScreen;
struct UnitInstance;
struct GuiManager;
struct Object_19;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct HudUnitView;
struct Observer;
struct Object_28;
struct GUI;
struct GuiText;
struct HudWeaponGroupScreen;
struct GuiWidget;
struct AwardTable;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct InGameHudRootScreen {
    u8 unknown_0[0x5C];
    Ref<GUI> gui_5C;
    Ref<GuiText> guiText_60;
    u8 unknown_64[0x48];
    Object_2 field_AC;
};
static_assert(sizeof(InGameHudRootScreen) == 0xB4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct InGameHudTicker {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(InGameHudTicker) == 0x8);
struct InGameHudRoot {
    u8 unknown_0[0x90];
    s32 field_90;
    s32 field_94;
    u8 unknown_98[0x28];
    u8 field_C0;
    u8 unknown_C1[0x3];
};
static_assert(sizeof(InGameHudRoot) == 0xC4);
struct FrontEndManager {
    u8 unknown_0[0x4];
    s32 currentInterface;
    u8 unknown_8[0x14];
    s32 currentArgument;
    s32 requestedInterface;
    u8 unknown_24[0x14];
    s32 requestedArgument;
    u8 unknown_3C[0x14];
    Ref<HudWeaponGroupScreen> hudWeaponGroupScreen_50;
};
static_assert(sizeof(FrontEndManager) == 0x54);
struct Game {
    u8 unknown_0[0x1FE4];
    s32 sessionMode;
};
static_assert(sizeof(Game) == 0x1FE8);
struct HudWidgetQuadFade {
    Ref<Object_10> field_0;
    Ref<Object_11> field_4;
    Ref<Object_12> field_8;
    Ref<Object_13> field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    s32 field_20;
};
static_assert(sizeof(HudWidgetQuadFade) == 0x24);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Unknown {
    s32 vtable;
    u8 unknown_4[0x8];
    u32 field_C;
    u8 unknown_10[0xC];
    s32 field_1C;
    s32 field_20;
    u8 unknown_24[0x54];
    s32 field_78;
    s32 field_7C;
    s32 field_80;
    u8 unknown_84[0xEC];
    s32 field_170;
    s32 field_174;
    s32 field_178;
    s32 field_17C;
    u8 field_180;
    u8 unknown_181[0x3];
    s32 field_184;
    u8 unknown_188[0x4];
    s32 field_18C;
    s32 field_190;
    s32 field_194;
    s32 field_198;
    float field_19C;
    float field_1A0;
    float field_1A4;
    float field_1A8;
    s32 field_1AC;
};
static_assert(sizeof(Unknown) == 0x1B0);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct HudPeriscopeScreen {
    s32 field_0;
    u8 unknown_4[0x1];
    u8 field_5;
    u8 unknown_6[0x2];
    CallbackOwner field_8;
    u8 unknown_C[0x14];
    Ref<Object_25> field_20;
    Ref<UnitInstance> unitInstance_24;
    u8 unknown_28[0x8];
    Ref<Object_24> field_30;
    u8 unknown_34[0x4];
    Ref<Object_23> field_38;
    Ref<Object_22> field_3C;
    Ref<Object_21> field_40;
    u8 unknown_44[0x8];
    Ref<Object_20> field_4C;
    Ref<Object_19> field_50;
    u8 unknown_54[0x8];
    float field_5C;
    u8 unknown_60[0xC];
    Ref<GuiWidget> guiWidget_6C;
    Ref<Object_25> field_70;
    s32 field_74;
};
static_assert(sizeof(HudPeriscopeScreen) == 0x78);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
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
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct HudUnitView {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x18];
    Ref<Observer> observer_24;
    u8 unknown_28[0x34];
    float field_5C;
    u8 unknown_60[0x14];
    s32 field_74;
};
static_assert(sizeof(HudUnitView) == 0x78);
struct Observer {
    u8 unknown_0[0x122C];
    s32 field_122C;
};
static_assert(sizeof(Observer) == 0x1230);
struct Object_28 {
    u8 unknown_0[0x66];
    u8 field_66;
    u8 unknown_67[0x1];
};
static_assert(sizeof(Object_28) == 0x68);
struct GUI {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GUI) == 0x4);
struct GuiText {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiText) == 0x4);
struct HudWeaponGroupScreen {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWeaponGroupScreen) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct AwardTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AwardTable) == 0x4);
#pragma pack(pop)
}
