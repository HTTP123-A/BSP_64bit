// xai8fcd60e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai8fcd60e {
#pragma pack(push, 1)
struct Object_2;
struct Object_3;
struct RobotConfig;
struct LuaObject;
struct Object_5;
struct Object_6;
struct Object_7;
struct LuaReference;
struct Object_9;
struct GunBot;
struct Vector3f;
struct Direction;
struct Object_13;
struct AAFlakBot;
struct Object_15;
struct Object_16;
struct Object_17;
struct Object_18;
struct Object_19;

struct Object_2 {
    float field_0;
    float field_4;
    float field_8;
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    u8 unknown_1C[0xC];
    u32 field_28;
};
static_assert(sizeof(Object_2) == 0x2C);
struct Object_3 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
};
static_assert(sizeof(Object_3) == 0x1C);
struct RobotConfig {
    u8 items_0[16];
    u8 unknown_10[0x4];
    Object_2 field_14;
};
static_assert(sizeof(RobotConfig) == 0x40);
struct LuaObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaObject) == 0x4);
struct Object_5 {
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
    float field_30;
};
static_assert(sizeof(Object_5) == 0x34);
struct Object_6 {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x10];
    u32 field_1C;
};
static_assert(sizeof(Object_6) == 0x20);
struct Object_7 {
    u8 unknown_0[0xC];
    float field_C;
    float field_10;
    float field_14;
    float field_18;
    float field_1C;
};
static_assert(sizeof(Object_7) == 0x20);
struct LuaReference {
    u8 unknown_0[0x4];
};
static_assert(sizeof(LuaReference) == 0x4);
struct Object_9 {
    float field_0;
    float field_4;
    u8 unknown_8[0xC];
    u32 field_14;
};
static_assert(sizeof(Object_9) == 0x18);
struct GunBot {
    float field_0;
    float field_4;
    float field_8;
    u8 unknown_C[0x44];
    Ref<Object_13> field_50;
    u8 unknown_54[0x14];
    Ref<Object_19> field_68;
};
static_assert(sizeof(GunBot) == 0x6C);
struct Vector3f {
    float field_0;
    float field_4;
    float field_8;
};
static_assert(sizeof(Vector3f) == 0xC);
struct Direction {
    float x;
    float y;
    float field_8;
};
static_assert(sizeof(Direction) == 0xC);
struct Object_13 {
    u8 unknown_0[0x1AC];
    s32 field_1AC;
};
static_assert(sizeof(Object_13) == 0x1B0);
struct AAFlakBot {
    u8 unknown_0[0x34];
    s32 field_34;
    u8 unknown_38[0x20];
    float actFireState;
    float fireDelay;
    float horzAngleError;
    float vertAngleError;
    Ref<Object_18> field_68;
};
static_assert(sizeof(AAFlakBot) == 0x6C);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
struct Object_16 {
    u8 unknown_0[0xC];
    float field_C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
};
static_assert(sizeof(Object_16) == 0x1C);
struct Object_17 {
    u32 table;
    float field_4;
};
static_assert(sizeof(Object_17) == 0x8);
struct Object_18 {
    u8 unknown_0[0x41C];
    Ref<Object_17> field_41C;
};
static_assert(sizeof(Object_18) == 0x420);
struct Object_19 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_19) == 0x4);
#pragma pack(pop)
}
