// xeffects904470e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects904470e {
#pragma pack(push, 1)
struct Object_1;
struct Object_2;
struct SpatialIndex;
struct HitRecord;
struct SinkingWreck;
struct Object_6;
struct Object_7;
struct Object_8;
struct Transform;
struct Object_10;
struct PointEffect;
struct Object_12;
struct Object;
struct Dyn;
struct Object_15;
struct Object_16;
struct CharacterString;
struct Logic_error_std;
struct Object_20;
struct Object_19;
struct Bad_alloc_std;
struct Object_22;
struct Object_23;
struct Object_24;
struct Object_25;
struct UnitInstance;

struct Object_1 {
    u8 unknown_0[0x4];
    Ref<HitRecord> hitRecord_4;
    Ref<HitRecord> hitRecord_8;
};
static_assert(sizeof(Object_1) == 0xC);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct SpatialIndex {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SpatialIndex) == 0x4);
struct HitRecord {
    u8 unknown_0[0x18];
    float materialKind;
    float partIndex;
    float partHits;
    float partHitCount;
    u8 unknown_28[0x4];
    u8 field_2C;
    u8 unknown_2D[0x27];
    u32 field_54;
};
static_assert(sizeof(HitRecord) == 0x58);
struct SinkingWreck {
    u8 unknown_0[0x324];
    Ref<Object_10> field_324;
    u8 unknown_328[0x8];
    Ref<Object_8> field_330;
    u32 field_334;
    u8 unknown_338[0x18];
    Ref<Transform> transform_350;
    Ref<Object> object_354;
    u8 unknown_358[0x30];
    float field_388;
    float field_38C;
    Ref<UnitInstance> unitInstance_390;
    u8 field_394;
    u8 unknown_395[0x3];
};
static_assert(sizeof(SinkingWreck) == 0x398);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_6) == 0x18);
struct Object_7 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_7) == 0x10);
struct Object_8 {
    u8 items_0[1];
};
static_assert(sizeof(Object_8) == 0x1);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0xC7];
    float field_124;
};
static_assert(sizeof(Transform) == 0x128);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct PointEffect {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object) == 0x4);
struct Dyn {
    u8 unknown_0[0x4];
    float field_4;
    u8 unknown_8[0x8];
    float field_10;
    u8 unknown_14[0x8];
    float field_1C;
    u8 unknown_20[0x8];
    float field_28;
};
static_assert(sizeof(Dyn) == 0x2C);
struct Object_15 {
    u8 unknown_0[0x3F4];
    float field_3F4;
    u8 unknown_3F8[0x288];
    u8 field_680;
    u8 unknown_681[0x3];
};
static_assert(sizeof(Object_15) == 0x684);
struct Object_16 {
    u8 unknown_0[0x30];
    u8 field_30;
    u8 unknown_31[0x1D7];
    Ref<Object_16> field_208;
};
static_assert(sizeof(Object_16) == 0x20C);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(CharacterString) == 0x1C);
struct Logic_error_std {
    s32 field_0;
};
static_assert(sizeof(Logic_error_std) == 0x4);
struct Object_20 {
    Ref<Object_19> field_0;
};
static_assert(sizeof(Object_20) == 0x4);
struct Object_19 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    Object_20 field_10;
    Ref<Object_25> field_14;
};
static_assert(sizeof(Object_19) == 0x18);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_22 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_22) == 0x14);
struct Object_23 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_23) == 0x14);
struct Object_24 {
    u8 unknown_0[0x4];
    u32 field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_19> field_10;
    Ref<Object_19> field_14;
    Ref<Object_19> field_18;
    Ref<Object_19> field_1C;
};
static_assert(sizeof(Object_24) == 0x20);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_19> field_4;
    Ref<Object_19> field_8;
    Ref<Object_19> field_C;
};
static_assert(sizeof(Object_25) == 0x10);
struct UnitInstance {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitInstance) == 0x4);
#pragma pack(pop)
}
