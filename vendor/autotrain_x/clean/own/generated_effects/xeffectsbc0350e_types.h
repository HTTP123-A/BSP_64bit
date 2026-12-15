// xeffectsbc0350e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsbc0350e {
#pragma pack(push, 1)
struct CloudPlaneModel;
struct LightningModel;
struct Object_4;
struct LightningStorm;
struct Object_5;
struct Material;
struct Object_8;
struct Object_9;
struct Object_10;
struct Node;
struct DrawSection;
struct MeshObject;
struct WaterdropVector;
struct Object_15;
struct Object_16;
struct Waterdrops;
struct WaterdropsPool;
struct WaterdropsResource;
struct Geometry;
struct Object_21;
struct Object_22;
struct CloudSphereVector;
struct Object_24;
struct Object_25;
struct Vector3f;
struct Object_27;
struct Object_28;

struct CloudPlaneModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CloudPlaneModel) == 0x4);
struct LightningModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LightningModel) == 0x4);
struct Object_4 {
    Ref<Node> node_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct LightningStorm {
    float flashDuration;
    float maxStrikeInterval;
    u8 unknown_8[0x1C];
    Object_4 field_24;
    u8 unknown_2C[0x14];
    float field_40;
    float field_44;
    s32 field_48;
    s32 field_4C;
};
static_assert(sizeof(LightningStorm) == 0x50);
struct Object_5 {
    u8 unknown_0[0xA4];
    s32 field_A4;
};
static_assert(sizeof(Object_5) == 0xA8);
struct Material {
    u8 unknown_0[0x4];
    u32 references;
};
static_assert(sizeof(Material) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct Object_10 {
    u8 unknown_0[0x14];
    Ref<Ref<Node>> field_14;
};
static_assert(sizeof(Object_10) == 0x18);
struct Node {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Node) == 0x4);
struct DrawSection {
    u8 unknown_0[0x4];
    u32 references;
    s32 primitiveType;
    s32 threshold;
    s32 adoptedSubstreams;
    s32 actualFileTypeIds0109db58;
    s32 depth;
};
static_assert(sizeof(DrawSection) == 0x1C);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct WaterdropVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(WaterdropVector) == 0xC);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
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
    s32 field_30;
};
static_assert(sizeof(Object_16) == 0x34);
struct Waterdrops {
    s32 field_0;
};
static_assert(sizeof(Waterdrops) == 0x4);
struct WaterdropsPool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WaterdropsPool) == 0x4);
struct WaterdropsResource {
    s32 field_0;
    u8 unknown_4[0x18C];
    s32 field_190;
    u8 unknown_194[0x34];
    Ref<Object_8> field_1C8;
};
static_assert(sizeof(WaterdropsResource) == 0x1CC);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct CloudSphereVector {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(CloudSphereVector) == 0xC);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
struct Object_25 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_27 {
    float field_0;
};
static_assert(sizeof(Object_27) == 0x4);
struct Object_28 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_28) == 0x4);
#pragma pack(pop)
}
