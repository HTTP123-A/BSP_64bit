#pragma once
#include "../auto/auto_support.h"

namespace game::h7d3e60 {
#pragma pack(push, 1)
struct MSVC;
struct PodArray64;
struct PlaneBowWaveVector;
struct Matrix;
struct PlaneClassBase;
struct Vector3f;
struct CharacterString;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_12;
struct GameResource;
struct Object_13;

struct MSVC {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MSVC) == 0x4);
struct PodArray64 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(PodArray64) == 0x8);
struct PlaneBowWaveVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PlaneBowWaveVector) == 0x4);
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
};
static_assert(sizeof(Matrix) == 0x40);
struct PlaneClassBase {
    u8 items_0[328];
    MSVC field_148;
    u8 unknown_14C[0xC];
    float field_158;
    u8 unknown_15C[0x9C];
    u8 field_1F8;
    u8 unknown_1F9[0x3];
    float field_1FC;
    float field_200;
    u8 unknown_204[0x34];
    PodArray64 field_238;
    s32 field_240;
    float field_244;
    float field_248;
    float field_24C;
    s32 field_250;
    s32 field_254;
    u8 unknown_258[0x24];
    Matrix items_27C[11];
    u8 unknown_53C[0x18];
    s32 field_554;
    s32 field_558;
    u8 unknown_55C[0x4];
    PlaneBowWaveVector field_560;
    u8 unknown_564[0x3C];
    s32 field_5A0;
    s32 field_5A4;
    u8 unknown_5A8[0x10];
    MSVC field_5B8;
};
static_assert(sizeof(PlaneClassBase) == 0x5BC);
struct Vector3f {
    float field_0;
};
static_assert(sizeof(Vector3f) == 0x4);
struct CharacterString {
    u8 unknown_0[0x4];
    u8 field_4;
    u8 unknown_5[0xF];
    s32 field_14;
    u32 field_18;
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
    float field_4C;
    float field_50;
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    float field_6C;
    float field_70;
    float field_74;
    Matrix field_78;
    Vector3f field_B8;
    float field_BC;
    float field_C0;
    float field_C4;
    float field_C8;
    float field_CC;
    float field_D0;
    float field_D4;
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
};
static_assert(sizeof(CharacterString) == 0xE8);
struct Object_8 {
    u8 unknown_0[0x48];
    Ref<Object_9> field_48;
    s32 field_4C;
};
static_assert(sizeof(Object_8) == 0x50);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    Vec3 field_C;
    Vec3 field_18;
};
static_assert(sizeof(Object_9) == 0x24);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
};
static_assert(sizeof(Object_12) == 0x18);
struct GameResource {
    u8 unknown_0[0x28];
    Object_12 field_28;
};
static_assert(sizeof(GameResource) == 0x40);
struct Object_13 {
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
    float field_30;
    float field_34;
    float field_38;
    float field_3C;
};
static_assert(sizeof(Object_13) == 0x40);
#pragma pack(pop)
}
