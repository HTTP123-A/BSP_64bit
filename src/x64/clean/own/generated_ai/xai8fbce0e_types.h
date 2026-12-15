// xai8fbce0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai8fbce0e {
#pragma pack(push, 1)
struct GunBot;
struct TurningGun;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_9;
struct RobotConfig;
struct LuaObject;
struct Object_11;
struct Object_12;
struct Object_13;

struct GunBot {
    u8 unknown_0[0x30];
    Ref<Object_3> field_30;
    s32 field_34;
    u8 field_38;
    u8 field_39;
    u8 unknown_3A[0x16];
    s32 field_50;
    float field_54;
    u8 field_58;
    u8 unknown_59[0x3];
    s32 field_5C;
    float field_60;
    float field_64;
    s32 field_68;
    float field_6C;
    float field_70;
    float field_74;
    u8 unknown_78[0xC];
    float field_84;
    float field_88;
    float field_8C;
    float field_90;
};
static_assert(sizeof(GunBot) == 0x94);
struct TurningGun {
    u8 unknown_0[0x4];
};
static_assert(sizeof(TurningGun) == 0x4);
struct Object_3 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x354];
    Ref<Object_6> field_354;
};
static_assert(sizeof(Object_4) == 0x358);
struct Object_5 {
    u8 unknown_0[0xB0];
    float field_B0;
    u8 unknown_B4[0x4];
    float field_B8;
};
static_assert(sizeof(Object_5) == 0xBC);
struct Object_6 {
    u8 unknown_0[0x4C];
    float field_4C;
};
static_assert(sizeof(Object_6) == 0x50);
struct Object_7 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_7) == 0x4);
struct Object_9 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x18];
    u32 field_24;
};
static_assert(sizeof(Object_9) == 0x28);
struct RobotConfig {
    s32 field_0;
    u8 unknown_4[0x4];
    s32 field_8;
    u8 unknown_C[0x4];
    Object_9 field_10;
};
static_assert(sizeof(RobotConfig) == 0x38);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_11 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
};
static_assert(sizeof(Object_11) == 0x2C);
struct Object_12 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    u8 unknown_14[0xC];
    u32 field_20;
};
static_assert(sizeof(Object_12) == 0x24);
struct Object_13 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
    float field_20;
    float field_24;
    float field_28;
    float field_2C;
};
static_assert(sizeof(Object_13) == 0x30);
#pragma pack(pop)
}
