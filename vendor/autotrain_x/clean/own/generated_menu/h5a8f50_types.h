#pragma once
#include "../auto/auto_support.h"

namespace game::h5a8f50 {
#pragma pack(push, 1)
struct Object_2;
struct HudMapScreen;
struct Matrix;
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
    u8 unknown_10[0x4B8];
    Object_2 field_4C8;
    u32 field_4D8;
};
static_assert(sizeof(HudMapScreen) == 0x4DC);
struct Matrix {
    float rows[4][4];
};
static_assert(sizeof(Matrix) == 0x40);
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
