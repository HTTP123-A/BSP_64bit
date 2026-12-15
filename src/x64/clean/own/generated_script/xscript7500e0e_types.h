// xscript7500e0e_types.h - written by autocpp/gen.py from the machine code; every function here gave the same results as the game's own version in the oracle, unless the table says otherwise.
// To change a function by hand: move it to your own file and take its row along, the generator leaves addresses with another owner alone.
#pragma once
#include "../auto/auto_support.h"

namespace game::xscript7500e0e {
#pragma pack(push, 1)
struct Object_2;
struct LineOfSightTrigger;
struct Observer;
struct HitRecord;
struct Object_5;
struct EntityPose;

struct Object_2 {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 unknown_11[0x3];
};
static_assert(sizeof(Object_2) == 0x14);
struct LineOfSightTrigger {
    s32 rangeSq48;
    Ref<Object_5> timer4c;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 unknown_12[0x2];
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    u8 field_24;
    u8 unknown_25[0x3];
    s32 field_28;
    s32 field_2C;
    u8 items_30[17];
    u8 unknown_41[0x3];
    Ref<Observer> observer_44;
    float field_48;
    float field_4C;
};
static_assert(sizeof(LineOfSightTrigger) == 0x50);
struct Observer {
    u8 unknown_0[0xC8];
    u8 field_C8;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
};
static_assert(sizeof(Observer) == 0x108);
struct HitRecord {
    Ref<Observer> unit;
    u8 unknown_4[0x50];
    float field_54;
    float field_58;
    float field_5C;
    float field_60;
    float field_64;
    float field_68;
    u8 unknown_6C[0xA8];
    s32 field_114;
};
static_assert(sizeof(HitRecord) == 0x118);
struct Object_5 {
    u8 unknown_0[0x28];
    Ref<EntityPose> entityPose_28;
};
static_assert(sizeof(Object_5) == 0x2C);
struct EntityPose {
    u8 unknown_0[0xC8];
    u8 worldValid;
    u8 unknown_C9[0x33];
    float field_FC;
    float field_100;
    float field_104;
    u8 unknown_108[0x2C8];
    Ref<EntityPose> entityPose_3D0;
};
static_assert(sizeof(EntityPose) == 0x3D4);
#pragma pack(pop)
}
