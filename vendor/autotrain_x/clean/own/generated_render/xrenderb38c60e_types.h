// xrenderb38c60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb38c60e {
#pragma pack(push, 1)
struct ShaderSource;
struct ShaderBuilder;
struct ShaderConstant;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct Object_9;
struct ShaderBinaryCache;
struct Object_11;
struct ShaderMetadata;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_20;
struct Object_19;
struct Object_22;
struct Object_21;
struct RefCounted;
struct MaterialPass;
struct Object_25;
struct ParticleClock;
struct Object_27;
struct Object_28;
struct Object_29;
struct Object_30;
struct MaterialEffect;
struct SystemConstantRegistry;

struct ShaderSource {
    s32 field_0;
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(ShaderSource) == 0x8);
struct ShaderBuilder {
    s32 vtable00;
    Ref<Object_16> field_4;
    s32 field_8;
    s32 field_C;
    Ref<Object_16> field_10;
    s32 field_14;
    s32 field_18;
    Ref<Object_16> field_1C;
    s32 field_20;
    s32 field_24;
    Ref<Object_17> field_28;
    s32 field_2C;
    s32 field_30;
    Ref<Object_18> field_34;
    s32 field_38;
    s32 field_3C;
    Ref<Object_14> field_40;
    s32 field_44;
    s32 field_48;
    ShaderSource field_4C;
    Ref<Object_21> field_54;
    s32 field_58;
    s32 field_5C;
    Ref<Object_19> field_60;
    s32 field_64;
    s32 field_68;
    u8 unknown_6C[0x4];
    Ref<Object_9> field_70;
    Ref<Object_8> field_74;
    Ref<MaterialEffect> materialEffect_78;
    u8 unknown_7C[0x10];
    s32 field_8C;
    s32 field_90;
    s32 field_94;
    u8 field_98;
    u8 unknown_99[0x3];
    String field_9C;
    s32 field_A4;
    u8 field_A8;
    u8 field_A9;
    u8 field_AA;
    u8 unknown_AB[0x1];
    u32 field_AC;
};
static_assert(sizeof(ShaderBuilder) == 0xB0);
struct ShaderConstant {
    u8 unknown_0[0x20];
    u32 field_20;
};
static_assert(sizeof(ShaderConstant) == 0x24);
struct Object_5 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    Ref<ShaderConstant> shaderConstant_0;
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x15];
    u8 field_15;
    u8 unknown_16[0xD6];
    Ref<char> sizedStoragePool_EC;
    String field_F0;
    u8 unknown_F8[0x14];
    s32 field_10C;
};
static_assert(sizeof(Object_8) == 0x110);
struct Object_9 {
    u8 unknown_0[0xEC];
    Ref<char> sizedStoragePool_EC;
    String field_F0;
};
static_assert(sizeof(Object_9) == 0xF8);
struct ShaderBinaryCache {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShaderBinaryCache) == 0x4);
struct Object_11 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct ShaderMetadata {
    u8 unknown_0[0x78];
    Object_11 field_78;
};
static_assert(sizeof(ShaderMetadata) == 0x84);
struct Object_13 {
    u8 unknown_0[0x14];
    String field_14;
};
static_assert(sizeof(Object_13) == 0x1C);
struct Object_14 {
    s32 items_0[1];
};
static_assert(sizeof(Object_14) == 0x4);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    s32 items_0[1];
};
static_assert(sizeof(Object_16) == 0x4);
struct Object_17 {
    s32 items_0[1];
};
static_assert(sizeof(Object_17) == 0x4);
struct Object_18 {
    s32 items_0[1];
};
static_assert(sizeof(Object_18) == 0x4);
struct Object_20 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_20) == 0x2);
struct Object_19 {
    u8 items_0[1];
};
static_assert(sizeof(Object_19) == 0x1);
struct Object_22 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_22) == 0x2);
struct Object_21 {
    u8 items_0[1];
};
static_assert(sizeof(Object_21) == 0x1);
struct RefCounted {
    u8 unknown_0[0x4];
};
static_assert(sizeof(RefCounted) == 0x4);
struct MaterialPass {
    u8 unknown_0[0x80];
    u8 field_80;
    u8 unknown_81[0x3];
};
static_assert(sizeof(MaterialPass) == 0x84);
struct Object_25 {
    u8 unknown_0[0xC4];
    Ref<ParticleClock> particleClock_C4;
    u32 field_C8;
};
static_assert(sizeof(Object_25) == 0xCC);
struct ParticleClock {
    Ref<Object_27> vtable[1];
};
static_assert(sizeof(ParticleClock) == 0x4);
struct Object_27 {
    u8 unknown_0[0xC];
    u8 field_C;
    u8 unknown_D[0x7];
    s32 field_14;
    u32 field_18;
    u8 unknown_1C[0x4];
    s32 field_20;
    Ref<Object_28> field_24;
};
static_assert(sizeof(Object_27) == 0x28);
struct Object_28 {
    Ref<Object_29> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_28) == 0x8);
struct Object_29 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_29) == 0x4);
struct Object_30 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_30) == 0x4);
struct MaterialEffect {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MaterialEffect) == 0x4);
struct SystemConstantRegistry {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SystemConstantRegistry) == 0x4);
#pragma pack(pop)
}
