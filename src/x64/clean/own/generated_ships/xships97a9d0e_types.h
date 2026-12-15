// xships97a9d0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xships97a9d0e {
#pragma pack(push, 1)
struct Object_3;
struct LeakSubscription;
struct Object_4;
struct Object_6;
struct RepairSubscription;
struct Object_7;
struct ShipLandedSubscription;

struct Object_3 {
    u8 unknown_0[0x4];
    Ref<Object_4> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_3) == 0xC);
struct LeakSubscription {
    s32 min;
    String max;
    s32 entity;
    Object_3 field_10;
    s32 duration;
};
static_assert(sizeof(LeakSubscription) == 0x20);
struct Object_4 {
    Ref<Object_4> field_0;
    Ref<Object_4> field_4;
    Ref<Object_4> field_8;
    u8 unknown_C[0x3];
    u8 field_F;
};
static_assert(sizeof(Object_4) == 0x10);
struct Object_6 {
    u8 unknown_0[0x4];
    Ref<Object_7> field_4;
    s32 field_8;
};
static_assert(sizeof(Object_6) == 0xC);
struct RepairSubscription {
    s32 vtable;
    String values;
    s32 entity;
    Object_3 field_10;
    s32 repairSetting;
    Object_6 field_20;
};
static_assert(sizeof(RepairSubscription) == 0x2C);
struct Object_7 {
    Ref<Object_7> field_0;
    Ref<Object_7> field_4;
    Ref<Object_7> field_8;
    u8 unknown_C[0x5];
    u8 field_11;
    u8 unknown_12[0x2];
};
static_assert(sizeof(Object_7) == 0x14);
struct ShipLandedSubscription {
    s32 vtable;
    String values;
    s32 entity;
    Object_3 field_10;
};
static_assert(sizeof(ShipLandedSubscription) == 0x1C);
#pragma pack(pop)
}
