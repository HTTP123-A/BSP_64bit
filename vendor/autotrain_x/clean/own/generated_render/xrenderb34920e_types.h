// xrenderb34920e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb34920e {
#pragma pack(push, 1)
struct MaterialPass;
struct Object_2;
struct Object_3;
struct ShaderInterpolatorWordArray;
struct Object_5;
struct ShaderBuilder;
struct Object_7;
struct Object_8;
struct ShaderBinaryCacheRecord;
struct PooledStringAt14;
struct ShaderField;
struct ShaderSource;
struct SizedStoragePool;
struct Object_15;
struct ShaderBinaryCache;
struct Object_17;
struct Object_18;

struct MaterialPass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MaterialPass) == 0x4);
struct Object_2 {
    u8 unknown_0[0xB8];
    Ref<Object_3> field_B8;
    u32 field_BC;
};
static_assert(sizeof(Object_2) == 0xC0);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct ShaderInterpolatorWordArray {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(ShaderInterpolatorWordArray) == 0xC);
struct Object_5 {
    u8 field_0;
    u8 field_1;
};
static_assert(sizeof(Object_5) == 0x2);
struct ShaderBuilder {
    u16 vtable00;
    u8 unknown_2[0x2];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    s32 field_28;
    s32 field_2C;
    s32 field_30;
    s32 field_34;
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    s32 field_50;
    ShaderInterpolatorWordArray field_54;
    ShaderInterpolatorWordArray field_60;
    u16 field_6C;
    u8 unknown_6E[0x2E];
    s32 field_9C;
    s32 field_A0;
};
static_assert(sizeof(ShaderBuilder) == 0xA4);
struct Object_7 {
    Ref<Object_8> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_8) == 0x4);
struct ShaderBinaryCacheRecord {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(ShaderBinaryCacheRecord) == 0xC);
struct PooledStringAt14 {
    u8 unknown_0[0x14];
    String field_14;
};
static_assert(sizeof(PooledStringAt14) == 0x1C);
struct ShaderField {
    s32 name;
    s32 field_4;
    s32 scalarType;
    s32 componentCount;
    s32 componentMask;
    s32 semantic;
    s32 semanticIndex;
};
static_assert(sizeof(ShaderField) == 0x1C);
struct ShaderSource {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(ShaderSource) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_15 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_15) == 0x8);
struct ShaderBinaryCache {
    s32 field_0;
    u32 field_4;
    Ref<Object_18> field_8;
    Ref<Object_17> field_C;
};
static_assert(sizeof(ShaderBinaryCache) == 0x10);
struct Object_17 {
    u8 items_0[16];
};
static_assert(sizeof(Object_17) == 0x10);
struct Object_18 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_18) == 0x8);
#pragma pack(pop)
}
