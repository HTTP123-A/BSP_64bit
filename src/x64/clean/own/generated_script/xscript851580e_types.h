// xscript851580e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript851580e {
#pragma pack(push, 1)
struct StationaryClass;
struct LuaObject;
struct EffectHandle;
struct LuaObjectVector;
struct LuaReader;
struct Object_7;
struct VehicleClass;
struct LuaReference;
struct Object_10;
struct GameplaySettings;
struct GameSettings;

struct StationaryClass {
    u8 unknown_0[0x4];
    s32 field_4;
    u8 unknown_8[0x8];
    u32 field_10;
    u8 unknown_14[0xC];
    s32 field_20;
    s32 field_24;
    Ref<Object_7> field_28;
    u8 unknown_2C[0xC];
    s32 field_38;
};
static_assert(sizeof(StationaryClass) == 0x3C);
struct LuaObject {
    u32 table;
    s32 kind;
    s32 index;
    s32 accuracy20percentRange;
    s32 tracked;
};
static_assert(sizeof(LuaObject) == 0x14);
struct EffectHandle {
    Ref<LuaObject> luaObject_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct LuaObjectVector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObjectVector) == 0x4);
struct LuaReader {
    s32 vtable;
    LuaObjectVector field_4;
};
static_assert(sizeof(LuaReader) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct VehicleClass {
    u8 unknown_0[0x560];
    Ref<GameSettings> gameSettings_560;
    s32 field_564;
    s32 field_568;
    Ref<GameSettings> gameSettings_56C;
    s32 field_570;
    u8 unknown_574[0x298];
    Ref<Object_7> field_80C;
    float field_810;
    float field_814;
    float field_818;
    float field_81C;
    u8 unknown_820[0x4];
    float field_824;
    float field_828;
    float field_82C;
    float field_830;
    float field_834;
    float field_838;
    float field_83C;
};
static_assert(sizeof(VehicleClass) == 0x840);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct Object_10 {
    u8 unknown_0[0x5C];
    s32 field_5C;
    Ref<GameSettings> gameSettings_60;
    s32 field_64;
    s32 field_68;
    Ref<GameSettings> gameSettings_6C;
};
static_assert(sizeof(Object_10) == 0x70);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct GameSettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameSettings) == 0x4);
#pragma pack(pop)
}
