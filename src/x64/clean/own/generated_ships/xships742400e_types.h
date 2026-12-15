// xships742400e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships742400e {
#pragma pack(push, 1)
struct LandConvoy;
struct Matrix;
struct Entity;
struct CameraPath;
struct Landscape;
struct EntityPose;
struct Object_7;
struct SceneNode;
struct Bad_alloc_std;
struct Exception_std;
struct Object_11;
struct SaveReader;
struct LandFort;
struct Object_14;

struct LandConvoy {
    u8 unknown_0[0x344];
    Ref<CameraPath> cameraPath_344;
    u8 unknown_348[0xC];
    s32 field_354;
    s32 field_358;
    float field_35C;
    float field_360;
    u8 unknown_364[0x34];
    Ref<Ref<Entity>> field_398;
    u8 unknown_39C[0x8];
    Ref<Landscape> landscape_3A4;
    u8 unknown_3A8[0x1];
    u8 field_3A9;
    u8 unknown_3AA[0x2];
    float field_3AC;
    u8 unknown_3B0[0x18];
    u8 field_3C8;
    u8 unknown_3C9[0x3];
};
static_assert(sizeof(LandConvoy) == 0x3CC);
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
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    u32 field_60;
    u8 unknown_64[0x8];
    u32 field_6C;
};
static_assert(sizeof(Matrix) == 0x70);
struct Entity {
    u8 unknown_0[0x48];
    Ref<SceneNode> firstChild;
    u8 unknown_4C[0x28];
    u32 local;
    u8 unknown_78[0x50];
    u8 worldIsFresh;
    u8 unknown_C9[0x43];
    u8 inverseIsFresh;
    u8 unknown_10D[0x397];
    Ref<Object_14> field_4A4;
};
static_assert(sizeof(Entity) == 0x4A8);
struct CameraPath {
    u8 unknown_0[0x28];
    float field_28;
};
static_assert(sizeof(CameraPath) == 0x2C);
struct Landscape {
    u8 unknown_0[0x3C];
    Ref<EntityPose> entityPose_3C;
    u8 unknown_40[0x34];
    Matrix field_74;
};
static_assert(sizeof(Landscape) == 0xE4);
struct EntityPose {
    u8 unknown_0[0xCC];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct Object_7 {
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
static_assert(sizeof(Object_7) == 0x40);
struct SceneNode {
    u8 unknown_0[0x44];
    Ref<SceneNode> sceneNode_44;
};
static_assert(sizeof(SceneNode) == 0x48);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_11 {
    u8 unknown_0[0x48];
    u32 field_48;
};
static_assert(sizeof(Object_11) == 0x4C);
struct SaveReader {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SaveReader) == 0x4);
struct LandFort {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LandFort) == 0x4);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
#pragma pack(pop)
}
