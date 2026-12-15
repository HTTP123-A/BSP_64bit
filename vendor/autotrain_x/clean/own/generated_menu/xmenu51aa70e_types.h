// xmenu51aa70e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenu51aa70e {
#pragma pack(push, 1)
struct Object_2;
struct BriefingScreen;
struct FrontEnd;
struct Object_3;
struct Object_6;
struct GuiWidget;
struct Object_8;
struct Object_9;
struct Object_10;
struct CharacterString;
struct Logic_error_std;
struct Object_13;
struct Bad_alloc_std;
struct Object_16;
struct Object_17;
struct BriefingMissionData;
struct GuiListbox;
struct GuiManager;
struct CallbackOwner;
struct HudBinocularsScreen;
struct SingletonLifetime;
struct Object_23;
struct UnitDebugInspector;
struct Object_25;
struct Object_26;
struct SceneNode;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct BriefingScreen {
    u8 unknown_0[0x8];
    u32 field_8;
    u8 unknown_C[0x4];
    Ref<GuiListbox> guiListbox_10;
    Ref<GuiListbox> objectivesA;
    Ref<GuiListbox> guiListbox_18;
    Ref<GuiListbox> guiListbox_1C;
    Ref<Object_25> field_20;
    Ref<Object_26> objectivesB;
    Ref<Object_6> field_28;
    Object_2 field_2C;
    s32 field_34;
    Ref<Object_9> field_38;
    Object_2 field_3C;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    u8 unknown_50[0x10];
    Ref<GuiListbox> guiListbox_60;
    u8 unknown_64[0x48];
    Ref<s32> field_AC;
    s32 field_B0;
    u8 unknown_B4[0x48];
    s32 field_FC;
    s32 field_100;
    u8 unknown_104[0x10];
    s32 historyPage;
};
static_assert(sizeof(BriefingScreen) == 0x118);
struct FrontEnd {
    u8 field_0;
    u8 unknown_1[0x3];
};
static_assert(sizeof(FrontEnd) == 0x4);
struct Object_3 {
    u8 unknown_0[0x3];
    u8 items_3[1];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_6 {
    Ref<GuiWidget> guiWidget_0[1];
};
static_assert(sizeof(Object_6) == 0x4);
struct GuiWidget {
    u8 unknown_0[0x4C];
    Ref<SceneNode> sceneNode;
};
static_assert(sizeof(GuiWidget) == 0x50);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    Ref<Object_10> items_0[1];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4C];
    Ref<SceneNode> sceneNode_4C;
};
static_assert(sizeof(Object_10) == 0x50);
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
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_17) == 0x10);
struct BriefingMissionData {
    u8 unknown_0[0x14];
    String field_14;
    Object_16 field_1C;
    Object_17 field_2C;
};
static_assert(sizeof(BriefingMissionData) == 0x3C);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct HudBinocularsScreen {
    s32 field_0;
    u8 unknown_4[0x4];
    CallbackOwner field_8;
    u8 unknown_C[0x10];
    Ref<GuiListbox> guiListbox_1C;
    Ref<GuiListbox> guiListbox_20;
    u8 field_24;
    u8 unknown_25[0x3];
    float field_28;
    u8 field_2C;
    u8 field_2D;
    u8 field_2E;
    u8 unknown_2F[0x1];
    s32 field_30;
    u8 field_34;
    u8 field_35;
    u8 unknown_36[0x2];
    float field_38;
    float field_3C;
    s32 field_40;
};
static_assert(sizeof(HudBinocularsScreen) == 0x44);
struct SingletonLifetime {
    u8 unknown_0[0x10];
    Ref<Object_23> field_10;
};
static_assert(sizeof(SingletonLifetime) == 0x14);
struct Object_23 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_23) == 0x1C);
struct UnitDebugInspector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitDebugInspector) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct SceneNode {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneNode) == 0x4);
#pragma pack(pop)
}
