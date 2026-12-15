// xrender4d2660e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrender4d2660e {
#pragma pack(push, 1)
struct RenderAliasList;
struct Object_2;
struct Object_3;
struct SceneRecord;
struct Color;
struct Object_8;
struct Object_5;
struct Object_9;
struct SceneProperty;
struct Object_12;
struct Object_13;
struct Object_14;
struct SceneFile;
struct Object_15;
struct SizedStoragePool;
struct Object_17;
struct Object_18;
struct LuaStateOwner;
struct Object_20;
struct LightingConfiguration;
struct Simple3dScene;
struct InterfaceView;
struct Matrix;
struct Object_24;
struct Object_26;
struct EntityPose;
struct Object_28;
struct Object_29;
struct Camera;
struct Light;
struct DirectionalShadowOwner;
struct PromptResult;
struct Object_35;
struct Game;
struct Object_36;
struct BSP;
struct FishSchoolModel;
struct Object_39;
struct Vector3f;
struct Transform;
struct Object_42;
struct Geometry;
struct Object_45;
struct Object_44;
struct Object_46;
struct Object_47;
struct Object_48;
struct Object_49;
struct Object_50;
struct Object_51;
struct Object_52;
struct FlagModel;
struct Object_54;
struct Object_55;
struct Environment;
struct Object_57;
struct SoundSystem;
struct SoundSampleCache;
struct FoliageSystem;
struct Object_61;
struct SceneRenderer;
struct WorldParameterTable;
struct VFS;

struct RenderAliasList {
    u8 unknown_0[0x4];
    Ref<Object_2> field_4;
};
static_assert(sizeof(RenderAliasList) == 0x8);
struct Object_2 {
    u8 unknown_0[0x4];
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Ref<Object_3>> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct SceneRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRecord) == 0x4);
struct Color {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Color) == 0x10);
struct Object_8 {
    u8 unknown_0[0x10];
    u32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_5 {
    u8 unknown_0[0xA90];
    u8 field_A90;
    u8 unknown_A91[0x107];
    String field_B98;
    String field_BA0;
    u8 unknown_BA8[0xA0];
    float field_C48;
    float field_C4C;
    float field_C50;
    String field_C54;
    float field_C5C;
    float field_C60;
    u8 unknown_C64[0x2E4];
    Color field_F48;
    Color field_F58;
    u8 unknown_F68[0x8];
    Object_8 field_F70;
    u8 unknown_F84[0x44];
    Color field_FC8;
    Color field_FD8;
    Color field_FE8;
    u8 unknown_FF8[0x4];
    float field_FFC;
    float field_1000;
    float field_1004;
    float field_1008;
    float field_100C;
    float field_1010;
    u8 unknown_1014[0x30];
    String field_1044;
    String field_104C;
    float field_1054;
};
static_assert(sizeof(Object_5) == 0x1058);
struct Object_9 {
    s32 items_0[6];
};
static_assert(sizeof(Object_9) == 0x18);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(SceneProperty) == 0x10);
struct Object_12 {
    u8 unknown_0[0x3];
    s32 field_3;
    u8 unknown_7[0x1];
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    Ref<Object_20> field_0;
    s32 field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_14) == 0x18);
