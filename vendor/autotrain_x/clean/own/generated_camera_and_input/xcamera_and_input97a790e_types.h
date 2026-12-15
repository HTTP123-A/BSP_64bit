// xcamera_and_input97a790e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xcamera_and_input97a790e {
#pragma pack(push, 1)
struct Object_3;
struct InputSubscription;
struct Object_4;
struct Math;
struct Vector3f;
struct Matrix;
struct ShadowMap;
struct Transform;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_14;
struct InputDeviceTable;
struct Object_15;
struct Object_16;
struct Object_18;
struct Object_19;
struct InputBackend;
struct Object_20;
struct Object_21;
struct Object_22;
struct Object_23;
struct CharacterString;
struct Logic_error_std;
struct Object_26;
struct Object_27;
struct Object_29;
struct Object_30;
struct Object_28;
struct Object_31;
struct Object_32;
struct Object_33;
struct Camera;
struct Object_35;
struct FoliageSystem;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct InputSubscription {
    s32 vtable;
    String values;
    s32 inputId;
    Object_3 field_10;
};
static_assert(sizeof(InputSubscription) == 0x1C);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_4) == 0x14);
struct Math {
    float field_0;
};
static_assert(sizeof(Math) == 0x4);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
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
    Vector3f field_40;
    float field_44;
    float field_48;
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    Vector3f field_68;
};
static_assert(sizeof(Matrix) == 0x6C);
struct ShadowMap {
    u8 unknown_0[0xC];
    Ref<Object_11> field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    Ref<Camera> camera_20;
    Ref<Camera> camera_24;
    Ref<Camera> camera_28;
    Ref<Camera> camera_2C;
    Ref<Transform> transform_30;
    u8 unknown_34[0x4];
    float field_38;
    Math field_3C;
    float field_40;
    Matrix field_44;
    u8 unknown_B0[0x14];
    Matrix field_C4;
    u8 unknown_130[0x14];
    Matrix field_144;
    u8 unknown_1B0[0x14];
    Matrix field_1C4;
};
static_assert(sizeof(ShadowMap) == 0x230);
struct Transform {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x54];
    u8 flags;
    u8 unknown_5D[0xC3];
    float field_120;
    float field_124;
    float field_128;
};
static_assert(sizeof(Transform) == 0x12C);
struct Object_10 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 field_D;
    u8 unknown_E[0x2];
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    Ref<Object_12> field_0;
    u8 unknown_4[0x1DC];
    Vector3f field_1E0;
};
static_assert(sizeof(Object_11) == 0x1E4);
struct Object_12 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_12) == 0x10);
struct Object_14 {
    Ref<Object_35> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_14) == 0x8);
struct InputDeviceTable {
    u8 unknown_0[0x4];
    Object_14 field_4;
};
static_assert(sizeof(InputDeviceTable) == 0xC);
struct Object_15 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_15) == 0xC);
struct Object_16 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct Object_18 {
    Ref<Object_23> field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u32 field_20;
};
static_assert(sizeof(Object_18) == 0x24);
struct Object_19 {
    s32 field_0;
    u8 unknown_4[0x20];
    u32 field_24;
};
static_assert(sizeof(Object_19) == 0x28);
struct InputBackend {
    s32 field_0;
    Object_18 field_4;
    u8 unknown_28[0x3C];
    u8 field_64;
    u8 unknown_65[0x3];
    Object_19 field_68;
    u8 unknown_90[0x44];
    u8 field_D4;
    u8 unknown_D5[0x3];
    s32 field_D8;
    u8 field_DC;
    u8 field_DD;
    u8 unknown_DE[0x2];
};
static_assert(sizeof(InputBackend) == 0xE0);
struct Object_20 {
    Ref<Ref<Object_21>> field_0;
    s32 field_4;
    u8 unknown_8[0x1C];
    u32 field_24;
};
static_assert(sizeof(Object_20) == 0x28);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_22) == 0x24);
struct Object_23 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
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
struct Object_26 {
    u8 unknown_0[0x8];
    s32 field_8;
    s32 field_C;
    s32 field_10;
    u8 unknown_14[0x4];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
};
static_assert(sizeof(Object_26) == 0x24);
struct Object_27 {
    Ref<Object_33> field_0;
    Ref<InputBackend> field_4;
};
static_assert(sizeof(Object_27) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
    Ref<Object_32> field_4;
    Ref<Object_32> field_8;
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct Object_30 {
    u8 unknown_0[0x4];
    Ref<Object_31> field_4;
    Ref<Object_31> field_8;
};
static_assert(sizeof(Object_30) == 0xC);
struct Object_28 {
    u8 unknown_0[0x4];
    Object_29 field_4;
    Object_30 field_14;
};
static_assert(sizeof(Object_28) == 0x20);
struct Object_31 {
    s32 field_0;
    u32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    Ref<Object_33> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_32) == 0x8);
struct Object_33 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_33) == 0x4);
struct Camera {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Camera) == 0x4);
struct Object_35 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_35) == 0x4);
struct FoliageSystem {
    u8 unknown_0[0x4];
};
static_assert(sizeof(FoliageSystem) == 0x4);
#pragma pack(pop)
}
