// xscene721ed0_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene721ed0 {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_5;
struct WeaponDirectorStateMessage;
struct Object_6;
struct Object_7;
struct GeomMesh;
struct Vector3f;
struct Object_10;
struct DebugDraw;
struct Transform;
struct Object_13;
struct Object_14;
struct Object_15;
struct Bad_alloc_std;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct GeomMeshElement;
struct Object_22;
struct Object_23;
struct Object_24;
struct Gun;
struct BitCursor;
struct SessionMessage104;
struct SessionMessage105;
struct HitRecord;
struct GunShotDecision;
struct SessionMessage;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_2) == 0x8);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_5) == 0x10);
struct WeaponDirectorStateMessage {
    s32 field_0;
    Ref<Transform> transform_4;
    Ref<GeomMesh> geomMesh_8;
    Object_5 field_C;
};
static_assert(sizeof(WeaponDirectorStateMessage) == 0x1C);
struct Object_6 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_7) == 0x8);
struct GeomMesh {
    u8 unknown_0[0x1C];
    Ref<float> positions;
    u8 unknown_20[0xC];
    Ref<Object_10> triangles;
    Ref<Object_10> field_30;
};
static_assert(sizeof(GeomMesh) == 0x34);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Object_10 {
    u16 field_0;
    u16 field_2;
    u16 field_4;
    u32 field_6;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_10) == 0xC);
struct DebugDraw {
    u8 unknown_0[0x4];
};
static_assert(sizeof(DebugDraw) == 0x4);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_13) == 0x10);
struct Object_14 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_14) == 0x8);
struct Object_15 {
    s32 field_0;
    u16 field_4;
    u8 unknown_6[0x2];
};
static_assert(sizeof(Object_15) == 0x8);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_17) == 0x2C);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x10];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_18) == 0x2C);
struct Object_19 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_19) == 0x2C);
struct Object_20 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_20) == 0x2C);
struct GeomMeshElement {
    s32 vtable;
    s32 field_4;
    s32 field_8;
    s32 shape;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 lows;
    s32 highs;
    s32 field_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    Ref<GeomMeshElement> geomMeshElement_30;
};
static_assert(sizeof(GeomMeshElement) == 0x34);
struct Object_22 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    s32 field_28;
};
static_assert(sizeof(Object_22) == 0x2C);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct Object_24 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_24) == 0x14);
struct Gun {
    s32 table;
    u8 unknown_4[0x18];
    u8 paletteModelsRemaining;
    u8 unknown_1D[0x3];
    u8 field_20;
    u8 unknown_21[0x3];
};
static_assert(sizeof(Gun) == 0x24);
struct BitCursor {
    u8 unknown_0[0x4];
};
static_assert(sizeof(BitCursor) == 0x4);
struct SessionMessage104 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage104) == 0x4);
struct SessionMessage105 {
    s32 field_0;
};
static_assert(sizeof(SessionMessage105) == 0x4);
struct HitRecord {
    u8 unknown_0[0x4];
};
static_assert(sizeof(HitRecord) == 0x4);
struct GunShotDecision {
    s32 field_0;
    HitRecord field_4;
};
static_assert(sizeof(GunShotDecision) == 0x8);
struct SessionMessage {
    s32 vtable;
};
static_assert(sizeof(SessionMessage) == 0x4);
#pragma pack(pop)
}
