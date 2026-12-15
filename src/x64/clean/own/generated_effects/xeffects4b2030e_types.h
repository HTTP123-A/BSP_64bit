// xeffects4b2030e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects4b2030e {
#pragma pack(push, 1)
struct WreckClass;
struct Matrix;
struct EntityPose;
struct Vector3f;
struct Object_5;
struct ClassEntity37;
struct World;
struct Wreck;
struct PointEffect;
struct Landscape;
struct Object_11;
struct Object_13;
struct LuaReader;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_20;
struct WreckClassRegistry;
struct Object_21;
struct LuaObject;
struct NamedClassBase;
struct Object_26;
struct Object_25;
struct Object_27;
struct Object_28;
struct Object_29;
struct CloudLightColours;
struct LiveEffectManager;
struct ScenePropertyBag;

struct WreckClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WreckClass) == 0x4);
struct Matrix {
    u8 unknown_0[0x10];
    float up;
    float field_14;
    float field_18;
};
static_assert(sizeof(Matrix) == 0x1C);
struct EntityPose {
    u8 unknown_0[0x30];
    Ref<World> world_30;
    u8 unknown_34[0x8];
    Ref<EntityPose> parent;
    u8 unknown_40[0x34];
    u32 local;
    u8 unknown_78[0x50];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
    u8 unknown_D0[0x2C];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x4];
    u8 clearedOnRefresh;
    u8 unknown_10D[0x3];
    Matrix field_110;
};
static_assert(sizeof(EntityPose) == 0x12C);
struct Vector3f {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Vector3f) == 0x4);
struct Object_5 {
    u8 unknown_0[0x30];
    float field_30;
    float field_34;
    float field_38;
};
static_assert(sizeof(Object_5) == 0x3C);
struct ClassEntity37 {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x98];
    s32 field_C0;
    s32 field_C4;
    u8 unknown_C8[0xC0];
    Ref<WreckClass> wreckClass_188;
    s32 field_18C;
    s32 field_190;
};
static_assert(sizeof(ClassEntity37) == 0x194);
struct World {
    u8 unknown_0[0x4];
};
static_assert(sizeof(World) == 0x4);
struct Wreck {
    u32 table;
    u8 unknown_4[0xC];
    s32 field_10;
    u8 unknown_14[0x10];
    s32 field_24;
    u8 unknown_28[0x14];
    Ref<Landscape> landscape_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
    u8 unknown_90[0x14];
    s32 field_A4;
    float field_A8;
    s32 field_AC;
    u8 unknown_B0[0x10];
    Ref<Object_14> field_C0;
    u8 unknown_C4[0xB4];
    Ref<Object_17> field_178;
    u8 unknown_17C[0xC];
    Ref<Object_15> field_188;
    Ref<PointEffect> pointEffect_18C;
    Ref<PointEffect> pointEffect_190;
    float field_194;
    float field_198;
};
static_assert(sizeof(Wreck) == 0x19C);
struct PointEffect {
    float field_0;
    u32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Landscape {
    u8 unknown_0[0xA8];
    float spatialShapes;
};
static_assert(sizeof(Landscape) == 0xAC);
struct Object_11 {
    u32 table;
    Ref<Object_13> field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_13 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct LuaReader {
    u8 unknown_0[0x14];
    Object_13 field_14;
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
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    Object_13 field_54;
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
    float field_90;
};
static_assert(sizeof(LuaReader) == 0x94);
struct Object_14 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<ScenePropertyBag> scenePropertyBag_8;
};
static_assert(sizeof(Object_14) == 0xC);
struct Object_15 {
    u8 unknown_0[0x2C];
    float field_2C;
    float field_30;
    Ref<Object_13> field_34;
    Ref<Object_13> field_38;
    u8 unknown_3C[0x4];
    float field_40;
    u8 unknown_44[0x4];
    float field_48;
    u8 unknown_4C[0x4];
    float field_50;
};
static_assert(sizeof(Object_15) == 0x54);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4];
    float field_C;
};
static_assert(sizeof(Object_16) == 0x10);
struct Object_17 {
    u8 unknown_0[0x160];
    Ref<Object_18> field_160;
};
static_assert(sizeof(Object_17) == 0x164);
struct Object_18 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_18) == 0x10);
struct Object_20 {
    u8 unknown_0[0x4];
    Ref<Object_21> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_20) == 0xC);
struct WreckClassRegistry {
    s32 field_0;
    Object_20 field_4;
};
static_assert(sizeof(WreckClassRegistry) == 0x10);
struct Object_21 {
    Ref<Object_21> field_0;
    Ref<Object_21> field_4;
    Ref<Object_21> field_8;
    u8 unknown_C[0xD];
    u8 field_19;
    u8 unknown_1A[0x2];
};
static_assert(sizeof(Object_21) == 0x1C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct NamedClassBase {
    u32 table;
    String field_4;
    u8 unknown_C[0x1C];
    u8 field_28;
    u8 unknown_29[0xB];
    s32 field_34;
    s32 field_38;
};
static_assert(sizeof(NamedClassBase) == 0x3C);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<Object_28> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_26) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    Object_26 field_4;
};
static_assert(sizeof(Object_25) == 0x10);
struct Object_27 {
    Ref<Object_26> field_0;
    Ref<Object_28> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_28 {
    Ref<Object_28> field_0;
    Ref<Object_28> field_4;
    Ref<Object_28> field_8;
    u8 unknown_C[0x8];
    Ref<Object_29> field_14;
};
static_assert(sizeof(Object_28) == 0x18);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct CloudLightColours {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(CloudLightColours) == 0x30);
struct LiveEffectManager {
    s32 field_0;
};
static_assert(sizeof(LiveEffectManager) == 0x4);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ScenePropertyBag) == 0x4);
#pragma pack(pop)
}
