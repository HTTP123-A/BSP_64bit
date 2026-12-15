// xscript74c630e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript74c630e {
#pragma pack(push, 1)
struct VehicleClass;
struct LuaObject;
struct LuaReference;
struct Object_5;
struct VehicleVisualClass;
struct SizedStoragePool;
struct GameplaySettings;
struct Object_9;

struct VehicleClass {
    u8 unknown_0[0x560];
    s32 field_560;
    s32 field_564;
    s32 field_568;
    s32 field_56C;
    s32 field_570;
    u8 unknown_574[0x294];
    u8 isHeavyCruiser;
    u8 field_809;
    u8 unknown_80A[0x2];
    s32 field_80C;
    s32 field_810;
    s32 field_814;
    u8 field_818;
    u8 field_819;
    u8 field_81A;
    u8 unknown_81B[0x1];
};
static_assert(sizeof(VehicleClass) == 0x81C);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct Object_5 {
    u8 field_0;
};
static_assert(sizeof(Object_5) == 0x1);
struct VehicleVisualClass {
    u8 unknown_0[0x4];
};
static_assert(sizeof(VehicleVisualClass) == 0x4);
struct SizedStoragePool {
    u8 unknown_0[0x4];
};
static_assert(sizeof(SizedStoragePool) == 0x4);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct Object_9 {
    u8 unknown_0[0x18];
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
};
static_assert(sizeof(Object_9) == 0x28);
#pragma pack(pop)
}
