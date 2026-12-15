// xocean86bcc0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xocean86bcc0e {
#pragma pack(push, 1)
struct Object_2;
struct FloatArray;
struct EffectWaterTracer;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct StepJobWave1;
struct Object_16;
struct TickElement;
struct Landscape;
struct SizedStoragePool;
struct Object_20;
struct MeshObject;
struct Object_22;
struct BSP;
struct WeakOwner;
struct Object_25;
struct Object_26;
struct Object_27;
struct ParticleResource;
struct Object_29;
struct Object_30;
struct EntityPose;
struct Effect;
struct ShadowTextureHolder;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct FloatArray {
    s32 field_0;
};
static_assert(sizeof(FloatArray) == 0x4);
struct EffectWaterTracer {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    Object_2 field_C;
    FloatArray field_18;
    u8 unknown_1C[0x8];
    FloatArray field_24;
    u8 unknown_28[0x8];
    FloatArray field_30;
    u8 unknown_34[0x8];
    s32 field_3C;
    u8 unknown_40[0x8];
    String field_48;
    String field_50;
    u8 unknown_58[0xC];
    Ref<Object_13> field_64;
    Ref<Object_12> field_68;
    Ref<Object_11> field_6C;
    Ref<Object_10> field_70;
    u8 unknown_74[0x18];
    Ref<Object_9> field_8C;
    u8 unknown_90[0x8];
    Ref<Object_5> field_98;
    Ref<Object_6> field_9C;
    u8 unknown_A0[0x4];
    Ref<Object_7> field_A4;
    u8 unknown_A8[0x18];
    Ref<Object_8> field_C0;
};
static_assert(sizeof(EffectWaterTracer) == 0xC4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_6) == 0x4);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_9) == 0x4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_11) == 0x4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_13) == 0x4);
struct Object_14 {
    u8 unknown_0[0x28];
    Ref<EntityPose> entityPose_28;
};
static_assert(sizeof(Object_14) == 0x2C);
struct StepJobWave1 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(StepJobWave1) == 0x4);
struct Object_16 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_16) == 0x8);
struct TickElement {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TickElement) == 0x4);
struct Landscape {
    s32 vptr00;
    u8 unknown_4[0x30];
    Ref<Landscape> landscape_34;
    u8 unknown_38[0x4];
    Ref<Landscape> landscape_3C;
};
static_assert(sizeof(Landscape) == 0x40);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_20 {
    u8 unknown_0[0x20];
    Ref<Object_22> field_20;
};
static_assert(sizeof(Object_20) == 0x24);
struct MeshObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshObject) == 0x4);
struct Object_22 {
    u8 unknown_0[0x7C];
    Ref<Effect> effect_7C;
};
static_assert(sizeof(Object_22) == 0x80);
struct BSP {
    u8 unknown_0[0xC4];
    s32 field_C4;
};
static_assert(sizeof(BSP) == 0xC8);
struct WeakOwner {
    s32 field_0;
    u8 unknown_4[0x4];
    Ref<Object_27> field_8;
};
static_assert(sizeof(WeakOwner) == 0xC);
struct Object_25 {
    u8 unknown_0[0x4];
    Ref<Object_26> field_4;
};
static_assert(sizeof(Object_25) == 0x8);
struct Object_26 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_26) == 0x1C);
struct Object_27 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_27) == 0xC);
struct ParticleResource {
    u8 unknown_0[0x70];
    u8 field_70;
    u8 unknown_71[0x3];
};
static_assert(sizeof(ParticleResource) == 0x74);
struct Object_29 {
    u8 unknown_0[0x40];
    Ref<ShadowTextureHolder> shadowTextureHolder_40;
};
static_assert(sizeof(Object_29) == 0x44);
struct Object_30 {
    u8 unknown_0[0x1CC];
    s32 field_1CC;
};
static_assert(sizeof(Object_30) == 0x1D0);
struct EntityPose {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EntityPose) == 0x4);
struct Effect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Effect) == 0x4);
struct ShadowTextureHolder {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShadowTextureHolder) == 0x4);
#pragma pack(pop)
}
