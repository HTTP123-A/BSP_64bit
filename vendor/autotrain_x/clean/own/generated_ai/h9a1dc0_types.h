#pragma once
#include "../auto/auto_support.h"

namespace game::h9a1dc0 {
#pragma pack(push, 1)
struct Object_2;
struct BotApproachCloseToShip;
struct Observer;
struct Object_4;
struct Object_5;
struct Object_6;
struct Object_7;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
    Ref<Observer> observer_14;
};
static_assert(sizeof(Object_2) == 0x18);
struct BotApproachCloseToShip {
    s32 field_0;
    u8 unknown_4[0x8];
    Ref<Object_7> field_C;
    u8 unknown_10[0x1C];
    Object_2 field_2C;
    u32 field_44;
    float field_48;
    u32 field_4C;
};
static_assert(sizeof(BotApproachCloseToShip) == 0x50);
struct Observer {
    s32 field_0;
    s32 field_4;
};
static_assert(sizeof(Observer) == 0x8);
struct Object_4 {
    u8 unknown_0[0x4];
};
static_assert(sizeof(Object_4) == 0x4);
struct Object_5 {
    Ref<Observer> observer_0;
    Ref<Object_4> field_4;
};
static_assert(sizeof(Object_5) == 0x8);
struct Object_6 {
    u8 unknown_0[0x42C];
    float field_42C;
};
static_assert(sizeof(Object_6) == 0x430);
struct Object_7 {
    u8 unknown_0[0x398];
    float field_398;
};
static_assert(sizeof(Object_7) == 0x39C);
#pragma pack(pop)
}
