// xeffectsaffe20e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xeffectsaffe20e {
#pragma pack(push, 1)
struct ParticlePolynomial;
struct BSP;
struct NamedPointerListArray;
struct Object_5;
struct Object_6;
struct ParticleContainer;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Node;
struct Matrix;
struct Object_16;
struct RenderService;
struct RenderEffectBase;
struct Object_19;
struct Object_20;
struct MaterialPass;
struct Effect;
struct Object_23;
struct MaterialEffect;
struct Object_25;
struct Object_26;
struct Object_28;
struct Object_29;
struct MaterialEffectBase;
struct Object_30;
struct Object_31;
struct Object_32;

struct ParticlePolynomial {
    float field_0;
};
static_assert(sizeof(ParticlePolynomial) == 0x4);
struct BSP {
    u8 unknown_0[0xC];
    Ref<Object_5> particles;
    u8 unknown_10[0x4];
    Ref<Object_6> count;
    u8 unknown_18[0x4];
    s32 field_1C;
};
static_assert(sizeof(BSP) == 0x20);
struct NamedPointerListArray {
    u8 unknown_0[0x4];
};
static_assert(sizeof(NamedPointerListArray) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct ParticleContainer {
    u8 unknown_0[0x4];
    Ref<Node> node_4;
    Ref<Object_10> field_8;
    Ref<Object_12> field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x8];
    s32 field_28;
};
static_assert(sizeof(ParticleContainer) == 0x2C);
struct Object_8 {
    u8 unknown_0[0x8];
    float field_8;
    u8 unknown_C[0xC];
    float field_18;
    u8 unknown_1C[0xC];
    float field_28;
    u8 unknown_2C[0xC];
    float field_38;
};
static_assert(sizeof(Object_8) == 0x3C);
struct Object_9 {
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
static_assert(sizeof(Object_9) == 0x40);
struct Object_10 {
    u8 unknown_0[0xC];
    Ref<Object_11> field_C;
};
static_assert(sizeof(Object_10) == 0x10);
struct Object_11 {
    u8 unknown_0[0x24];
    u8 field_24;
    u8 unknown_25[0x7];
    u8 field_2C;
    u8 unknown_2D[0x3];
};
static_assert(sizeof(Object_11) == 0x30);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u16 field_0;
    u8 unknown_2[0x2];
    float field_4;
};
static_assert(sizeof(Object_13) == 0x8);
struct Node {
    u8 unknown_0[0x1B0];
    u8 field_1B0;
    u8 field_1B1;
    u8 unknown_1B2[0xE6];
    u32 field_298;
};
static_assert(sizeof(Node) == 0x29C);
struct Matrix {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Matrix) == 0x4);
struct Object_16 {
    u8 unknown_0[0x40];
    float field_40;
    float field_44;
    u8 unknown_48[0x1C];
    Ref<Object_32> field_64;
};
static_assert(sizeof(Object_16) == 0x68);
struct RenderService {
    u8 unknown_0[0x21A];
    u8 field_21A;
    u8 unknown_21B[0x5];
    s32 field_220;
    u8 unknown_224[0x34];
    float field_258;
    float field_25C;
    float field_260;
    float field_264;
    float field_268;
};
static_assert(sizeof(RenderService) == 0x26C);
struct RenderEffectBase {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_19> field_8;
    Ref<Object_20> field_C;
};
static_assert(sizeof(RenderEffectBase) == 0x10);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
struct Object_20 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_20) == 0x4);
struct MaterialPass {
    u8 unknown_0[0x14];
    s32 field_14;
};
static_assert(sizeof(MaterialPass) == 0x18);
struct Effect {
    u8 unknown_0[0xAC];
    s32 field_AC;
};
static_assert(sizeof(Effect) == 0xB0);
struct Object_23 {
    u8 unknown_0[0xC];
    s32 field_C;
};
static_assert(sizeof(Object_23) == 0x10);
struct MaterialEffect {
    u8 unknown_0[0xC];
    Ref<Object_25> items_C[1];
    u8 unknown_10[0x28];
    u16 field_38;
    u8 unknown_3A[0x5E];
    Ref<Object_25> field_98;
    Ref<Object_26> items_9C[1];
    u8 unknown_A0[0x8];
    s32 field_A8;
};
static_assert(sizeof(MaterialEffect) == 0xAC);
struct Object_25 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0xC];
    Ref<MaterialEffect> materialEffect_14;
};
static_assert(sizeof(Object_26) == 0x18);
struct Object_28 {
    Ref<Object_30> field_0;
    u32 field_4;
    u8 unknown_8[0x24];
    u16 field_2C;
    u8 unknown_2E[0x2];
};
static_assert(sizeof(Object_28) == 0x30);
struct Object_29 {
    Ref<Object_31> field_0;
    u32 field_4;
    u8 unknown_8[0x4];
    s32 field_C;
};
static_assert(sizeof(Object_29) == 0x10);
struct MaterialEffectBase {
    u8 unknown_0[0xC];
    u8 items_C[46];
    u8 unknown_3A[0x62];
    Object_29 field_9C;
};
static_assert(sizeof(MaterialEffectBase) == 0xAC);
struct Object_30 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_30) == 0x8);
struct Object_31 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_31) == 0x8);
struct Object_32 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_32) == 0x4);
#pragma pack(pop)
}
