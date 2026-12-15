// xmenuaa5b40e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xmenuaa5b40e {
#pragma pack(push, 1)
struct GuiListbox;
struct Object_2;
struct Object_4;
struct Object_5;
struct GuiStringList;
struct GuiManager;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_13;
struct Object_14;
struct GuiWidget;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_19;
struct UIContext;
struct Object_21;
struct GuiButton;
struct Object_23;
struct Object_24;
struct SizedStoragePool;
struct Object_26;
struct Object_27;
struct Object_28;
struct GeneratedModel;
struct Object_30;
struct Object_31;
struct GuiLayout;
struct Node;
struct Object_34;
struct Object_35;
struct TaggedValue;
struct Object_37;
struct Object_38;
struct Object_39;
struct GuiMovie;

struct GuiListbox {
    s32 vtable;
    u8 unknown_4[0xE8];
    s32 field_EC;
    float field_F0;
    float firstPair;
    float field_F8;
    u32 items;
    u8 unknown_100[0x8];
    s32 selection;
    s32 field_10C;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    u8 field_11C;
    u8 field_11D;
    u8 field_11E;
    u8 isHorizontal;
    u8 field_120;
    u8 field_121;
    u8 unknown_122[0x2];
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    u8 field_138;
    u8 unknown_139[0x3];
    float field_13C;
    u8 field_140;
    u8 field_141;
    u8 unknown_142[0x2];
    s32 field_144;
    u8 isPaged;
    u8 field_149;
    u8 field_14A;
    u8 unknown_14B[0x1];
    u32 allItems;
    u8 unknown_150[0x8];
    s32 pageSize;
    s32 backwardIcon;
    s32 forwardIcon;
    s32 firstOfPage;
    float field_168;
    u32 field_16C;
};
static_assert(sizeof(GuiListbox) == 0x170);
struct Object_2 {
    u8 unknown_0[0xEC];
    s32 field_EC;
    float field_F0;
    float field_F4;
    float field_F8;
    u32 field_FC;
    u8 unknown_100[0x8];
    s32 field_108;
    s32 field_10C;
    s32 field_110;
    s32 field_114;
    s32 field_118;
    u8 field_11C;
    u8 field_11D;
    u8 field_11E;
    u8 field_11F;
    u8 field_120;
    u8 field_121;
    u8 unknown_122[0x2];
    float field_124;
    float field_128;
    float field_12C;
    float field_130;
    float field_134;
    u8 field_138;
    u8 unknown_139[0x3];
    float field_13C;
    u8 field_140;
    u8 field_141;
    u8 unknown_142[0x2];
    s32 field_144;
    u8 field_148;
    u8 field_149;
    u8 field_14A;
    u8 unknown_14B[0x1];
    u32 field_14C;
    u8 unknown_150[0x8];
    s32 field_158;
    s32 field_15C;
    s32 field_160;
    s32 field_164;
    float field_168;
    u32 field_16C;
};
static_assert(sizeof(Object_2) == 0x170);
struct Object_4 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    u8 unknown_0[0x4];
    Ref<Object_8> field_4;
    Ref<Object_8> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct GuiStringList {
    u8 unknown_0[0x4];
    s32 head;
    s32 size;
};
static_assert(sizeof(GuiStringList) == 0xC);
struct GuiManager {
    s32 field_0;
    u8 unknown_4[0x4];
    Object_4 field_8;
    Object_5 pages;
    s32 field_24;
    Ref<Object_10> field_28;
    Ref<Object_11> field_2C;
    s32 loadedScene;
    GuiStringList field_34;
    s32 field_40;
    u8 unknown_44[0x4];
    u8 pointerEnabled;
    u8 unknown_49[0x13];
    float pointer;
    float field_60;
    u8 unknown_64[0x8];
    s32 onlyPage;
};
static_assert(sizeof(GuiManager) == 0x70);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x9];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_7) == 0x18);
struct Object_8 {
    Ref<Object_9> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_14) == 0x2);
