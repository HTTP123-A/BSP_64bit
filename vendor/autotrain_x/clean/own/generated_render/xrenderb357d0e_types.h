// xrenderb357d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xrenderb357d0e {
#pragma pack(push, 1)
struct ShaderSource;
struct ShaderBuilder;
struct Object_4;
struct Object_5;
struct PointerArray;
struct ShaderField;
struct Object_8;
struct Object_9;
struct Object_10;
struct Object_11;
struct Object_12;
struct Object_13;
struct Object_14;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;
struct ShaderBinaryCache;
struct Object_21;
struct Object_22;
struct Object_23;
struct Object_24;

struct ShaderSource {
    u8 unknown_0[0x4];
};
static_assert(sizeof(ShaderSource) == 0x4);
struct ShaderBuilder {
    u8 unknown_0[0x4C];
    ShaderSource field_4C;
    u8 unknown_50[0x8];
    u32 field_58;
    u8 unknown_5C[0x8];
    u32 field_64;
    u8 unknown_68[0x4];
    u8 field_6C;
    u8 unknown_6D[0x3];
    Ref<Object_9> field_70;
    Ref<Object_11> field_74;
    u8 unknown_78[0x4];
    u32 field_7C;
    Ref<char> sizedStoragePool_80;
    u32 field_84;
    Ref<char> sizedStoragePool_88;
    u8 unknown_8C[0x1E];
    u8 field_AA;
    u8 unknown_AB[0x1];
};
static_assert(sizeof(ShaderBuilder) == 0xAC);
struct Object_4 {
    Ref<Ref<Object_5>> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x4];
    u32 field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct PointerArray {
    s32 block;
    s32 count;
    s32 capacity;
};
static_assert(sizeof(PointerArray) == 0xC);
struct ShaderField {
    s32 name;
    s32 field_4;
    s32 scalarType;
    u32 componentCount;
    u8 unknown_10[0x4];
    s32 semantic;
    u32 semanticIndex;
};
static_assert(sizeof(ShaderField) == 0x1C);
struct Object_8 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct Object_9 {
    u8 unknown_0[0x30];
    u8 field_30;
    u8 unknown_31[0x93];
    Ref<Ref<Object_13>> field_C4;
    u32 field_C8;
    u8 unknown_CC[0x10];
    Ref<Object_10> field_DC;
    u32 field_E0;
};
static_assert(sizeof(Object_9) == 0xE4);
struct Object_10 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_10) == 0x4);
struct Object_11 {
    u8 unknown_0[0x30];
    u8 field_30;
    u8 unknown_31[0x93];
    Ref<Ref<Object_14>> field_C4;
    u32 field_C8;
    u8 unknown_CC[0x10];
    Ref<Object_12> field_DC;
    u32 field_E0;
};
static_assert(sizeof(Object_11) == 0xE4);
struct Object_12 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_12) == 0x4);
struct Object_13 {
    u8 unknown_0[0x8];
    Ref<char> sizedStoragePool_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
};
static_assert(sizeof(Object_13) == 0x14);
struct Object_14 {
    u8 unknown_0[0x8];
    Ref<char> sizedStoragePool_8;
    u8 field_C;
    u8 unknown_D[0x3];
    s32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
struct Object_15 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    String field_14;
    s32 field_1C;
};
static_assert(sizeof(Object_15) == 0x20);
struct Object_16 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
    String field_14;
    s32 field_1C;
};
static_assert(sizeof(Object_16) == 0x20);
struct Object_17 {
    Ref<Object_18> field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_17) == 0xC);
struct Object_18 {
    u8 unknown_0[0x14];
    u8 items_14[32];
};
static_assert(sizeof(Object_18) == 0x34);
struct Object_19 {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Object_19) == 0x8);
struct ShaderBinaryCache {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<Object_21> field_8;
    s32 field_C;
};
static_assert(sizeof(ShaderBinaryCache) == 0x10);
struct Object_21 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_21) == 0x4);
struct Object_22 {
    u8 unknown_0[0x4];
    Ref<char> sizedStoragePool_4;
};
static_assert(sizeof(Object_22) == 0x8);
struct Object_23 {
    Ref<Ref<ShaderField>> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_23) == 0x8);
struct Object_24 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_24) == 0x4);
#pragma pack(pop)
}
