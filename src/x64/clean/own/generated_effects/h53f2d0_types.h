#pragma once
#include "../auto/auto_support.h"

namespace game::h53f2d0 {
#pragma pack(push, 1)
struct PointEffect;
struct Explosion;
struct HitRecord;
struct Matrix;
struct HudFreeCameraScreen;
struct Object_6;
struct Object_8;
struct Object_7;
struct Object_9;
struct FreeCameraEffectEntry;
struct Object_10;
struct Object_12;
struct Object_13;
struct UnitDebugInspector;

struct PointEffect {
    Ref<Object_13> field_0;
    Ref<Matrix> matrix_4;
    s32 field_8;
};
static_assert(sizeof(PointEffect) == 0xC);
struct Explosion {
    float field_0;
};
static_assert(sizeof(Explosion) == 0x4);
struct HitRecord {
    Ref<Object_12> unit;
};
static_assert(sizeof(HitRecord) == 0x4);
struct Matrix {
    float row;
    s32 field_4;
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
    PointEffect field_40;
    u8 unknown_4C[0x8];
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    Explosion field_68;
    float field_6C;
    float field_70;
    Explosion field_74;
    float field_78;
    float field_7C;
    u8 unknown_80[0x4];
    s32 field_84;
    HitRecord field_88;
    u8 unknown_8C[0x4];
    float field_90;
    float field_94;
    float field_98;
    u8 unknown_9C[0x40];
    u32 field_DC;
    u8 unknown_E0[0x190C];
    s32 field_19EC;
    s32 field_19F0;
};
static_assert(sizeof(Matrix) == 0x19F4);
struct HudFreeCameraScreen {
    u8 unknown_0[0x8];
    Ref<Object_7> field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    Matrix field_14;
};
static_assert(sizeof(HudFreeCameraScreen) == 0x1A08);
struct Object_6 {
    Ref<Matrix> matrix_0;
    Ref<Matrix> matrix_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct Object_8 {
    u8 unknown_0[0x10];
    u32 field_10;
    u32 field_14;
    u8 unknown_18[0x10];
    Ref<Matrix> matrix_28;
    Ref<Matrix> matrix_2C;
};
static_assert(sizeof(Object_8) == 0x30);
struct Object_7 {
    Object_8 items_0[1];
};
static_assert(sizeof(Object_7) == 0x30);
struct Object_9 {
    u8 unknown_0[0x9];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(Object_9) == 0xC);
struct FreeCameraEffectEntry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FreeCameraEffectEntry) == 0x4);
struct Object_10 {
    s32 field_0;
    Ref<s32> field_4;
    FreeCameraEffectEntry field_8;
    float field_C;
    float field_10;
    float field_14;
    Explosion field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
    float field_30;
    Ref<PointEffect> pointEffect_34;
    s32 field_38;
};
static_assert(sizeof(Object_10) == 0x3C);
struct Object_12 {
    u8 unknown_0[0x3C];
    Ref<Object_12> field_3C;
};
static_assert(sizeof(Object_12) == 0x40);
struct Object_13 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct UnitDebugInspector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitDebugInspector) == 0x4);
#pragma pack(pop)
}
