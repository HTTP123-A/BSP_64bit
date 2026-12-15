#pragma once
#include "../auto/auto_support.h"

namespace game::h477710 {
#pragma pack(push, 1)
struct CloudEntity;
struct CloudParticleArray;
struct Object_3;
struct Object_5;
struct CloudInstance;
struct Object_7;
struct Object_8;
struct ScenePropertyBag;
struct Object_10;
struct CloudManager;
struct Object_12;
struct Object_13;
struct Object_14;
struct GeneratedModel;
struct RenderableBounds;
struct Object_17;
struct Material;
struct Object_19;
struct Object_21;
struct Object_20;
struct Object_22;
struct LogicalVertexStream;
struct Object_24;
struct Object_25;
struct Object_26;
struct Object_27;
struct Atmosphere;
struct ShadowTextureOwner;

struct CloudEntity {
    u8 unknown_0[0xC0];
    Ref<Object_7> field_C0;
    u8 unknown_C4[0xB4];
    Ref<Object_13> field_178;
    u8 unknown_17C[0xC];
    Ref<Object_5> field_188;
    float field_18C;
    float field_190;
    float field_194;
    float field_198;
    float field_19C;
    float field_1A0;
    Ref<CloudInstance> cloudInstance_1A4;
    u8 field_1A8;
    u8 unknown_1A9[0x3];
};
static_assert(sizeof(CloudEntity) == 0x1AC);
struct CloudParticleArray {
    Ref<Object_20> data;
    s32 size;
    s32 capacity;
    u32 field_C;
    float field_10;
    u32 field_14;
    float field_18;
};
static_assert(sizeof(CloudParticleArray) == 0x1C);
struct Object_3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    String field_14;
    String field_1C;
    String field_24;
    String field_2C;
    String field_34;
    String field_3C;
    u8 unknown_44[0xC];
    float field_50;
    u8 unknown_54[0x10];
    float field_64;
    float field_68;
    float field_6C;
};
static_assert(sizeof(Object_3) == 0x70);
struct Object_5 {
    u8 unknown_0[0x34];
    Ref<CloudInstance> cloudInstance_34;
};
static_assert(sizeof(Object_5) == 0x38);
struct CloudInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudInstance) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Object_8 {
    u8 unknown_0[0xC];
    Ref<ScenePropertyBag> scenePropertyBag_C;
};
static_assert(sizeof(Object_8) == 0x10);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct CloudManager {
    u8 unknown_0[0x98];
    u8 field_98;
    u8 unknown_99[0x3];
};
static_assert(sizeof(CloudManager) == 0x9C);
struct Object_12 {
    u8 unknown_0[0x19E8];
    Ref<Atmosphere> atmosphere_19E8;
};
static_assert(sizeof(Object_12) == 0x19EC);
struct Object_13 {
    u8 unknown_0[0x160];
    Ref<Object_14> field_160;
};
static_assert(sizeof(Object_13) == 0x164);
struct Object_14 {
    u8 unknown_0[0xC];
    Ref<GeneratedModel> generatedModel_C;
};
static_assert(sizeof(Object_14) == 0x10);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct RenderableBounds {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RenderableBounds) == 0x4);
struct Object_17 {
    u8 unknown_0[0x20];
    Ref<Material> material_20;
    u8 unknown_24[0x18];
    Ref<LogicalVertexStream> logicalVertexStream_3C;
};
static_assert(sizeof(Object_17) == 0x40);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_19 {
    u8 field_0;
    u8 field_1;
    u8 field_2;
    u8 field_3;
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_21 {
    float field_0;
    s32 field_4;
    u8 unknown_8[0x18];
    u32 field_20;
};
static_assert(sizeof(Object_21) == 0x24);
struct Object_20 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    Object_21 field_18;
};
static_assert(sizeof(Object_20) == 0x3C);
struct Object_22 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    s32 field_1C;
};
static_assert(sizeof(Object_22) == 0x20);
struct LogicalVertexStream {
    u8 unknown_0[0x8];
    s32 mapped;
    s32 field_C;
    u8 unknown_10[0x24];
    s32 field_34;
    Ref<Object_24> field_38;
    Ref<Object_25> field_3C;
    Ref<Object_26> field_40;
    Ref<Object_27> field_44;
};
static_assert(sizeof(LogicalVertexStream) == 0x48);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_25) == 0x4);
struct Object_26 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_26) == 0x4);
struct Object_27 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_27) == 0x4);
struct Atmosphere {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Atmosphere) == 0x4);
struct ShadowTextureOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureOwner) == 0x4);
#pragma pack(pop)
}
