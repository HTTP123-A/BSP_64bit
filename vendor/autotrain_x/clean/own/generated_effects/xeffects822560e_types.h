// xeffects822560e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects822560e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct Object_3;
struct Object_4;
struct UnitDamageSmoke;
struct Explosion;
struct Object_7;
struct Object_8;
struct HitRecord;
struct Matrix;
struct SubmarinePeriscopeDebris;
struct Vector3;
struct Transform;
struct SizedStoragePool;
struct SubmarineUnit;
struct PointEffect;
struct Node;
struct Object_19;
struct RainDescriptor;
struct LIBINST;
struct Object_22;
struct UnitController;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    Ref<Object_2> field_0;
    s32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct UnitDamageSmoke {
    u8 unknown_0[0x8];
    Object_1 field_8;
    u8 unknown_14[0x18];
    s32 field_2C;
};
static_assert(sizeof(UnitDamageSmoke) == 0x30);
struct Explosion {
    float field_0;
    float field_4;
    float ignoreFalloff;
};
static_assert(sizeof(Explosion) == 0xC);
struct Object_7 {
    u8 unknown_0[0x4];
    Ref<HitRecord> hitRecord_4;
    Ref<HitRecord> hitRecord_8;
    s32 field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(Object_8) == 0x1FE8);
struct HitRecord {
    s32 unit;
    u8 unknown_4[0x4];
    float place;
    float ignoreFalloff;
    float armourSelector;
    u8 unknown_14[0x14];
    float field_28;
    u8 field_2C;
    u8 unknown_2D[0x27];
    u32 field_54;
};
static_assert(sizeof(HitRecord) == 0x58);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct SubmarinePeriscopeDebris {
    Ref<Object_22> field_0;
    Ref<Transform> transform_4;
    String field_8;
    s32 field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    Matrix field_2C;
    u8 unknown_30[0x2C];
    float field_5C;
    float field_60;
    float field_64;
};
static_assert(sizeof(SubmarinePeriscopeDebris) == 0x68);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
};
static_assert(sizeof(Transform) == 0xF4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct SubmarineUnit {
    u8 unknown_0[0x1018];
    Ref<UnitController> unitController_1018;
    u8 unknown_101C[0x208];
    s32 field_1224;
    Ref<PointEffect> pointEffect_1228;
};
static_assert(sizeof(SubmarineUnit) == 0x122C);
struct PointEffect {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Node {
    s32 vtable;
    u8 unknown_4[0x30];
    Ref<Object_19> firstChild;
    u8 unknown_38[0x10];
    s32 views;
    u8 unknown_4C[0x13C];
    s32 field_188;
    u8 unknown_18C[0x8];
    u8 field_194;
    u8 field_195;
    u8 unknown_196[0x2];
    float field_198;
    float field_19C;
    float field_1A0;
    float field_1A4;
    u8 field_1A8;
    u8 unknown_1A9[0x3];
    float field_1AC;
    s32 field_1B0;
    s32 field_1B4;
};
static_assert(sizeof(Node) == 0x1B8);
struct Object_19 {
    u8 unknown_0[0x3C];
    Ref<Object_19> field_3C;
};
static_assert(sizeof(Object_19) == 0x40);
struct RainDescriptor {
    s32 dropCount0c;
    String minLength18;
    float speed20;
    float field_10;
    float field_14;
    float colour34;
    float emitter38;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    s32 field_34;
    s32 emitter;
};
static_assert(sizeof(RainDescriptor) == 0x3C);
struct LIBINST {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(LIBINST) == 0x8);
struct Object_22 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_22) == 0x4);
struct UnitController {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitController) == 0x4);
#pragma pack(pop)
}
