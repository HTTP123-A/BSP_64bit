#pragma once
#include "../auto/auto_support.h"

namespace game::h93d2d0 {
#pragma pack(push, 1)
struct MapScene;
struct GeneratedModel;
struct Object_4;
struct Object_5;
struct Effect;
struct Object_7;
struct Material;
struct Object_9;
struct Object_10;
struct MeshObject;
struct SizedStoragePool;
struct Object_13;

struct MapScene {
    u8 unknown_0[0x14];
    u32 field_14;
    u32 field_18;
};
static_assert(sizeof(MapScene) == 0x1C);
struct GeneratedModel {
    Ref<Object_4> vtable;
    u8 unknown_4[0x30];
    Ref<GeneratedModel> firstChild;
    u8 unknown_38[0x4];
    Ref<GeneratedModel> nextSibling;
};
static_assert(sizeof(GeneratedModel) == 0x40);
struct Object_4 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_5 {
    u8 unknown_0[0x711C];
    float field_711C;
    u8 unknown_7120[0x4];
    float field_7124;
    float field_7128;
    u8 unknown_712C[0x4];
    float field_7130;
};
static_assert(sizeof(Object_5) == 0x7134);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
struct Object_7 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
};
static_assert(sizeof(Object_7) == 0x24);
struct Material {
    u8 unknown_0[0x7C];
    Ref<Effect> shader;
};
static_assert(sizeof(Material) == 0x80);
struct Object_9 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
#pragma pack(pop)
}
