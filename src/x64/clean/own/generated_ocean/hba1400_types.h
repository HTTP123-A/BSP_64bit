#pragma once
#include "../auto/auto_support.h"

namespace game::hba1400 {
#pragma pack(push, 1)
struct Device;
struct Camera;
struct Model;
struct Light;
struct DirectionalLight;
struct Geometry;
struct VertexBuffer;
struct Material;
struct FrameTargets;
struct Viewport;
struct FogOwner;
struct SceneResource;
struct WeakOwner {
    s32 vtable;
};
struct Scene;
struct LightNode {
    Ref<LightNode> next;
    Ref<LightNode> previous;
    Ref<Light> light;
};
struct LightingOwner {
    u8 unknown_0[0x1C];
    Ref<LightNode> lights;                                                // list
};
struct DrawSection {
    u8 unknown_0[0x20];
    Ref<Material> material;
};
struct FoliageGroupManager {
    u8 unknown_0[0x24];
    Ref<Model> floatingParticles;
};
struct OceanWaveField {
    s32 vtable;
    WeakOwner weakOwner;
    u8 unknown_8[0x8];
    u8 hasVertexTextures;
    u8 unknown_11[0x3];
    Ref<Scene> floatingScene;
    u8 unknown_18[0x8];
    float field_20;
    float field_24;
    u8 unknown_28[0xC];
    float field_34[4];
    u8 unknown_44[0x40];
    u8 field_84;
    u8 unknown_85[0x1B];
    s32 field_A0[4];
    float field_B0;
    float field_B4;
    float field_B8;
    s32 field_BC;
    Ref<Scene> scene;
    s32 field_C4;
    Ref<Camera> reflectionCamera;
    u8 field_CC;
    u8 unknown_CD[0x3];
    Ref<Camera> refractionCamera;
    float field_D4;
    float field_D8;
    s32 field_DC;
    s32 field_E0;
    s32 field_E4;
    s32 field_E8;
    u8 unknown_EC[0x4];
    s32 field_F0;
    s32 field_F4;
    u8 field_F8;
    u8 unknown_F9[0xB];
    float field_104[4];
    float field_114;
    float field_118;
    Ref<Model> surface;
    Ref<Model> foam;
    s32 field_124;
    u8 unknown_128[0x4];
    s32 field_12C;
    s32 field_130;
    u8 unknown_134[0x140];
    s32 field_274;
    s32 field_278;
    s32 field_27C[4];
    float field_28C[8];
    s32 field_2AC[5];
    u8 unknown_2C0[0x1D8];
    s32 field_498;
    s32 field_49C;
    Ref<Model> shadow;
    u8 unknown_4A4[0x40];
    Ref<Scene> emptyScene;
    s32 field_4E8;
    u8 unknown_4EC[0x4];
    s32 field_4F0;
    u8 unknown_4F4[0x4];
    s32 field_4F8[3];
    Ref<Model> splashes;
    u8 unknown_508[0xEC];
    s32 field_5F4[3];
    Ref<DirectionalLight> sun;
    Ref<FrameTargets> reflectionTargets;
    Ref<FrameTargets> refractionTargets;
    s32 field_60C[8];
    u8 unknown_62C[0x40];
    float shadowShot[4];                                                  // size, offset x, offset y
    s32 cameraView;                                                       // matrix
};
static_assert(offsetof(OceanWaveField, cameraView) == 0x67C && offsetof(OceanWaveField, splashes) == 0x504);
#pragma pack(pop)
}
