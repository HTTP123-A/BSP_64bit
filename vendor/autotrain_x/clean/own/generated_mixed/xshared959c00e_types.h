// xshared959c00e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xshared959c00e {
#pragma pack(push, 1)
struct UnitGameObject;
struct Object_2;
struct PointsArray;
struct VehicleClass;
struct Object_5;
struct Object_6;
struct Object_7;
struct Object_8;
struct LeakSubscription;
struct Object_10;
struct KillSubscription;

struct UnitGameObject {
    u8 unknown_0[0x4];
};
static_assert(sizeof(UnitGameObject) == 0x4);
struct Object_2 {
    u8 unknown_0[0x4];
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 unknown_10[0x4];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    u8 unknown_20[0x4];
    s32 field_24;
    s32 field_28;
    s32 field_2C;
};
static_assert(sizeof(Object_2) == 0x30);
struct PointsArray {
    Ref<Object_8> field_0;
    s32 field_4;
};
static_assert(sizeof(PointsArray) == 0x8);
struct VehicleClass {
    u8 unknown_0[0x70];
    s32 id;
    u8 unknown_74[0xC4];
    Ref<Object_7> field_138;
    u8 unknown_13C[0x4];
    PointsArray field_140;
    s32 field_148;
    Ref<Object_6> field_14C;
};
static_assert(sizeof(VehicleClass) == 0x150);
struct Object_5 {
    u8 unknown_0[0x2010];
    s32 items_2010[1];
};
static_assert(sizeof(Object_5) == 0x2014);
struct Object_6 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_6) == 0x8);
struct Object_7 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_7) == 0x8);
struct Object_8 {
    u8 unknown_0[0x4];
    s32 field_4;
};
static_assert(sizeof(Object_8) == 0x8);
struct LeakSubscription {
    u8 unknown_0[0x4];
    float max;
    float field_8;
};
static_assert(sizeof(LeakSubscription) == 0xC);
struct Object_10 {
    u8 unknown_0[0x4];
    float field_4;
};
static_assert(sizeof(Object_10) == 0x8);
struct KillSubscription {
    s32 vtable;
    String values;
};
static_assert(sizeof(KillSubscription) == 0xC);
#pragma pack(pop)
}