struct GuiWidget {
    u8 unknown_0[0x4];
    u32 head;
    u32 size;
    float position;
    u8 unknown_10[0x8];
    float pivot;
    float field_1C;
    float field_20;
    float field_24;
    float scale;
    u8 unknown_2C[0x1C];
    float field_48;
    Ref<Object_15> sceneNode;
    float colour;
    u8 unknown_54[0x10];
    Object_13 children;
    u8 unknown_6C[0xC];
    Object_14 handlesInput;
    u8 unknown_7A[0xA];
    u8 field_84;
    u8 unknown_85[0x1F];
    float field_A4;
    u8 unknown_A8[0xC];
    float field_B4;
    u8 unknown_B8[0xC];
    float field_C4;
    u8 unknown_C8[0x14];
    s32 handler;
    s32 wideScreenAnchor;
    u8 field_E4;
    u8 unknown_E5[0x3];
};
static_assert(sizeof(GuiWidget) == 0xE8);
struct Object_15 {
    u8 unknown_0[0x138];
    u32 field_138;
};
static_assert(sizeof(Object_15) == 0x13C);
struct Object_16 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_16) == 0x20);
struct Object_17 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct UIContext {
    s32 vtable;
    s32 head;
    u8 unknown_8[0x4];
    float position;
    float field_10;
    float field_14;
    float pivot;
    float field_1C;
    float size;
    float field_24;
    float scale;
    float field_2C;
    float hitOffset;
    float field_34;
    float hitClip;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    s32 sceneNode;
    float colour;
    float field_54;
    float field_58;
    float field_5C;
    s32 cloneFlagsIndex;
    Object_19 children;
    s32 parent;
    u8 field_74;
    u8 field_75;
    u8 field_76;
    u8 field_77;
    u8 handlesInput;
    u8 doubleClickMode;
    u8 unknown_7A[0x2];
    float pressTime;
    float clock;
    u8 field_84;
    u8 unknown_85[0x3];
    s32 timedEntries;
    s32 timedEntryCount;
    s32 timedEntryCapacity;
    float field_94;
    u8 unknown_98[0xC];
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    u8 unknown_C8[0xC];
    u8 hovered;
    u8 unknown_D5[0x3];
    s32 field_D8;
    s32 handler;
    s32 wideScreenAnchor;
};
static_assert(sizeof(UIContext) == 0xE4);
struct Object_21 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_21) == 0x8);
struct GuiButton {
    u8 unknown_0[0x64];
    Object_21 children;
};
static_assert(sizeof(GuiButton) == 0x6C);
struct Object_23 {
    Ref<Object_23> field_0;
    Ref<GeneratedModel> generatedModel_4;
    Ref<Object_24> field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4C];
    Ref<Node> node_4C;
};
static_assert(sizeof(Object_24) == 0x50);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_26 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_26) == 0x8);
struct Object_27 {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct GeneratedModel {
    u8 unknown_0[0x4];
    Ref<Ref<GeneratedModel>> references;
    u8 unknown_8[0x44];
    Ref<Node> node_4C;
    u8 unknown_50[0x20];
    Ref<GuiWidget> guiWidget_70;
};
static_assert(sizeof(GeneratedModel) == 0x74);
struct Object_30 {
    u8 unknown_0[0xD];
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_30) == 0x10);
struct Object_31 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct GuiLayout {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiLayout) == 0x4);
struct Node {
    u8 unknown_0[0x138];
    u32 boundsState;
};
static_assert(sizeof(Node) == 0x13C);
struct Object_34 {
    u32 table;
    s32 field_4;
};
static_assert(sizeof(Object_34) == 0x8);
struct Object_35 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct TaggedValue {
    s32 tag;
    s32 value;
};
static_assert(sizeof(TaggedValue) == 0x8);
struct Object_37 {
    s32 field_0;
    s32 field_4;
    float field_8;
};
static_assert(sizeof(Object_37) == 0xC);
struct Object_38 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_38) == 0x4);
struct Object_39 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_39) == 0x8);
struct GuiMovie {
    u8 unknown_0[0x20];
    float size;
    float field_24;
    u8 unknown_28[0xCC];
    u8 firstPair;
    u8 unknown_F5[0x7];
    u32 button;
};
static_assert(sizeof(GuiMovie) == 0x100);
#pragma pack(pop)
}
