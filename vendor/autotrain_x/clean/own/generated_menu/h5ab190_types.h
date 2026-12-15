#pragma once
#include "../auto/auto_support.h"

namespace game::h5ab190 {
#pragma pack(push, 1)
struct Simple3dScene;
struct Object_3;
struct Length_error_std;
struct Object_5;
struct Object_6;
struct HudMapScreen;
struct Object_8;
struct Object_9;
struct Object_10;
struct DirectionalLight;
struct Object_12;
struct GuiManager;
struct Object_14;
struct Object_15;
struct Matrix;
struct Object_18;
struct Object_16;
struct EntityPose;
struct Object_20;
struct Node;
struct Object_22;
struct Object_23;
struct GeneratedModel;
struct Object_25;
struct MeshObject;
struct Object_27;
struct Material;
struct Object_29;

struct Simple3dScene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Simple3dScene) == 0x4);
struct Object_3 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Length_error_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Length_error_std) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_6) == 0x10);
struct HudMapScreen {
    u8 unknown_0[0x8];
    Simple3dScene field_8;
    s32 scene;
    u8 unknown_10[0x8];
    Ref<DirectionalLight> directionalLight_18;
    float field_1C;
    u8 unknown_20[0xC];
    s32 field_2C;
    float field_30;
    float field_34;
    u8 unknown_38[0x8];
    u8 field_40;
    u8 field_41;
    u8 unknown_42[0x42];
    float field_84;
    u8 field_88;
    u8 unknown_89[0x3];
    s32 field_8C;
    s32 field_90;
    u8 unknown_94[0x60];
    s32 field_F4;
    s32 field_F8;
    u8 unknown_FC[0x2C];
    s32 field_128;
    float field_12C;
    u8 unknown_130[0x1C];
    s32 field_14C;
    s32 field_150;
    s32 field_154;
    s32 field_158;
    s32 field_15C;
    s32 field_160;
    s32 field_164;
    s32 field_168;
    u8 unknown_16C[0x4];
    s32 field_170;
    s32 field_174;
    s32 field_178;
    s32 field_17C;
    u8 unknown_180[0x4];
    s32 field_184;
    s32 field_188;
    s32 field_18C;
    u8 unknown_190[0x4C];
    s32 field_1DC;
    u8 unknown_1E0[0x20];
    s32 field_200;
    u8 unknown_204[0x40];
    s32 field_244;
    s32 field_248;
    u8 unknown_24C[0x68];
    Object_3 field_2B4;
    u8 unknown_2BC[0x14];
    s32 field_2D0;
    u8 unknown_2D4[0x4];
    s32 field_2D8;
    u8 unknown_2DC[0x1C];
    s32 field_2F8;
    s32 field_2FC;
    s32 field_300;
    u8 unknown_304[0x134];
    s32 field_438;
    s32 field_43C;
    s32 field_440;
    s32 field_444;
    s32 field_448;
    s32 field_44C;
    s32 field_450;
    s32 field_454;
    s32 field_458;
    s32 field_45C;
    s32 field_460;
    s32 field_464;
    s32 field_468;
    s32 field_46C;
    s32 field_470;
    s32 field_474;
    s32 field_478;
    s32 field_47C;
    s32 field_480;
    s32 field_484;
    s32 field_488;
    s32 field_48C;
    s32 icons;
    s32 field_494;
    Length_error_std field_498;
    Ref<Object_22> field_49C;
    u8 unknown_4A0[0x4];
    s32 field_4A4;
    s32 field_4A8;
    s32 field_4AC;
    u8 unknown_4B0[0x50];
    Object_5 field_500;
    Object_6 field_510;
    u8 unknown_520[0x2C];
    float field_54C;
    float field_550;
    float field_554;
    float field_558;
    float field_55C;
    float field_560;
    float field_564;
    float field_568;
    u8 unknown_56C[0x34];
    s32 field_5A0;
    s32 field_5A4;
    s32 field_5A8;
    float field_5AC;
    float field_5B0;
    float field_5B4;
    u8 unknown_5B8[0x4];
    float field_5BC;
    u8 unknown_5C0[0x10];
    float field_5D0;
    float field_5D4;
    u8 unknown_5D8[0x4];
    float field_5DC;
    u8 unknown_5E0[0x8];
    float field_5E8;
    float field_5EC;
    u8 unknown_5F0[0xC];
    s32 field_5FC;
};
static_assert(sizeof(HudMapScreen) == 0x600);
struct Object_8 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    String field_10;
    u32 field_18;
};
static_assert(sizeof(Object_8) == 0x1C);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_9) == 0x10);
struct Object_10 {
    u8 unknown_0[0x19CC];
    Ref<Object_14> field_19CC;
    u8 unknown_19D0[0x574C];
    float field_711C;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(Object_10) == 0x7134);
struct DirectionalLight {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DirectionalLight) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct GuiManager {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GuiManager) == 0x4);
struct Object_14 {
    u8 unknown_0[0x34C];
    s32 field_34C;
};
static_assert(sizeof(Object_14) == 0x350);
struct Object_15 {
    u8 unknown_0[0x4];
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
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_20 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct Node {
    u32 table;
    s32 users;
    Ref<Object_16> bounds;
    u8 unknown_C[0x28];
    Ref<Node> firstChild;
    u8 unknown_38[0x4];
    Ref<Node> next;
};
static_assert(sizeof(Node) == 0x40);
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
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_25 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_25) == 0x24);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_27 {
    u8 unknown_0[0x2BC];
    float field_2BC;
};
static_assert(sizeof(Object_27) == 0x2C0);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
#pragma pack(pop)
}
