// xscript6fb550e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript6fb550e {
#pragma pack(push, 1)
struct VehicleClass;
struct LuaObject;
struct LuaReference;
struct GameplaySettings;
struct Object_5;
struct DepthChargeClass;
struct EffectHandle;
struct Object_8;

struct VehicleClass {
    u8 unknown_0[0x560];
    s32 field_560;
    s32 field_564;
    s32 field_568;
    s32 field_56C;
    s32 field_570;
    u8 unknown_574[0x294];
    u8 isHeavyCruiser;
    u8 unknown_809[0x3];
};
static_assert(sizeof(VehicleClass) == 0x80C);
struct LuaObject {
    u8 unknown_0[0x4];
    u32 kind;
};
static_assert(sizeof(LuaObject) == 0x8);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct GameplaySettings {
    u8 unknown_0[0x4];
};
static_assert(sizeof(GameplaySettings) == 0x4);
struct Object_5 {
    u8 unknown_0[0x38];
    s32 field_38;
    s32 field_3C;
    s32 field_40;
    s32 field_44;
};
static_assert(sizeof(Object_5) == 0x48);
struct DepthChargeClass {
    u8 unknown_0[0xD8];
    float field_D8;
    float field_DC;
    float field_E0;
    float field_E4;
    Ref<Object_8> field_E8;
    float field_EC;
    float field_F0;
    float field_F4;
};
static_assert(sizeof(DepthChargeClass) == 0xF8);
struct EffectHandle {
    float field_0;
};
static_assert(sizeof(EffectHandle) == 0x4);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
#pragma pack(pop)
}
