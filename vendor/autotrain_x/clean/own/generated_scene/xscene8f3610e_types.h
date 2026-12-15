// xscene8f3610e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscene8f3610e {
#pragma pack(push, 1)
struct ScenePropertyBag;
struct SceneProperty;
struct Object_3;
struct Object_4;
struct Object_5;
struct EnumSymbol;
struct Object_8;
struct Object_9;
struct Object_11;
struct EnumSymbolMap;
struct SizedStoragePool;
struct Object_13;
struct Object_14;

struct ScenePropertyBag {
    Ref<Ref<Object_9>> field_0;
    Ref<Object_9> field_4;
    s32 field_8;
    u32 field_C;
    u8 unknown_10[0xFC];
    s32 field_10C;
    s32 field_110;
};
static_assert(sizeof(ScenePropertyBag) == 0x114);
struct SceneProperty {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SceneProperty) == 0x4);
struct Object_3 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    float field_10;
    float field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    Ref<EnumSymbol> enumSymbol_28;
    u8 field_2C;
    u8 unknown_2D[0x3];
    s32 field_30;
    s32 field_34;
};
static_assert(sizeof(Object_3) == 0x38);
struct Object_4 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
};
static_assert(sizeof(Object_4) == 0xC);
struct Object_5 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    s32 field_10;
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
};
static_assert(sizeof(Object_5) == 0x40);
struct EnumSymbol {
    u8 unknown_0[0x4];
};
static_assert(sizeof(EnumSymbol) == 0x4);
struct Object_8 {
    u8 unknown_0[0x110];
    Ref<Object_3> field_110;
};
static_assert(sizeof(Object_8) == 0x114);
struct Object_9 {
    u8 unknown_0[0x4];
    s32 field_4;
    Ref<SceneProperty> sceneProperty_8;
};
static_assert(sizeof(Object_9) == 0xC);
struct Object_11 {
    Ref<Object_14> field_0;
    u32 field_4;
};
static_assert(sizeof(Object_11) == 0x8);
struct EnumSymbolMap {
    u8 unknown_0[0x4];
    s32 field_4;
    Object_11 field_8;
};
static_assert(sizeof(EnumSymbolMap) == 0x10);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct Object_13 {
    u8 unknown_0[0x500];
    u16 items_500[1];
    u8 unknown_502[0x7E];
    u16 field_580;
    u8 unknown_582[0x2];
};
static_assert(sizeof(Object_13) == 0x584);
struct Object_14 {
    s32 field_0;
    Ref<SizedStoragePool> sizedStoragePool_4;
    u8 unknown_8[0x4];
    Ref<Object_14> field_C;
    u32 field_10;
};
static_assert(sizeof(Object_14) == 0x14);
#pragma pack(pop)
}
