// xscript87ca80e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript87ca80e {
#pragma pack(push, 1)
struct Object_2;
struct DamageableSectionVector;
struct DamageableClass;
struct LuaObject;
struct Object_6;
struct Object_7;
struct MeshCategory;
struct Object_9;
struct SizedStoragePool;
struct Object_11;
struct Object_12;
struct Object_13;

struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_2) == 0xC);
struct DamageableSectionVector {
    u8 unknown_0[0x8];
    s32 field_8;
};
static_assert(sizeof(DamageableSectionVector) == 0xC);
struct DamageableClass {
    u8 unknown_0[0x8];
    Object_2 ownerRows;
    u8 unknown_14[0x4];
    DamageableSectionVector pointsCount;
    u8 unknown_24[0x10];
    u8 str58Len;
    u8 unknown_35[0x3];
    String str5cData;
    Ref<String> field_40;
    u8 unknown_44[0x4];
    float field_48;
    float field_4C;
    u8 unknown_50[0x4];
    Ref<String> field_54;
    String field_58;
    u32 field_60;
};
static_assert(sizeof(DamageableClass) == 0x64);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<String> field_8;
    u8 unknown_C[0x18];
    Ref<Object_9> field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_7) == 0x30);
struct MeshCategory {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MeshCategory) == 0x4);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_9) == 0x8);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_11 {
    u8 unknown_0[0x8];
    Ref<String> field_8;
};
static_assert(sizeof(Object_11) == 0xC);
struct Object_12 {
    u8 unknown_0[0x4];
    Ref<String> field_4;
};
static_assert(sizeof(Object_12) == 0x8);
struct Object_13 {
    u8 unknown_0[0x40];
    s32 field_40;
};
static_assert(sizeof(Object_13) == 0x44);
#pragma pack(pop)
}
