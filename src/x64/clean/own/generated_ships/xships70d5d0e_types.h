// xships70d5d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships70d5d0e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct ShipGroup;
struct Object_4;
struct Object_5;
struct UnitPartCollisionShape;
struct Transform;
struct UnitPartInstance;
struct EntityPose;
struct SpatialIndex;
struct Object_11;
struct Object_12;
struct GeomMesh;

struct Object_2 {
    Ref<Object_5> field_0;
    u8 unknown_4[0x30];
    u32 field_34;
};
static_assert(sizeof(Object_2) == 0x38);
struct Object_3 {
    float field_0;
    u8 unknown_4[0x30];
    float field_34;
    u8 unknown_38[0x30];
    float field_68;
    u8 unknown_6C[0x64];
    u32 field_D0;
};
static_assert(sizeof(Object_3) == 0xD4);
struct ShipGroup {
    u8 unknown_0[0x18];
    Object_2 field_18;
    u8 unknown_50[0xC];
    u8 items_5C[4];
    u8 unknown_60[0x498];
    s32 field_4F8;
    u8 unknown_4FC[0x4];
    s32 field_500;
};
static_assert(sizeof(ShipGroup) == 0x504);
struct Object_4 {
    float field_0;
    u8 unknown_4[0x30];
    u32 field_34;
};
static_assert(sizeof(Object_4) == 0x38);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct UnitPartCollisionShape {
    u8 unknown_0[0x20];
    Ref<Transform> body;
    Ref<GeomMesh> owner;
};
static_assert(sizeof(UnitPartCollisionShape) == 0x28);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct UnitPartInstance {
    u8 unknown_0[0x164];
    Ref<EntityPose> entityPose_164;
    u8 unknown_168[0x1C];
    u8 field_184;
    u8 unknown_185[0x3];
};
static_assert(sizeof(UnitPartInstance) == 0x188);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x3];
    u32 world;
};
static_assert(sizeof(EntityPose) == 0xD0);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct Object_11 {
    s32 field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_11) == 0x28);
struct Object_12 {
    u8 unknown_0[0x4];
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_12) == 0x28);
struct GeomMesh {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GeomMesh) == 0x4);
#pragma pack(pop)
}
