#pragma once
#include "../auto/auto_support.h"

namespace game::scene_instance_geometry_create_generated_model {
#pragma pack(push, 1)
struct InstanceGeometry;
struct InstanceGenerator;
struct Object_3;
struct Object_4;
struct GeneratedModel;
struct MeshObject;
struct Geometry;
struct Object_8;
struct Object_9;
struct Material;
struct Object_11;
struct DrawSection;

struct InstanceGeometry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InstanceGeometry) == 0x4);
struct InstanceGenerator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(InstanceGenerator) == 0x4);
struct Object_3 {
    u8 unknown_0[0x60];
    s32 field_60;
};
static_assert(sizeof(Object_3) == 0x64);
struct Object_4 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    u8 unknown_24[0x18];
    Ref<Object_9> field_3C;
};
static_assert(sizeof(Object_4) == 0x40);
struct GeneratedModel {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeneratedModel) == 0x4);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Geometry {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Geometry) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x4C];
    s32 field_54;
};
static_assert(sizeof(Object_9) == 0x58);
struct Material {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Material) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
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
#pragma pack(pop)
}
