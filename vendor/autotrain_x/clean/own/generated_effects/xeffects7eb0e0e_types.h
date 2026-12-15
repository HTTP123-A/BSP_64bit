// xeffects7eb0e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffects7eb0e0e {
#pragma pack(push, 1)
struct PlaneFxComponent;
struct Object_2;
struct PointEffect;
struct PoolAllocator;
struct RainModel;
struct Object_7;
struct Transform;
struct Object_9;
struct Object_10;
struct RainModelParams;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct CharacterString;
struct Logic_error_std;

struct PlaneFxComponent {
    u8 unknown_0[0xF8];
    Ref<Object_2> field_F8;
    s32 field_FC;
};
static_assert(sizeof(PlaneFxComponent) == 0x100);
struct Object_2 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_2) == 0x4);
struct PointEffect {
    u8 unknown_0[0x4];
    u32 field_4;
    u8 unknown_8[0x1];
    u8 field_9;
    u8 unknown_A[0x2];
};
static_assert(sizeof(PointEffect) == 0xC);
struct PoolAllocator {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PoolAllocator) == 0x4);
struct RainModel {
    u32 table;
    u8 unknown_4[0x184];
    s32 field_188;
    s32 field_18C;
    s32 field_190;
    u8 unknown_194[0x18];
    Ref<Object_17> field_1AC;
    Ref<Object_16> field_1B0;
    Ref<Object_15> field_1B4;
    Ref<PointEffect> pointEffect_1B8;
    Ref<Object_14> field_1BC;
    Ref<PointEffect> pointEffect_1C0;
    String field_1C4;
    u8 unknown_1CC[0x20];
    float field_1EC;
    u8 unknown_1F0[0x8];
    float field_1F8;
    float field_1FC;
    float field_200;
    float field_204;
    float field_208;
    float field_20C;
    float field_210;
};
static_assert(sizeof(RainModel) == 0x214);
struct Object_7 {
    u8 unknown_0[0x8];
    Ref<Transform> transform_8;
};
static_assert(sizeof(Object_7) == 0xC);
struct Transform {
    u8 unknown_0[0x5C];
    u8 flags;
    u8 unknown_5D[0x93];
    u32 world;
    u8 unknown_F4[0x1C];
    float field_110;
    float field_114;
    float field_118;
    u8 unknown_11C[0x4];
    float field_120;
    float field_124;
    float field_128;
    u8 unknown_12C[0x6C];
    s32 field_198;
};
static_assert(sizeof(Transform) == 0x19C);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
};
static_assert(sizeof(Object_10) == 0x14);
struct RainModelParams {
    u8 unknown_0[0x8];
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
    s32 field_30;
};
static_assert(sizeof(RainModelParams) == 0x34);
struct Object_12 {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(Object_12) == 0xC);
struct Object_13 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Object_14 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_17) == 0x4);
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
