// xships48b120f_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships48b120f {
#pragma pack(push, 1)
struct Object_2;
struct LandingTroop;
struct Object_3;
struct Matrix;
struct SceneNode;
struct Object_6;
struct Object_7;
struct Object_9;
struct Soldier;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_13;
struct PointEffect;
struct Landscape;
struct CameraPath;
struct Object_20;
struct Object_21;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct LandingTroop {
    u8 speed[4];
    u8 unknown_4[0x20];
    float field_24;
    u8 unknown_28[0x8];
    s32 field_30;
    s32 field_34;
    s32 field_38;
    float field_3C;
    u8 unknown_40[0x14];
    Ref<Landscape> landscape_54;
    u8 unknown_58[0x64];
    s32 field_BC;
    u8 unknown_C0[0x14];
    s32 field_D4;
    u8 unknown_D8[0x4];
    s32 field_DC;
    Ref<Object_21> field_E0;
};
static_assert(sizeof(LandingTroop) == 0xE4);
struct Object_3 {
    Ref<Object_2> field_0;
    Ref<Object_7> field_4;
    Ref<Object_2> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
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
    float field_40;
    float field_44;
    float field_48;
    u32 field_4C;
    u8 unknown_50[0x4];
    u32 field_54;
    u8 unknown_58[0x4];
    u32 field_5C;
};
static_assert(sizeof(Matrix) == 0x60);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Object_6 {
    Ref<Object_2> field_0;
    Ref<Object_7> field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<Object_7> field_0;
    u8 unknown_4[0x4];
    Ref<Object_13> field_8;
    Ref<Soldier> soldier_C;
    u8 unknown_10[0x4];
    float field_14;
    Ref<CameraPath> cameraPath_18;
    u8 unknown_1C[0x18];
    s32 field_34;
    float field_38;
    u8 unknown_3C[0x4];
    float field_40;
    float field_44;
};
static_assert(sizeof(Object_7) == 0x48);
struct Object_9 {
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
static_assert(sizeof(Object_9) == 0x40);
struct Soldier {
    u8 unknown_0[0x48];
    Ref<SceneNode> sceneNode_48;
    u8 unknown_4C[0x28];
    Object_9 field_74;
    u8 unknown_B4[0x14];
    u8 field_C8;
    u8 unknown_C9[0x43];
    u8 field_10C;
    u8 unknown_10D[0x6B];
    Ref<Object_10> model;
    u8 unknown_17C[0x4];
    Ref<PointEffect> pointEffect_180;
    u8 field_184;
    u8 unknown_185[0x3];
};
static_assert(sizeof(Soldier) == 0x188);
struct Object_10 {
    u8 unknown_0[0x160];
    Ref<Object_11> field_160;
};
static_assert(sizeof(Object_10) == 0x164);
struct Object_11 {
    u8 unknown_0[0xC];
    Ref<SceneNode> sceneNode_C;
};
static_assert(sizeof(Object_11) == 0x10);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_13 {
    u8 unknown_0[0x18];
    float field_18;
    u8 unknown_1C[0xC];
    s32 field_28;
    u8 unknown_2C[0xC];
    u8 field_38;
    u8 field_39;
    u8 unknown_3A[0x2];
    Object_14 field_3C;
    u8 unknown_48[0x4];
    Object_12 field_4C;
    u8 unknown_58[0x4];
    Object_15 field_5C;
    u8 unknown_68[0x4];
    Object_16 field_6C;
};
static_assert(sizeof(Object_13) == 0x74);
struct PointEffect {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Landscape {
    u8 unknown_0[0xA8];
    float spatialShapes;
};
static_assert(sizeof(Landscape) == 0xAC);
struct CameraPath {
    u8 unknown_0[0x1C];
    float field_1C;
};
static_assert(sizeof(CameraPath) == 0x20);
struct Object_20 {
    u8 unknown_0[0x2C];
    s32 field_2C;
    float field_30;
};
static_assert(sizeof(Object_20) == 0x34);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
#pragma pack(pop)
}
