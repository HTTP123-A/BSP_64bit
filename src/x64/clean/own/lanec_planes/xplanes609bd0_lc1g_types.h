// xplanes609bd0_lc1g_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xplanes609bd0_lc1g {
#pragma pack(push, 1)
struct EffectReference;
struct HudWidgetQuadFade;
struct Object_4;
struct HudPlaneScreen;
struct Object_5;
struct Vector3;
struct Camera;
struct Object_8;
struct Matrix;
struct GameTuning;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_16;
struct EntityPose;
struct Object_17;
struct Object_18;
struct GuiWidget;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct Vector3f;
struct Object_25;
struct Object_26;
struct PointEffect;
struct CameraMover;
struct Recon;

struct EffectReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(EffectReference) == 0x4);
struct HudWidgetQuadFade {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HudWidgetQuadFade) == 0x4);
struct Object_4 {
    u8 unknown_0[0x14];
    Ref<GuiWidget> guiWidget_14;
    Ref<GuiWidget> guiWidget_18;
    Ref<GuiWidget> guiWidget_1C;
    Ref<GuiWidget> guiWidget_20;
};
static_assert(sizeof(Object_4) == 0x24);
struct HudPlaneScreen {
    u8 vtable[348];
    EffectReference field_15C;
    u8 field_160;
    u8 unknown_161[0x3];
    float field_164;
    Ref<EntityPose> entityPose_168;
    HudWidgetQuadFade field_16C;
    u8 unknown_170[0x20];
    u8 field_190;
    u8 unknown_191[0x3];
};
static_assert(sizeof(HudPlaneScreen) == 0x194);
struct Object_5 {
    float field_0;
    u8 unknown_4[0x3];
    u8 field_7;
};
static_assert(sizeof(Object_5) == 0x8);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Camera {
    float vtable;
    float references;
    float bounds;
};
static_assert(sizeof(Camera) == 0xC);
struct Object_8 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct GameTuning {
    u8 unknown_0[0x61F];
    u8 field_61F;
    u8 unknown_620[0x18B4];
    Ref<CameraMover> cameraMover_1ED4;
};
static_assert(sizeof(GameTuning) == 0x1ED8);
struct Object_11 {
    u8 unknown_0[0x6C];
    Ref<Object_12> field_6C;
    u8 unknown_70[0x5C];
    Ref<Object_22> field_CC;
};
static_assert(sizeof(Object_11) == 0xD0);
struct Object_12 {
    u8 unknown_0[0xB8];
    Ref<Object_13> field_B8;
    u8 unknown_BC[0x40];
    s32 field_FC;
};
static_assert(sizeof(Object_12) == 0x100);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x20];
    float field_20;
    float field_24;
    float field_28;
    u8 unknown_2C[0x4];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_14) == 0x3C);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct EntityPose {
    u8 unknown_0[0x54];
    Ref<Recon> recon_54;
    u8 unknown_58[0x5];
    u8 field_5D;
    u8 unknown_5E[0x66];
    s32 field_C4;
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_14 world;
    u8 unknown_108[0x394];
    float field_49C;
    u8 unknown_4A0[0x98];
    Ref<Object_17> field_538;
    u8 unknown_53C[0x1F0];
    Object_16 field_72C;
    u8 unknown_730[0x240];
    s32 field_970;
    u8 unknown_974[0x7C];
    float field_9F0;
    u8 unknown_9F4[0x1F4];
    Vec3 field_BE8;
    u8 unknown_BF4[0x3C];
    s32 field_C30;
    u8 unknown_C34[0x30];
    float field_C64;
    float field_C68;
    u8 unknown_C6C[0x218];
    float field_E84;
};
static_assert(sizeof(EntityPose) == 0xE88);
struct Object_17 {
    u8 unknown_0[0x188];
    float field_188;
    u8 unknown_18C[0x474];
    float field_600;
};
static_assert(sizeof(Object_17) == 0x604);
struct Object_18 {
    u8 unknown_0[0x194];
    float field_194;
    float field_198;
    float field_19C;
    float field_1A0;
    float field_1A4;
    s32 field_1A8;
    float field_1AC;
    float field_1B0;
    s32 field_1B4;
    float field_1B8;
    float field_1BC;
    u8 unknown_1C0[0x4E0];
    float field_6A0;
};
static_assert(sizeof(Object_18) == 0x6A4);
struct GuiWidget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiWidget) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4C];
    Ref<EntityPose> entityPose_4C;
};
static_assert(sizeof(Object_22) == 0x50);
struct Object_23 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_23) == 0xC);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_25 {
    u8 unknown_0[0x178];
    s32 field_178;
};
static_assert(sizeof(Object_25) == 0x17C);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct PointEffect {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct CameraMover {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CameraMover) == 0x4);
struct Recon {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Recon) == 0x4);
#pragma pack(pop)
}
