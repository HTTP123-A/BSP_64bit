#pragma once
#include "../auto/auto_support.h"

namespace game::h5a9770 {
#pragma pack(push, 1)
struct Object_2;
struct HudMapScreen;
struct Matrix;
struct Object_4;
struct Object_5;
struct Object_6;
struct GeneratedModel;
struct Object_8;
struct MeshObject;
struct Material;

struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_5>> field_4;
    Ref<Object_6> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_2) == 0x10);
struct HudMapScreen {
    u8 unknown_0[0xC];
    s32 scene;
    u8 unknown_10[0x4CC];
    Object_2 field_4DC;
    u32 field_4EC;
};
static_assert(sizeof(HudMapScreen) == 0x4F0);
struct Matrix {
    float row;
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_4 {
    float field_0;
    Matrix field_4;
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
    float field_40;
    u32 field_44;
    float field_48;
    float field_4C;
    Matrix field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    float field_78;
    float field_7C;
    float field_80;
    float field_84;
    float field_88;
    float field_8C;
    Matrix field_90;
    float field_94;
    float field_98;
    float field_9C;
    float field_A0;
    float field_A4;
    float field_A8;
    float field_AC;
    float field_B0;
    float field_B4;
    float field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    Matrix field_D0;
};
static_assert(sizeof(Object_4) == 0xD4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct Object_8 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_8) == 0x24);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
#pragma pack(pop)
}
