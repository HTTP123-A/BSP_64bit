// xscene8f29a0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8f29a0e {
#pragma pack(push, 1)
struct SceneNameHash;
struct Object_3;
struct Object_4;
struct Object_5;
struct EnumTable;
struct SizedStoragePool;
struct PropertyMap;
struct EnumSymbol;
struct SceneEnum;
struct SceneProperty;
struct ScenePropertyBag;
struct Object_13;

struct SceneNameHash {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<String> items_8[1];
};
static_assert(sizeof(SceneNameHash) == 0xC);
struct Object_3 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_3) == 0x4);
struct Object_4 {
    Ref<String> field_0;
    Ref<Object_3> field_4;
};
static_assert(sizeof(Object_4) == 0x8);
struct Object_5 {
    u8 unknown_0[0x8];
    Ref<Object_3> field_8;
};
static_assert(sizeof(Object_5) == 0xC);
struct EnumTable {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumTable) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct PropertyMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(PropertyMap) == 0x4);
struct EnumSymbol {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumSymbol) == 0x4);
struct SceneEnum {
    u8 unknown_0[0x4];
    EnumSymbol field_4;
    u8 unknown_8[0x104];
    s32 field_10C;
    s32 field_110;
    u8 unknown_114[0x8];
    u32 field_11C;
};
static_assert(sizeof(SceneEnum) == 0x120);
struct SceneProperty {
    u8 unknown_0[0x4];
    s32 type;
    u8 unknown_8[0x4];
    s32 field_C;
    u8 unknown_10[0x18];
    Ref<EnumSymbol> enumSymbol_28;
};
static_assert(sizeof(SceneProperty) == 0x2C);
struct ScenePropertyBag {
    u8 unknown_0[0x4];
    u8 items_4[1];
    u8 unknown_5[0x107];
    s32 field_10C;
};
static_assert(sizeof(ScenePropertyBag) == 0x110);
struct Object_13 {
    u8 unknown_0[0x30];
    Ref<ScenePropertyBag> scenePropertyBag_30;
    s32 field_34;
};
static_assert(sizeof(Object_13) == 0x38);
#pragma pack(pop)
}
