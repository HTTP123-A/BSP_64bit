// xai999ee0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xai999ee0e {
#pragma pack(push, 1)
struct CallbackOwner;
struct PilotBot;
struct Object_3;
struct Object_4;
struct Object_5;
struct Object_6;
struct Bot;
struct Object_8;
struct Unit;
struct WeaponDirector;
struct Entity;
struct CommandTarget;
struct AirOps;
struct Object_14;
struct Object_15;

struct CallbackOwner {
    s32 field_0;
};
static_assert(sizeof(CallbackOwner) == 0x4);
struct PilotBot {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    s32 field_14;
    float field_18;
    CallbackOwner field_1C;
    u8 unknown_20[0x30];
    Ref<Object_14> field_50;
    u8 unknown_54[0x4];
    Ref<Object_6> field_58;
    u32 field_5C;
    u32 field_60;
    Ref<Object_3> field_64;
    u32 field_68;
    u32 field_6C;
    u8 unknown_70[0x14];
    u32 field_84;
};
static_assert(sizeof(PilotBot) == 0x88);
struct Object_3 {
    Ref<Object_4> items_0[1];
    Ref<Object_5> field_4;
};
static_assert(sizeof(Object_3) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_5) == 0x4);
struct Object_6 {
    s32 items_0[2];
};
static_assert(sizeof(Object_6) == 0x8);
struct Bot {
    u8 unknown_0[0x50];
    Ref<Object_8> field_50;
};
static_assert(sizeof(Bot) == 0x54);
struct Object_8 {
    u8 unknown_0[0x9D4];
    Ref<Unit> unit_9D4;
};
static_assert(sizeof(Object_8) == 0x9D8);
struct Unit {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Unit) == 0x4);
struct WeaponDirector {
    u8 unknown_0[0x4];
};
static_assert(sizeof(WeaponDirector) == 0x4);
struct Entity {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Entity) == 0x4);
struct CommandTarget {
    u8 unknown_0[0x4];
};
static_assert(sizeof(CommandTarget) == 0x4);
struct AirOps {
    u8 unknown_0[0x4];
};
static_assert(sizeof(AirOps) == 0x4);
struct Object_14 {
    u8 unknown_0[0x9D4];
    Ref<Object_15> field_9D4;
};
static_assert(sizeof(Object_14) == 0x9D8);
struct Object_15 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_15) == 0x4);
#pragma pack(pop)
}
