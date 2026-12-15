// xscript9292b0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript9292b0e {
#pragma pack(push, 1)
struct Unit;
struct LuaObject;
struct SizedStoragePool;
struct MissionEntity;
struct LuaVariantVector;
struct LuaVariantMap;
struct LuaVariantPair;
struct MissionLua;
struct Object_10;
struct Object_11;
struct Object_12;

struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct MissionEntity {
    u8 unknown_0[0x70];
    s32 field_70;
    u8 unknown_74[0x104];
    s32 field_178;
    u8 unknown_17C[0x5C];
    Ref<char> field_1D8;
};
static_assert(sizeof(MissionEntity) == 0x1DC);
struct LuaVariantVector {
    s32 data;
};
static_assert(sizeof(LuaVariantVector) == 0x4);
struct LuaVariantMap {
    u8 unknown_0[0x4];
    Ref<Object_12> field_4;
    s32 field_8;
    LuaVariantVector field_C;
    s32 field_10;
    s32 field_14;
    String field_18;
};
static_assert(sizeof(LuaVariantMap) == 0x20);
struct LuaVariantPair {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaVariantPair) == 0x4);
struct MissionLua {
    u8 unknown_0[0x4];
    String tag;
    u8 unknown_C[0x8];
    s32 field_14;
    Ref<Object_11> field_18;
    LuaObject field_1C;
    u8 unknown_20[0x24];
    LuaVariantPair field_44;
};
static_assert(sizeof(MissionLua) == 0x48);
struct Object_10 {
    u8 unknown_0[0x4];
    Ref<Object_11> field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct Object_11 {
    u8 unknown_0[0x18];
    s32 field_18;
};
static_assert(sizeof(Object_11) == 0x1C);
struct Object_12 {
    Ref<Object_12> field_0;
    Ref<Object_12> field_4;
    Ref<Object_12> field_8;
    u8 unknown_C[0x25];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_12) == 0x34);
#pragma pack(pop)
}
