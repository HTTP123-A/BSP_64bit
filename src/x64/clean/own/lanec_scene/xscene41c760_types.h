// xscene41c760_types.h - written by autocpp/gen.py from the machine code; how far each function is tested: clean/own/lanec.tsv.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene41c760 {
#pragma pack(push, 1)
struct Object_1;
struct Bad_alloc_std;
struct Object_3;
struct Aabb;
struct VertexElementArray;
struct Object_8;
struct Object_7;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct GunLoopedEffectTree;
struct Object_18;
struct Object_19;
struct Object_20;
struct EffectReference;
struct Gun;
struct PointEffect;
struct Exception_std;
struct Object_25;
struct Object_26;
struct Object_27;
struct Object_28;
struct Object_29;
struct ShipIdleRecord;
struct ReconList;
struct Object_32;
struct Object_33;
struct Object_34;
struct Vector3;
struct Object_36;
struct Object_37;
struct Object_38;
struct Object_39;
struct Object_40;
struct Object_41;
struct Object_42;
struct Object_43;
struct MaterialPassPairs;
struct Object_45;

struct Object_1 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_1) == 0x10);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_3) == 0x10);
struct Aabb {
    float lo;
    float field_4;
    float field_8;
};
static_assert(sizeof(Aabb) == 0xC);
struct VertexElementArray {
    Ref<Object_7> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(VertexElementArray) == 0xC);
struct Object_8 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_8) == 0x14);
struct Object_7 {
    Object_8 items_0[1];
};
static_assert(sizeof(Object_7) == 0x14);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_9) == 0x14);
struct Object_10 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct Object_11 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct Object_12 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u32 field_14;
};
static_assert(sizeof(Object_13) == 0x18);
struct Object_14 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    float field_0;
    float field_4;
    u32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    float field_0;
    float field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct GunLoopedEffectTree {
    u8 unknown_0[0x4];
    Ref<Object_20> field_4;
};
static_assert(sizeof(GunLoopedEffectTree) == 0x8);
struct Object_18 {
    Ref<GunLoopedEffectTree> gunLoopedEffectTree_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_18) == 0x8);
struct Object_19 {
    Ref<GunLoopedEffectTree> gunLoopedEffectTree_0;
    Ref<Object_20> field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct Object_20 {
    Ref<Object_20> field_0;
    Ref<Object_20> field_4;
    Ref<Object_20> field_8;
    u32 field_C;
    u8 unknown_10[0x1];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_20) == 0x14);
struct EffectReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(EffectReference) == 0x4);
struct Gun {
    u8 unknown_0[0x38];
    EffectReference field_38;
    GunLoopedEffectTree parent;
    s32 next;
};
static_assert(sizeof(Gun) == 0x48);
struct PointEffect {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct Object_25 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_25) == 0x1C);
struct Object_26 {
    u8 unknown_0[0x4];
    Ref<s32> field_4;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0xC];
    u32 field_1C;
};
static_assert(sizeof(Object_26) == 0x20);
struct Object_27 {
    u8 unknown_0[0x18];
    s32 field_18;
    u32 field_1C;
};
static_assert(sizeof(Object_27) == 0x20);
struct Object_28 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_28) == 0x1C);
struct Object_29 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct ShipIdleRecord {
    u8 unknown_0[0x1C];
    s32 field_1C;
    Ref<Object_29> field_20;
};
static_assert(sizeof(ShipIdleRecord) == 0x24);
struct ReconList {
    s32 count;
    Ref<Object_34> head;
    Ref<Object_34> tail;
};
static_assert(sizeof(ReconList) == 0xC);
struct Object_32 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
    Ref<Object_33> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_33) == 0xC);
struct Object_34 {
    Ref<Object_34> field_0;
    Ref<Object_34> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_34) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3) == 0xC);
struct Object_36 {
    u8 unknown_0[0x4];
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_36) == 0x8);
struct Object_37 {
    Ref<Object_36> field_0;
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_37) == 0x8);
struct Object_38 {
    Ref<Object_36> field_0;
    Ref<Object_39> field_4;
};
static_assert(sizeof(Object_38) == 0x8);
struct Object_39 {
    Ref<Object_39> field_0;
    Ref<Object_39> field_4;
    Ref<Object_39> field_8;
    s32 field_C;
    u8 unknown_10[0x5];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_39) == 0x18);
struct Object_40 {
    u8 unknown_0[0x4];
    Ref<Object_42> field_4;
};
static_assert(sizeof(Object_40) == 0x8);
struct Object_41 {
    s32 field_0;
    s32 field_4;
    u32 field_8;
};
static_assert(sizeof(Object_41) == 0xC);
struct Object_42 {
    Ref<Object_42> field_0;
    Ref<Object_42> field_4;
    Ref<Object_42> field_8;
    s32 field_C;
    u32 field_10;
    u8 unknown_14[0x1];
    u8 field_15;
    u8 unknown_16[0x2];
};
static_assert(sizeof(Object_42) == 0x18);
struct Object_43 {
    Ref<Object_40> field_0;
    Ref<Object_42> field_4;
};
static_assert(sizeof(Object_43) == 0x8);
struct MaterialPassPairs {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(MaterialPassPairs) == 0xC);
struct Object_45 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_45) == 0x8);
#pragma pack(pop)
}
