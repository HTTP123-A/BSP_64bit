// xscript6ee890e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6ee890e {
#pragma pack(push, 1)
struct MissionLuaVariantMap;
struct MissionLua;
struct Object_3;
struct Object_2;
struct MissionLuaVariant;
struct Object_7;
struct VehicleClass;
struct LuaObject;
struct LuaReference;
struct GameSingleton;
struct Object_12;

struct MissionLuaVariantMap {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLuaVariantMap) == 0x4);
struct MissionLua {
    u8 unknown_0[0x4];
};
static_assert(sizeof(MissionLua) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    String field_4;
    u8 unknown_C[0x4];
    MissionLua field_10;
};
static_assert(sizeof(Object_3) == 0x14);
struct Object_2 {
    Ref<Object_2> field_0;
    u8 unknown_4[0x4];
    Ref<Object_2> field_8;
    Object_3 field_C;
    u8 unknown_20[0x11];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_2) == 0x34);
struct MissionLuaVariant {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(MissionLuaVariant) == 0xC);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x25];
    u8 field_31;
    u8 unknown_32[0x2];
};
static_assert(sizeof(Object_7) == 0x34);
struct VehicleClass {
    u8 unknown_0[0x180];
    float field_180;
    float field_184;
    float planeSpeed;
    float field_18C;
    float field_190;
    float field_194;
    float field_198;
    float field_19C;
    float field_1A0;
    u8 field_1A4;
    u8 field_1A5;
    u8 field_1A6;
    u8 field_1A7;
    u8 field_1A8;
    u8 unknown_1A9[0x3];
};
static_assert(sizeof(VehicleClass) == 0x1AC);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct GameSingleton {
    u8 unknown_0[0x1FE4];
    s32 field_1FE4;
};
static_assert(sizeof(GameSingleton) == 0x1FE8);
struct Object_12 {
    u8 unknown_0[0x48];
    float field_48;
    float field_4C;
};
static_assert(sizeof(Object_12) == 0x50);
#pragma pack(pop)
}
