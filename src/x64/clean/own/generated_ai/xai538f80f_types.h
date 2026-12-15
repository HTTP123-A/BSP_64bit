// xai538f80f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai538f80f {
#pragma pack(push, 1)
struct Simple3dScene;
struct Length_error_std;
struct HudFormationScreen;
struct Object_5;
struct GuiWidget;
struct GuiManager;
struct GuiListbox;
struct Camera;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct SizedStoragePool;
struct Object_15;
struct Matrix;
struct Object_18;
struct Object_16;
struct Object_19;
struct Node;
struct EntityPose;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct Object_26;

struct Simple3dScene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Simple3dScene) == 0x4);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct HudFormationScreen {
    u8 unknown_0[0x8];
    Simple3dScene field_8;
    s32 field_C;
    Ref<Camera> camera_10;
    u8 unknown_14[0x8];
    float field_1C;
    float field_20;
    u8 unknown_24[0x8];
    s32 field_2C;
    u8 unknown_30[0x48];
    u32 field_78;
    u8 unknown_7C[0x4];
    float field_80;
    u8 unknown_84[0x8];
    s32 field_8C;
    float field_90;
    u8 field_94;
    u8 field_95;
    u8 unknown_96[0x2];
    Ref<GuiWidget> guiWidget_98;
    Ref<GuiWidget> guiWidget_9C;
    Ref<GuiWidget> guiWidget_A0;
    Ref<GuiWidget> guiWidget_A4;
    Ref<GuiWidget> guiWidget_A8;
    Ref<GuiListbox> guiListbox_AC;
    Ref<GuiListbox> guiListbox_B0;
    Ref<GuiListbox> guiListbox_B4;
    Ref<GuiListbox> guiListbox_B8;
    Ref<GuiListbox> guiListbox_BC;
    Ref<GuiListbox> guiListbox_C0;
    Ref<GuiListbox> guiListbox_C4;
    Ref<GuiListbox> guiListbox_C8;
    Ref<GuiListbox> guiListbox_CC;
    Ref<GuiListbox> guiListbox_D0;
    Ref<GuiListbox> guiListbox_D4;
    Ref<GuiListbox> guiListbox_D8;
    Ref<GuiListbox> guiListbox_DC;
    Ref<GuiListbox> guiListbox_E0;
    Ref<GuiListbox> guiListbox_E4;
    Ref<GuiListbox> guiListbox_E8;
    Ref<GuiListbox> guiListbox_EC;
    Ref<GuiListbox> guiListbox_F0;
    Ref<GuiListbox> guiListbox_F4;
    Ref<GuiListbox> guiListbox_F8;
    Ref<GuiListbox> guiListbox_FC;
    Ref<GuiListbox> guiListbox_100;
    Ref<GuiListbox> guiListbox_104;
    Ref<GuiListbox> guiListbox_108;
    Ref<GuiListbox> guiListbox_10C;
    u8 unknown_110[0x28];
    s32 field_138;
    u8 unknown_13C[0x10];
    float field_14C;
    float field_150;
    u8 unknown_154[0x10];
    float field_164;
    u8 field_168;
    u8 field_169;
    u8 unknown_16A[0x6];
    s32 field_170;
    Ref<Object_26> field_174;
    s32 field_178;
    u8 unknown_17C[0x8];
    float field_184;
    float field_188;
    float field_18C;
    float field_190;
    Length_error_std field_194;
    Ref<Object_22> field_198;
    u8 unknown_19C[0x4];
    Length_error_std field_1A0;
    Ref<Object_24> field_1A4;
};
static_assert(sizeof(HudFormationScreen) == 0x1A8);
struct Object_5 {
    Ref<Node> node_0;
    float field_4;
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct GuiListbox {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiListbox) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_10 {
    u8 unknown_0[0x434];
    float field_434;
};
static_assert(sizeof(Object_10) == 0x438);
struct Object_11 {
    u8 unknown_0[0x19CC];
    Ref<Object_12> field_19CC;
};
static_assert(sizeof(Object_11) == 0x19D0);
struct Object_12 {
    u8 unknown_0[0x34C];
    Ref<Object_13> field_34C;
};
static_assert(sizeof(Object_12) == 0x350);
struct Object_13 {
    u8 unknown_0[0x4];
    Ref<Object_13> field_4;
    Ref<Object_16> field_8;
};
static_assert(sizeof(Object_13) == 0xC);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_15 {
    u32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct Matrix {
    float row;
    float field_4;
    float field_8;
    float w0;
    float up;
    float field_14;
    float field_18;
    float w1;
    float forward;
    float field_24;
    float field_28;
    float w2;
    float place;
    float field_34;
    float field_38;
    float one;
};
static_assert(sizeof(Matrix) == 0x40);
struct Object_18 {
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
static_assert(sizeof(Object_18) == 0x40);
struct Object_16 {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x3];
    Object_18 field_CC;
    u8 field_10C;
    u8 unknown_10D[0x3];
};
static_assert(sizeof(Object_16) == 0x110);
struct Object_19 {
    u8 unknown_0[0xC];
    Ref<Node> node_C;
};
static_assert(sizeof(Object_19) == 0x10);
struct Node {
    u8 unknown_0[0x34];
    Ref<Node> firstChild;
    u8 unknown_38[0x4];
    Ref<Node> next;
};
static_assert(sizeof(Node) == 0x40);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<Object_23> field_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_23>> field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
    Ref<Object_25> field_4;
};
static_assert(sizeof(Object_24) == 0x8);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_25>> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
#pragma pack(pop)
}