struct SceneFile {
    u8 unknown_0[0x1];
    u8 items_1[7];
    u8 unknown_8[0x910];
    Object_13 field_918;
    u8 unknown_920[0x278];
    u32 field_B98;
    u8 unknown_B9C[0xC];
    u32 field_BA8;
    u8 unknown_BAC[0x18];
    u32 field_BC4;
    u8 unknown_BC8[0x4];
    u32 field_BCC;
    u8 unknown_BD0[0x4];
    u32 field_BD4;
    u8 unknown_BD8[0x4];
    u32 field_BDC;
    u8 unknown_BE0[0x4];
    u32 field_BE4;
    u8 unknown_BE8[0x174];
    Object_14 field_D5C;
};
static_assert(sizeof(SceneFile) == 0xD74);
struct Object_15 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_15) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_17 {
    u8 unknown_0[0xC18];
    Ref<Object_18> field_C18;
};
static_assert(sizeof(Object_17) == 0xC1C);
struct Object_18 {
    s32 field_0;
    float field_4;
    String field_8;
    Color field_10;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
    float field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
};
static_assert(sizeof(Object_18) == 0x60);
struct LuaStateOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaStateOwner) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
struct LightingConfiguration {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LightingConfiguration) == 0x4);
struct Simple3dScene {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Simple3dScene) == 0x4);
struct InterfaceView {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0x3];
    Simple3dScene field_8;
    u8 unknown_C[0x4];
    Ref<Camera> camera_10;
    u8 unknown_14[0x4];
    Ref<Light> light_18;
    u8 unknown_1C[0x14];
    float field_30;
    float field_34;
    u8 unknown_38[0x100];
    Ref<Object_26> field_138;
    u8 unknown_13C[0x38];
    Ref<Object_29> field_174;
    Ref<Object_28> field_178;
    float field_17C;
    float field_180;
    u8 unknown_184[0x4];
    float field_188;
    float field_18C;
    u8 unknown_190[0x3BC];
    float field_54C;
    float field_550;
};
static_assert(sizeof(InterfaceView) == 0x554);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_24 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
    Matrix field_18;
};
static_assert(sizeof(Object_24) == 0x1C);
struct Object_26 {
    u8 unknown_0[0x14];
    Ref<EntityPose> entityPose_14;
    u8 unknown_18[0x8];
    s32 field_20;
    s32 field_24;
    s32 field_28;
    u8 unknown_2C[0x4];
    float field_30;
    u8 unknown_34[0x4];
    float field_38;
};
static_assert(sizeof(Object_26) == 0x3C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    Object_26 world;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Light {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Light) == 0x4);
struct DirectionalShadowOwner {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DirectionalShadowOwner) == 0x4);
struct PromptResult {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PromptResult) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
    Ref<Object_36> field_4;
};
static_assert(sizeof(Object_35) == 0x8);
struct Game {
    u8 unknown_0[0x18C8];
    s32 localSlot;
    u8 unknown_18CC[0x120];
    s32 effects;
    Ref<Environment> sea;
    u8 unknown_19F4[0x8];
    s32 camera;
    u8 unknown_1A00[0x7F0];
    s32 frameSeconds;
    u8 unknown_21F4[0x4F78];
    Object_35 field_716C;
};
static_assert(sizeof(Game) == 0x7174);
struct Object_36 {
    Ref<Object_36> field_0;
    u8 unknown_4[0x4];
    Ref<Object_57> field_8;
};
static_assert(sizeof(Object_36) == 0xC);
struct BSP {
    u8 unknown_0[0x32C];
    u16 field_32C;
    u8 unknown_32E[0x2];
};
static_assert(sizeof(BSP) == 0x330);
struct FishSchoolModel {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x24];
    float field_2C;
    u8 unknown_30[0x4];
    float field_34;
    u8 unknown_38[0x2C];
    Ref<Object_44> field_64;
    u8 unknown_68[0x44];
    float field_AC;
    u8 unknown_B0[0xD4];
    Ref<FishSchoolModel> fishSchoolModel_184;
};
static_assert(sizeof(FishSchoolModel) == 0x188);
struct Object_39 {
    u8 unknown_0[0x8];
    Ref<Transform> transform_8;
};
static_assert(sizeof(Object_39) == 0xC);
struct Vector3f {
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
};
static_assert(sizeof(Vector3f) == 0x3C);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xB3];
    float field_110;
    float field_114;
    float field_118;
    u8 unknown_11C[0x7C];
    s32 field_198;
};
static_assert(sizeof(Transform) == 0x19C);
struct Object_42 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x20];
    s32 field_34;
    Ref<Object_47> field_38;
    Ref<Object_48> field_3C;
    Ref<Object_49> field_40;
    Ref<Object_50> field_44;
};
static_assert(sizeof(Object_42) == 0x48);
struct Geometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Geometry) == 0x4);
struct Object_45 {
    float field_0;
    u8 unknown_4[0x24];
    u32 field_28;
};
static_assert(sizeof(Object_45) == 0x2C);
struct Object_44 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0xC];
    float field_18;
    float field_1C;
    Object_45 field_20;
};
static_assert(sizeof(Object_44) == 0x4C);
struct Object_46 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_46) == 0x4);
struct Object_47 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_47) == 0x4);
struct Object_48 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_48) == 0x4);
struct Object_49 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_49) == 0x4);
struct Object_50 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_50) == 0x4);
struct Object_51 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_51) == 0x4);
struct Object_52 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_52) == 0x4);
struct FlagModel {
    u8 unknown_0[0x30];
    Ref<Object_54> field_30;
    Ref<Object_55> field_34;
    u8 unknown_38[0x10];
    s32 field_48;
};
static_assert(sizeof(FlagModel) == 0x4C);
struct Object_54 {
    u8 unknown_0[0x48];
    s32 field_48;
};
static_assert(sizeof(Object_54) == 0x4C);
struct Object_55 {
    u8 unknown_0[0x3C];
    Ref<Object_55> field_3C;
};
static_assert(sizeof(Object_55) == 0x40);
struct Environment {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Environment) == 0x4);
struct Object_57 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_57) == 0x4);
struct SoundSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSystem) == 0x4);
struct SoundSampleCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SoundSampleCache) == 0x4);
struct FoliageSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageSystem) == 0x4);
struct Object_61 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_61) == 0x4);
struct SceneRenderer {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneRenderer) == 0x4);
struct WorldParameterTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WorldParameterTable) == 0x4);
struct VFS {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VFS) == 0x4);
#pragma pack(pop)
}
