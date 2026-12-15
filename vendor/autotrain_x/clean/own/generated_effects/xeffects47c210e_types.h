// xeffects47c210e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects47c210e {
#pragma pack(push, 1)
struct Matrix;
struct Record54;
struct Object_3;
struct Bad_alloc_std;
struct Exception_std;
struct SceneEntity;
struct PointEffect;
struct Vector3;
struct EffectReference;
struct SoldierEntity;
struct Object_11;
struct Object_12;
struct Object_13;
struct EntityPose;
struct Camera;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct Object_20;
struct CharacterString;
struct Logic_error_std;

struct Matrix {
    u8 unknown_0[0x30];
    float place;
    float field_34;
    float field_38;
};
static_assert(sizeof(Matrix) == 0x3C);
struct Record54 {
    u8 items_0[84];
    u32 field_54;
};
static_assert(sizeof(Record54) == 0x58);
struct Object_3 {
    s32 field_0;
    s32 field_4;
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
    float field_40;
    float field_44;
    float field_48;
    u8 field_4C;
    u8 unknown_4D[0x3];
    s32 field_50;
};
static_assert(sizeof(Object_3) == 0x54);
struct Bad_alloc_std {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Bad_alloc_std) == 0x4);
struct Exception_std {
    s32 field_0;
};
static_assert(sizeof(Exception_std) == 0x4);
struct SceneEntity {
    u8 unknown_0[0x180];
    Ref<PointEffect> pointEffect_180;
};
static_assert(sizeof(SceneEntity) == 0x184);
struct PointEffect {
    float field_0;
    float field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct Vector3 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Vector3) == 0x10);
struct EffectReference {
    Ref<PointEffect> pointEffect_0;
};
static_assert(sizeof(EffectReference) == 0x4);
struct SoldierEntity {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x68];
    Ref<Object_12> field_170;
    u8 unknown_174[0x4];
    Ref<Object_17> field_178;
    u8 unknown_17C[0x4];
    EffectReference field_180;
};
static_assert(sizeof(SoldierEntity) == 0x184);
struct Object_11 {
    Ref<Matrix> matrix_0;
    Ref<Matrix> matrix_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
};
static_assert(sizeof(Object_11) == 0x14);
struct Object_12 {
    u8 unknown_0[0x14];
    u32 field_14;
    Vec3 field_18;
    u8 field_24;
    u8 unknown_25[0x3];
};
static_assert(sizeof(Object_12) == 0x28);
struct Object_13 {
    u8 unknown_0[0x19FC];
    Ref<Camera> camera_19FC;
    u8 unknown_1A00[0x4D4];
    Ref<EntityPose> entityPose_1ED4;
};
static_assert(sizeof(Object_13) == 0x1ED8);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(EntityPose) == 0x108);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_16 {
    u8 unknown_0[0x8];
    float field_8;
};
static_assert(sizeof(Object_16) == 0xC);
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
struct Object_19 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_19) == 0xC);
struct Object_20 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_20) == 0x8);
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
#pragma pack(pop)
}
